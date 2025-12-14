#include "c_implement.h"/*
 * cmt2300a.h
 *
 *  Created on: Feb 27, 2024
 *      Author: Osprey Staff
 */

#ifndef INC_CMT2300A_H_
#define INC_CMT2300A_H_

#include "typedefs.h"
#include "cmt2300a_defs.h"
#include "cmt2300a_hal.h"
#include "c_implement.h"
#ifdef __cplusplus
extern "C" {
#endif

#define ENABLE_AUTO_SWITCH_CHIP_STATUS   /* Enable the auto switch chip status */

/* ************************************************************************
   The following are for chip status controls.
*  ************************************************************************ */
void CMT2300A_SoftReset(void);
U8 CMT2300A_GetChipStatus(void);
BOOL CMT2300A_AutoSwitchStatus(U8 nGoCmd);
BOOL CMT2300A_GoSleep(void);
BOOL CMT2300A_GoStby(void);
BOOL CMT2300A_GoTFS(void);
BOOL CMT2300A_GoRFS(void);
BOOL CMT2300A_GoTx(void);
BOOL CMT2300A_GoRx(void);


/* ************************************************************************
*  The following are for chip interrupts, GPIO, FIFO operations.
*  ************************************************************************ */
void CMT2300A_ConfigGpio(U8 nGpioSel);
void CMT2300A_ConfigInterrupt(U8 nInt1Sel, U8 nInt2Sel);
void CMT2300A_SetInterruptPolar(BOOL bActiveHigh);
void CMT2300A_SetFifoThreshold(U8 nFifoThreshold);
void CMT2300A_EnableAntennaSwitch(U8 nMode);
void CMT2300A_EnableInterrupt(U8 nEnable);
void CMT2300A_EnableRxFifoAutoClear(BOOL bEnable);
void CMT2300A_EnableFifoMerge(BOOL bEnable);
void CMT2300A_EnableReadFifo(void);
void CMT2300A_EnableWriteFifo(void);
void CMT2300A_RestoreFifo(void);
U8 CMT2300A_ClearTxFifo(void);
U8 CMT2300A_ClearRxFifo(void);
U8 CMT2300A_ClearInterruptFlags(void);


/* ************************************************************************
*  The following are for Tx DIN operations in direct mode.
*  ************************************************************************ */
// void CMT2300A_ConfigTxDin(U8 nDinSel);
// void CMT2300A_EnableTxDin(BOOL bEnable);
// void CMT2300A_EnableTxDinInvert(BOOL bEnable);


/* ************************************************************************
*  The following are general operations.
*  ************************************************************************ */
BOOL CMT2300A_IsExist(void);
// U8 CMT2300A_GetRssiCode(void);
// int CMT2300A_GetRssiDBm(void);
// void CMT2300A_SetFrequencyChannel(U8 nChann);
// void CMT2300A_SetFrequencyStep(U8 nOffset);
// void CMT2300A_SetPayloadLength(U16 nLength);
void CMT2300A_EnableLfosc(BOOL bEnable);
// void CMT2300A_EnableLfoscOutput(BOOL bEnable);
// void CMT2300A_EnableAfc(BOOL bEnable);
// void CMT2300A_SetAfcOvfTh(U8 afcOvfTh);


/* ************************************************************************
*  The following are for chip initializes.
*  ************************************************************************ */
void CMT2300A_Init(void);
BOOL CMT2300A_ConfigRegBank(U8 base_addr, const U8 bank[], U8 len);

#ifdef __cplusplus
}
#endif

#endif /* INC_CMT2300A_H_ */
