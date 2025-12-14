/*
 * THE FOLLOWING FIRMWARE IS PROVIDED: (1) "AS IS" WITH NO WARRANTY; AND
 * (2)TO ENABLE ACCESS TO CODING INFORMATION TO GUIDE AND FACILITATE CUSTOMER.
 * CONSEQUENTLY, CMOSTEK SHALL NOT BE HELD LIABLE FOR ANY DIRECT, INDIRECT OR
 * CONSEQUENTIAL DAMAGES WITH RESPECT TO ANY CLAIMS ARISING FROM THE CONTENT
 * OF SUCH FIRMWARE AND/OR THE USE MADE BY CUSTOMERS OF THE CODING INFORMATION
 * CONTAINED HEREIN IN CONNECTION WITH THEIR PRODUCTS.
 *
 * Copyright (C) CMOSTEK SZ.
 */

/*!
 * @file    radio.c
 * @brief   Generic radio handlers
 *
 * @version 1.2
 * @date    Jul 17 2017
 * @author  CMOSTEK R@D
 */

#include "radio.h"
#include "cmt2300a_params.h"

#include <string.h>

static EnumRFStatus g_nNextRFState = RF_STATE_IDLE;
static U8* g_pRxBuffer = NULL;
static U8* g_pTxBuffer = NULL;
static U16 g_nRxLength = 0;
static U16 g_nTxLength = 0;
static U32 g_nRxTimeout = INFINITE;
static U32 g_nTxTimeout = INFINITE;
static U32 g_nRxTimeCount = 0;
static U32 g_nTxTimeCount = 0;
static U8 g_nInterrutFlags = 0;

void self_crc()
{
	uint32_t sum = 0;
	for(int i=0; i<CMT2300A_CMT_BANK_SIZE; i++)
        sum+=g_cmt2300aCmtBank[i];
	
	for(int i=0; i<CMT2300A_SYSTEM_BANK_SIZE; i++)
        sum+=g_cmt2300aSystemBank[i];
	
	for(int i=0; i<CMT2300A_FREQUENCY_BANK_SIZE; i++)
        sum+=g_cmt2300aFrequencyBank[i];
	
	for(int i=0; i<CMT2300A_DATA_RATE_BANK_SIZE; i++)
        sum+=g_cmt2300aDataRateBank[i];
	
	for(int i=0; i<CMT2300A_BASEBAND_BANK_SIZE; i++)
        sum+=g_cmt2300aBasebandBank[i];
	
	for(int i=0; i<CMT2300A_TX_BANK_SIZE; i++)
        sum+=g_cmt2300aTxBank[i];
	
	log_debug("CRC CMT: %06x\n", sum);
}

uint8_t RF_Init(void)
{
    log_debug("RF_Init");
	U8 tmp;
	CMT2300A_InitGpio();
	CMT2300A_Init();
    /* Config registers */
    CMT2300A_ConfigRegBank(CMT2300A_CMT_BANK_ADDR       , g_cmt2300aCmtBank       , CMT2300A_CMT_BANK_SIZE       );
    CMT2300A_ConfigRegBank(CMT2300A_SYSTEM_BANK_ADDR    , g_cmt2300aSystemBank    , CMT2300A_SYSTEM_BANK_SIZE    );
    CMT2300A_ConfigRegBank(CMT2300A_FREQUENCY_BANK_ADDR , g_cmt2300aFrequencyBank , CMT2300A_FREQUENCY_BANK_SIZE );
    CMT2300A_ConfigRegBank(CMT2300A_DATA_RATE_BANK_ADDR , g_cmt2300aDataRateBank  , CMT2300A_DATA_RATE_BANK_SIZE );
    CMT2300A_ConfigRegBank(CMT2300A_BASEBAND_BANK_ADDR  , g_cmt2300aBasebandBank  , CMT2300A_BASEBAND_BANK_SIZE  );
    CMT2300A_ConfigRegBank(CMT2300A_TX_BANK_ADDR        , g_cmt2300aTxBank        , CMT2300A_TX_BANK_SIZE        );

    // xosc_aac_code[2:0] = 2
    tmp = (~0x07) & CMT2300A_ReadReg(CMT2300A_CUS_CMT10);
    CMT2300A_WriteReg(CMT2300A_CUS_CMT10, tmp|0x02);

	RF_Config();
	self_crc();
    return TRUE;

}

