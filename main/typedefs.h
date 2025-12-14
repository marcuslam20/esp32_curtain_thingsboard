/*
 * typedefs.h
 *
 *  Created on: Feb 27, 2024
 *      Author: Osprey Staff
 */

#ifndef __TYPEDEFS_H__
#define __TYPEDEFS_H__
#ifdef __cplusplus
extern "C" {
#endif

#include <stdint.h>

#define xdata
// #define data
#define code const

#define NOP() __NOP()

//#ifndef u8
//#define u8 unsigned char
//#endif
//
//#ifndef u16
//#define u16 unsigned short
//#endif
//
//#ifndef u32
//#define u32 unsigned long
//#endif

#ifndef U8
#define U8  unsigned char
#endif

#ifndef S8
#define S8  char
#endif

#ifndef U16
#define U16 unsigned short
#endif

#ifndef U32
#define U32 unsigned long
#endif

#ifndef BOOL
#define BOOL int
#endif

#ifndef TRUE
#define TRUE 1
#endif

#ifndef FALSE
#define FALSE 0
#endif

#define INFINITE 0xFFFFFFFF

#ifdef __cplusplus
}
#endif


#endif /* __TYPEDEFS_H_ */
