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
 * @file    cmt2300a_hal.c
 * @brief   CMT2300A hardware abstraction layer
 *
 * @version 1.2
 * @date    Jul 17 2017
 * @author  CMOSTEK R@D
 */

#include "cmt2300a_hal.h"
#include "cmt_spi3.h"
#include "serviceRF.h"

/*! ********************************************************
* @name    CMT2300A_InitGpio
* @desc    Initializes the CMT2300A interface GPIOs.
* *********************************************************/
// volatile U32 g_nSysTickCount = 0;

void CMT2300A_DelayMs(int ms)
{
    m_system_delay_ms(ms);
}

void CMT2300A_DelayUs(int us)
{
    m_system_delay_us(us);
}

uint8_t CMT2300A_ReadGpio1()
{
   return GPIO_ReadInputDataBit(CMT_GPIO1_GPIO, CMT_GPIO1_GPIO_PIN);
}
uint8_t CMT2300A_ReadGpio2()
{   
    return GPIO_ReadInputDataBit(CMT_GPIO2_GPIO, CMT_GPIO2_GPIO_PIN);
}            
uint8_t CMT2300A_ReadGpio3()
{
    return GPIO_ReadInputDataBit(CMT_GPIO3_GPIO, CMT_GPIO3_GPIO_PIN);
}

void CMT2300A_SetGpio1In()
{
    M_GPIO_Pin_Setting(CMT_GPIO1_GPIO, CMT_GPIO1_GPIO_PIN, CMT_GPIO_MODE_INPUT);
}
void CMT2300A_SetGpio2In()
{
    M_GPIO_Pin_Setting(CMT_GPIO2_GPIO, CMT_GPIO2_GPIO_PIN, CMT_GPIO_MODE_INPUT);
}
void CMT2300A_SetGpio3In()
{
    M_GPIO_Pin_Setting(CMT_GPIO3_GPIO, CMT_GPIO3_GPIO_PIN, CMT_GPIO_MODE_INPUT);
}

uint8_t CMT2300A_InitGpio(void)
{
    CMT2300A_SetGpio1In();
    CMT2300A_SetGpio2In();
    CMT2300A_SetGpio3In();
    
    cmt_spi3_init();
    return TRUE;
}

/*! ********************************************************
* @name    CMT2300A_ReadReg
* @desc    Read the CMT2300A register at the specified address.
* @param   addr: register address
* @return  Register value
* *********************************************************/
U8 CMT2300A_ReadReg(U8 addr)
{
    U8 dat = 0xFF;
    cmt_spi3_read(addr, &dat);        
    return dat;
}

/*! ********************************************************
* @name    CMT2300A_WriteReg
* @desc    Write the CMT2300A register at the specified address.
* @param   addr: register address
*          dat: register value
* *********************************************************/
void CMT2300A_WriteReg(U8 addr, U8 dat)
{
    cmt_spi3_write(addr, dat);
}

/*! ********************************************************
* @name    CMT2300A_ReadFifo
* @desc    Reads the contents of the CMT2300A FIFO.
* @param   buf: buffer where to copy the FIFO read data
*          len: number of bytes to be read from the FIFO
* *********************************************************/
void CMT2300A_ReadFifo(U8 buf[], U16 len)
{
    cmt_spi3_read_fifo(buf, len);
}

/*! ********************************************************
* @name    CMT2300A_WriteFifo
* @desc    Writes the buffer contents to the CMT2300A FIFO.
* @param   buf: buffer containing data to be put on the FIFO
*          len: number of bytes to be written to the FIFO
* *********************************************************/
void CMT2300A_WriteFifo(const U8 buf[], U16 len)
{
    cmt_spi3_write_fifo(buf, len);
}
// void m_system_delay_100us(U32 n)
// {
//    U32 nDelayUsCnt = n;
//    //U32 nDelayUsCnt = n*10;