void RF_Config(void)
{
#ifdef ENABLE_ANTENNA_SWITCH
    /* If you enable antenna switch, GPIO1/GPIO2 will output RX_ACTIVE/TX_ACTIVE,
       and it can't output INT1/INT2 via GPIO1/GPIO2 */
    CMT2300A_EnableAntennaSwitch(0);
#else
    /* Config GPIOs */
    CMT2300A_ConfigGpio(
        CMT2300A_GPIO1_SEL_DOUT | /* INT1 > GPIO1 */
        CMT2300A_GPIO2_SEL_DOUT | /* INT2 > GPIO2 */
        CMT2300A_GPIO2_SEL_INT2
        );

    // CMT2300A_ConfigGpio(
    //     CMT2300A_GPIO3_SEL_INT2 /* INT2 > GPIO3 */
    //     );

    /* Config interrupt */
    CMT2300A_ConfigInterrupt(
        CMT2300A_INT_SEL_TX_DONE,	/* Config INT1 */
//        CMT2300A_INT_SEL_PKT_OK   /* Config INT2 */
		CMT2300A_INT_SEL_PKT_DONE	/* Config INT2 */
        );
    // CMT2300A_ConfigInterrupt(
    //     CMT2300A_INT_SEL_PKT_DONE, /* Config INT1 */
    //     CMT2300A_INT_SEL_PKT_OK   /* Config INT2 */
    //     );
#endif

    /* Enable interrupt */
    CMT2300A_EnableInterrupt(
        CMT2300A_MASK_TX_DONE_EN  |
        CMT2300A_MASK_PREAM_OK_EN |
        CMT2300A_MASK_SYNC_OK_EN  |
        CMT2300A_MASK_NODE_OK_EN  |
        CMT2300A_MASK_CRC_OK_EN   |
        CMT2300A_MASK_PKT_DONE_EN
        );

    /* Disable low frequency OSC calibration */
    CMT2300A_EnableLfosc(FALSE);

    /* Use a single 64-byte FIFO for either Tx or Rx */
    CMT2300A_EnableFifoMerge(FALSE);
	
	CMT2300A_EnableRxFifoAutoClear(TRUE);

    CMT2300A_SetFifoThreshold(32); // FIFO_TH

    /* This is optional, only needed when using Rx fast frequency hopping */
    /* See AN142 and AN197 for details */
    //CMT2300A_SetAfcOvfTh(0x27);

    /* Go to sleep for configuration to take effect */

    CMT2300A_GoSleep();
}

