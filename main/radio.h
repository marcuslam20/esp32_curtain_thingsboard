/*
 * radio.h
 *
 *  Created on: Feb 27, 2024
 *      Author: Osprey Staff
 */

#ifndef __RADIO_H__
#define __RADIO_H__

#include "typedefs.h"
#include "cmt2300a.h"
#include "c_implement.h"
//#include "main.h"
#include "serviceRF.h"
#ifdef __cplusplus
extern "C" {
#endif

/* RF state machine */
typedef enum {
    RF_STATE_IDLE = 0,
    RF_STATE_RX_START,
    RF_STATE_RX_WAIT,
    RF_STATE_RX_DONE,
    RF_STATE_RX_TIMEOUT,
    RF_STATE_TX_START,
    RF_STATE_TX_WAIT,
    RF_STATE_TX_DONE,
    RF_STATE_TX_TIMEOUT,
    RF_STATE_ERROR,
} EnumRFStatus;

/* RF process function results */
typedef enum {
    RF_IDLE = 0,
    RF_BUSY,
    RF_RX_DONE,
    RF_RX_TIMEOUT,
    RF_TX_DONE,
    RF_TX_TIMEOUT,
    RF_ERROR,
} EnumRFResult;



/* If you enable antenna switch, GPIO1/GPIO2 will output RX_ACTIVE/TX_ACTIVE,
   and it can't output INT1/INT2 via GPIO1/GPIO2 */
#define ENABLE_ANTENNA_SWITCH

uint8_t RF_Init(void);
void RF_Config(void);

void RF_SetStatus(EnumRFStatus nStatus);
EnumRFStatus RF_GetStatus(void);
U8 RF_GetInterruptFlags(void);

void RF_StartRx(U8 buf[], U16 len, U32 timeout);
void RF_StartTx(U8 buf[], U16 len, U32 timeout);

uint8_t RF_Process(void);



#ifdef __cplusplus
}
#endif

#endif /* INC_RADIO_H_ */