//    while(nDelayUsCnt--) {
//        __NOP(); __NOP(); __NOP(); __NOP(); __NOP(); __NOP(); __NOP(); __NOP(); __NOP(); __NOP();
//        // __NOP(); __NOP(); __NOP(); __NOP(); __NOP(); __NOP(); __NOP(); __NOP(); __NOP(); __NOP();
//        // __NOP(); __NOP(); __NOP(); __NOP(); __NOP(); __NOP(); __NOP(); __NOP(); __NOP(); __NOP();
//        // __NOP(); __NOP(); __NOP(); __NOP(); __NOP(); __NOP(); __NOP(); __NOP(); __NOP(); __NOP();
//        // __NOP(); __NOP(); __NOP(); __NOP(); __NOP(); __NOP(); __NOP(); __NOP(); __NOP(); __NOP();
//        // __NOP(); __NOP(); __NOP(); __NOP(); __NOP(); __NOP(); __NOP(); __NOP(); __NOP(); __NOP();
//        // __NOP(); __NOP(); __NOP(); __NOP(); __NOP();
//    }
//     // HAL_Delay_us(n);
// }

// void m_system_delay_ms(U32 nms)
// {
//   delay(nms);
//   //  U32 nDelayUsCnt = nms*10;
//   //   //U32 nDelayUsCnt = nms*100;

//   //  while(nDelayUsCnt--)
//   //  {
//   //      // m_system_delay_100us(1);
//   //       __NOP(); __NOP(); __NOP(); __NOP(); __NOP(); __NOP(); __NOP(); __NOP(); __NOP(); __NOP();
//   //  }
// }

// void m_system_delay_10us(U32 n)
// {
//     U32 nDelayUsCnt = n;
//    //U32 nDelayUsCnt = n*10;
//    //U32 nDelayUsCnt = n*100;

//    while(nDelayUsCnt--) {
//        __NOP(); __NOP(); __NOP(); __NOP(); __NOP(); __NOP(); __NOP(); __NOP(); __NOP(); __NOP();
//        __NOP(); __NOP(); __NOP(); __NOP(); __NOP(); __NOP(); __NOP(); __NOP(); __NOP(); __NOP();
//        __NOP(); __NOP(); __NOP(); __NOP(); __NOP(); __NOP(); __NOP(); __NOP(); __NOP(); __NOP();
//        __NOP(); __NOP(); __NOP(); __NOP(); __NOP(); __NOP(); __NOP(); __NOP(); __NOP(); __NOP();
//        __NOP(); __NOP(); __NOP(); __NOP(); __NOP(); __NOP(); __NOP(); __NOP(); __NOP(); __NOP();
//        __NOP(); __NOP(); __NOP(); __NOP(); __NOP(); __NOP(); __NOP(); __NOP(); __NOP(); __NOP();
//        __NOP(); __NOP(); __NOP(); __NOP(); __NOP();
//    }
// }



// void m_system_delay_us(U32 n)
// {
//   delayMicroseconds(n);
//   //   //n = n*10;
//   //  while(n--)
//   //  {
//   //      __NOP(); __NOP(); __NOP(); __NOP(); __NOP();
//   //      // __NOP(); __NOP(); __NOP(); __NOP(); __NOP();
//   //      // __NOP(); __NOP(); __NOP(); __NOP(); __NOP(); __NOP(); __NOP(); __NOP(); __NOP(); __NOP();
//   //      // __NOP(); __NOP(); __NOP(); __NOP(); __NOP(); __NOP(); __NOP(); __NOP(); __NOP(); __NOP();
//   //      // __NOP(); __NOP(); __NOP(); __NOP(); __NOP(); __NOP(); __NOP(); __NOP(); __NOP(); __NOP();
//   //      // __NOP(); __NOP(); __NOP(); __NOP(); __NOP(); __NOP(); __NOP(); __NOP(); __NOP(); __NOP();
//   //      // __NOP(); __NOP(); __NOP(); __NOP(); __NOP(); __NOP(); __NOP(); __NOP(); __NOP(); __NOP();
//   //      // __NOP(); __NOP(); __NOP(); __NOP(); __NOP();
//   //  }
// }

// void m_system_delay_500ns(void)
// {
//    //while(N500ns--)
//    //{
//    __NOP(); __NOP(); __NOP(); __NOP(); __NOP(); __NOP(); __NOP(); __NOP(); __NOP(); __NOP();
//    __NOP(); __NOP(); __NOP(); __NOP(); __NOP(); __NOP(); __NOP(); __NOP(); __NOP(); __NOP();
//    __NOP(); __NOP();
//    //}
// }