void RF_SetStatus(EnumRFStatus nStatus)
{
    g_nNextRFState = nStatus;
}
EnumRFStatus RF_GetStatus(void)
{
    return g_nNextRFState;
}
U8 RF_GetInterruptFlags(void)
{
    return g_nInterrutFlags;
}
void RF_StartRx(U8 buf[], U16 len, U32 timeout)
{
    g_pRxBuffer = buf;
    g_nRxLength = len;
    g_nRxTimeout = timeout;

    memset(g_pRxBuffer, 0, g_nRxLength);

    g_nNextRFState = RF_STATE_RX_START;
}
void RF_StartTx(U8 buf[], U16 len, U32 timeout)
{
    g_pTxBuffer = buf;
    g_nTxLength = len;
    g_nTxTimeout = timeout;

    g_nNextRFState = RF_STATE_TX_START;
}
uint8_t RF_Process(void)
{
   uint8_t nRes = RF_BUSY;
    // EnumRFResult nRes;

    switch(g_nNextRFState)
    {
    case RF_STATE_IDLE:
    {
        nRes = RF_IDLE;
        break;
    }

    case RF_STATE_RX_START:
    {
        CMT2300A_GoStby();
        CMT2300A_ClearInterruptFlags();

        /* Must clear FIFO after enable SPI to read or write the FIFO */
        CMT2300A_EnableReadFifo();
        CMT2300A_ClearRxFifo();
        
        if(FALSE==CMT2300A_GoRx())
        {
        	// log_debug("RF_STATE_ERROR\n");
            g_nNextRFState = RF_STATE_ERROR;
        }

        else
        {
        	// log_debug("RF_STATE_RX_WAIT\n");
            g_nNextRFState = RF_STATE_RX_WAIT;
        }
        // log_debug("RF_STATE_RX_START\n");

        g_nRxTimeCount = CMT2300A_GetTickCount();

        break;
    }

    case RF_STATE_RX_WAIT:
    {
#ifdef ENABLE_ANTENNA_SWITCH
        if(CMT2300A_MASK_PKT_OK_FLG & CMT2300A_ReadReg(CMT2300A_CUS_INT_FLAG))  /* Read PKT_OK flag */
#else
        if(CMT2300A_ReadGpio3())  /* Read INT2, PKT_OK */
#endif
        {
        	// log_debug("RF_STATE_RX_DONE");
            g_nNextRFState = RF_STATE_RX_DONE;
        }

        if( (INFINITE != g_nRxTimeout) && ((CMT2300A_GetTickCount()-g_nRxTimeCount) > g_nRxTimeout) )
            g_nNextRFState = RF_STATE_RX_TIMEOUT;

        break;
    }

    case RF_STATE_RX_DONE:
    {
        CMT2300A_GoStby();
        /* The length need be smaller than 32 */
        CMT2300A_ReadFifo(g_pRxBuffer, g_nRxLength);
        g_nInterrutFlags = CMT2300A_ClearInterruptFlags();

        CMT2300A_GoSleep();

        g_nNextRFState = RF_STATE_IDLE;
        nRes = RF_RX_DONE;
        break;
    }

    case RF_STATE_RX_TIMEOUT:
    {
        CMT2300A_GoSleep();

        g_nNextRFState = RF_STATE_IDLE;
        nRes = RF_RX_TIMEOUT;
        break;
    }

    case RF_STATE_TX_START:
    {
        CMT2300A_GoStby();
        CMT2300A_ClearInterruptFlags();

        /* Must clear FIFO after enable SPI to read or write the FIFO */
        CMT2300A_EnableWriteFifo();
        CMT2300A_ClearTxFifo();

        /* The length need be smaller than 32 */
        CMT2300A_WriteFifo(g_pTxBuffer, g_nTxLength);

        if( 0==(CMT2300A_MASK_TX_FIFO_NMTY_FLG & CMT2300A_ReadReg(CMT2300A_CUS_FIFO_FLAG)) )
            g_nNextRFState = RF_STATE_ERROR;
        if(FALSE==CMT2300A_GoTx())
        {
            log_debug("RF_STATE_ERROR\n");
            g_nNextRFState = RF_STATE_ERROR;
        }
        else
        {
            g_nNextRFState = RF_STATE_TX_WAIT;
        }

        g_nTxTimeCount = CMT2300A_GetTickCount();

        break;
    }

    case RF_STATE_TX_WAIT:
    {
#ifdef ENABLE_ANTENNA_SWITCH
        if(CMT2300A_MASK_TX_DONE_FLG & CMT2300A_ReadReg(CMT2300A_CUS_INT_CLR1))  /* Read TX_DONE flag */
#else
        if(CMT2300A_ReadGpio1())  /* Read INT1, TX_DONE */
#endif
        {
            g_nNextRFState = RF_STATE_TX_DONE;
        }

        if( (INFINITE != g_nTxTimeout) && ((CMT2300A_GetTickCount()-g_nTxTimeCount) > g_nTxTimeout) )
            g_nNextRFState = RF_STATE_TX_TIMEOUT;

        // log_debug("RF_STATE_TX_WAIT\n");
        break;
    }

    case RF_STATE_TX_DONE:
    {
        log_debug("RF_STATE_TX_DONE\n");
        CMT2300A_ClearInterruptFlags();
        CMT2300A_GoSleep();
        g_nNextRFState = RF_STATE_IDLE;
        nRes = RF_TX_DONE;
        break;
    }

    case RF_STATE_TX_TIMEOUT:
    {
        // log_debug("RF_STATE_TX_TIMEOUT\n");
        CMT2300A_GoSleep();

        g_nNextRFState = RF_STATE_IDLE;
        nRes = RF_TX_TIMEOUT;
        break;
    }

    case RF_STATE_ERROR:
    {
        log_debug("RF_STATE_ERROR\n");
        CMT2300A_SoftReset();
        CMT2300A_DelayMs(20);
        CMT2300A_GoStby();
        RF_Config();

        g_nNextRFState = RF_STATE_IDLE;
        nRes = RF_ERROR;
        break;
    }

    default:
        break;
    }
    // char str[20];
	// printf_time();
    // sprintf(str, "nRes: %d\n", nRes);
    // printf(str);	  
    return nRes;
}




