/*
 * cmt2300a_hal.h
 *
 *  Created on: Feb 27, 2024
 *      Author: Osprey Staff
 */

#ifndef INC_CMT2300A_HAL_H_
#define INC_CMT2300A_HAL_H_

#include "typedefs.h"
#include "gpio_defs.h"
#include "defines.h"
#include "c_implement.h"
// #include "n32g030_gpio.h"
//#include "common.h"
//#include "system.h"

#ifdef __cplusplus
extern "C" {
#endif

/* ************************************************************************
*  The following need to be modified by user
*  ************************************************************************ */
// extern volatile U32 g_nSysTickCount;


// void m_system_delay_ms(U32 n);
// void m_system_delay_10us(U32 n);
// void m_system_delay_100us(U32 n);
// void m_system_delay_us(U32 n);
// void m_system_delay_500ns(void);


void CMT2300A_DelayMs(int ms);
void CMT2300A_DelayUs(int us);
// #define CMT2300A_GetTickCount()         g_nSysTickCount
/* ************************************************************************ */

uint8_t CMT2300A_InitGpio(void);

U8 CMT2300A_ReadReg(U8 addr);
void CMT2300A_WriteReg(U8 addr, U8 dat);

void CMT2300A_ReadFifo(U8 buf[], U16 len);
void CMT2300A_WriteFifo(const U8 buf[], U16 len);

uint8_t CMT2300A_ReadGpio1(void);
uint8_t CMT2300A_ReadGpio2(void);
uint8_t CMT2300A_ReadGpio3(void);

void CMT2300A_SetGpio1In(void);
void CMT2300A_SetGpio2In(void);
void CMT2300A_SetGpio3In(void);

#ifdef __cplusplus
}
#endif

#endif /* INC_CMT2300A_HAL_H_ */
