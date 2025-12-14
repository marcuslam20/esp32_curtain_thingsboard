/*
 * cmt_spi3.h
 *
 *  Created on: Feb 27, 2024
 *      Author: Osprey Staff
 */

#ifndef INC_CMT_SPI3_H_
#define INC_CMT_SPI3_H_

#include "typedefs.h"
#include "c_implement.h"
// #include "n32g030.h"

static inline void cmt_spi3_delay(void)     { m_system_delay_us(1); }
static inline void cmt_spi3_delay_us(void)  { m_system_delay_us(1); }
void cmt_spi3_csb_out(void);
void cmt_spi3_fcsb_out(void);
void cmt_spi3_sclk_out(void);
void cmt_spi3_sdio_out(void);
void cmt_spi3_sdio_in(void);
void cmt_spi3_csb_1(void);
void cmt_spi3_csb_0(void);
void cmt_spi3_fcsb_1(void);
void cmt_spi3_fcsb_0(void);
void cmt_spi3_sclk_1(void);
void cmt_spi3_sclk_0(void);
void cmt_spi3_sdio_1(void);
void cmt_spi3_sdio_0(void);

void cmt_spi3_init(void);

void cmt_spi3_send(U8 data8);
U8 cmt_spi3_recv(void);

void cmt_spi3_write(U8 addr, U8 dat);
void cmt_spi3_read(U8 addr, U8* p_dat);

void cmt_spi3_write_fifo(const U8* p_buf, U16 len);
void cmt_spi3_read_fifo(U8* p_buf, U16 len);

uint8_t cmt_spi3_sdio_read(void);
#endif /* INC_CMT_SPI3_H_ */