///*
// * THE FOLLOWING FIRMWARE IS PROVIDED: (1) "AS IS" WITH NO WARRANTY; AND
// * (2)TO ENABLE ACCESS TO CODING INFORMATION TO GUIDE AND FACILITATE CUSTOMER.
// * CONSEQUENTLY, CMOSTEK SHALL NOT BE HELD LIABLE FOR ANY DIRECT, INDIRECT OR
// * CONSEQUENTIAL DAMAGES WITH RESPECT TO ANY CLAIMS ARISING FROM THE CONTENT
// * OF SUCH FIRMWARE AND/OR THE USE MADE BY CUSTOMERS OF THE CODING INFORMATION
// * CONTAINED HEREIN IN CONNECTION WITH THEIR PRODUCTS.
// *
// * Copyright (C) CMOSTEK SZ.
// */
//
///*!
// * @file    radio.c
// * @brief   Generic radio handlers
// *
// * @version 1.2
// * @date    Jul 17 2017
// * @author  CMOSTEK R@D
// */
//
//#include "radio.h"
//#include "cmt2300a_params.h"
//
//#include <string.h>
//
//
//void RF_Init(void)
//{
//    U8 tmp;
//
//	CMT2300A_InitGpio();
//	CMT2300A_Init();
//    /* Config registers */
//    CMT2300A_ConfigRegBank(CMT2300A_CMT_BANK_ADDR       , g_cmt2300aCmtBank       , CMT2300A_CMT_BANK_SIZE       );
//    CMT2300A_ConfigRegBank(CMT2300A_SYSTEM_BANK_ADDR    , g_cmt2300aSystemBank    , CMT2300A_SYSTEM_BANK_SIZE    );
//    CMT2300A_ConfigRegBank(CMT2300A_FREQUENCY_BANK_ADDR , g_cmt2300aFrequencyBank , CMT2300A_FREQUENCY_BANK_SIZE );
//    CMT2300A_ConfigRegBank(CMT2300A_DATA_RATE_BANK_ADDR , g_cmt2300aDataRateBank  , CMT2300A_DATA_RATE_BANK_SIZE );
//    CMT2300A_ConfigRegBank(CMT2300A_BASEBAND_BANK_ADDR  , g_cmt2300aBasebandBank  , CMT2300A_BASEBAND_BANK_SIZE  );
//    CMT2300A_ConfigRegBank(CMT2300A_TX_BANK_ADDR        , g_cmt2300aTxBank        , CMT2300A_TX_BANK_SIZE        );
//
//    // xosc_aac_code[2:0] = 2
//    tmp = (~0x07) & CMT2300A_ReadReg(CMT2300A_CUS_CMT10);
//    CMT2300A_WriteReg(CMT2300A_CUS_CMT10, tmp|0x02);
//
//	RF_Config();
//
//}
//
//void RF_Config(void)
//{
//#ifdef ENABLE_ANTENNA_SWITCH
//	  U8 nInt2Sel;
//    /* If you enable antenna switch, GPIO1/GPIO2 will output RX_ACTIVE/TX_ACTIVE,
//       and it can't output INT1/INT2 via GPIO1/GPIO2 */
//    CMT2300A_EnableAntennaSwitch(0);
//
//    /* Config GPIOs */
//    CMT2300A_ConfigGpio(CMT2300A_GPIO3_SEL_INT2);   /* INT2 > GPIO3 */
//    /* Config interrupt */
//    nInt2Sel=	CMT2300A_INT_SEL_PKT_DONE; /* Config INT2 */
//    nInt2Sel &= CMT2300A_MASK_INT2_SEL;
//    nInt2Sel |= (~CMT2300A_MASK_INT2_SEL) & CMT2300A_ReadReg(CMT2300A_CUS_INT2_CTL);
//    CMT2300A_WriteReg(CMT2300A_CUS_INT2_CTL, nInt2Sel);
//#else
//	  CMT2300A_ConfigGpio( CMT2300A_GPIO1_SEL_INT1 |   /* INT1 > GPIO1 */
//	                       CMT2300A_GPIO2_SEL_INT2 |   /* INT2 > GPIO2 */
//                         CMT2300A_GPIO3_SEL_DOUT
//	                      );
//
//	  CMT2300A_ConfigInterrupt( CMT2300A_INT_SEL_SYNC_OK,  /* GPIO1 > SYNC_OK */
//	                            CMT2300A_INT_SEL_PKT_DONE  /* GPIO2 > PKT_DONE*/
//	                          );
//
//#endif
//
//    /* Enable interrupt */
//      CMT2300A_EnableInterrupt(
//				CMT2300A_MASK_PKT_DONE_EN |
//        CMT2300A_MASK_PREAM_OK_EN |
//        CMT2300A_MASK_SYNC_OK_EN
////        CMT2300A_MASK_NODE_OK_EN  |
////        CMT2300A_MASK_CRC_OK_EN   |
////        CMT2300A_MASK_TX_DONE_EN
//        );
//
//
//    /* Disable low frequency OSC calibration */
////    CMT2300A_EnableLfosc(FALSE);
//
//    /* Use a single 64-byte FIFO for either Tx or Rx */
//    CMT2300A_EnableFifoMerge(TRUE);
//
//    //CMT2300A_SetFifoThreshold(16); // FIFO_TH
//
//    /* This is optional, only needed when using Rx fast frequency hopping */
//    /* See AN142 and AN197 for details */
//    //CMT2300A_SetAfcOvfTh(0x27);
//
//    /* Go to sleep for configuration to take effect */
//
//    CMT2300A_GoSleep();
//}
//
//
