#include "cmt_spi3.h"
#include "gpio_defs.h"
#include "defines.h"
#include "serviceRF.h"
//#include "common.h"


void cmt_spi3_csb_out()
{
    M_GPIO_Pin_Setting(CMT_CSB_GPIO, CMT_CSB_GPIO_PIN, CMT_GPIO_MODE_OUTPUT_PP);
}

void cmt_spi3_fcsb_out()
{
    M_GPIO_Pin_Setting(CMT_FCSB_GPIO, CMT_FCSB_GPIO_PIN, CMT_GPIO_MODE_OUTPUT_PP);
}

void cmt_spi3_sclk_out()
{
    M_GPIO_Pin_Setting(CMT_SCLK_GPIO, CMT_SCLK_GPIO_PIN, CMT_GPIO_MODE_OUTPUT_PP);
}

void cmt_spi3_sdio_out()
{
    M_GPIO_Pin_Setting(CMT_SDIO_GPIO, CMT_SDIO_GPIO_PIN, CMT_GPIO_MODE_OUTPUT_PP);
}

void cmt_spi3_sdio_in()
{
    M_GPIO_Pin_Setting(CMT_SDIO_GPIO, CMT_SDIO_GPIO_PIN, CMT_GPIO_MODE_INPUT);
}

void cmt_spi3_csb_1()
{
    GPIO_SetBits(CMT_CSB_GPIO, CMT_CSB_GPIO_PIN);
}

void cmt_spi3_csb_0()
{
    GPIO_ResetBits(CMT_CSB_GPIO, CMT_CSB_GPIO_PIN);
} 

void cmt_spi3_fcsb_1()
{
    GPIO_SetBits(CMT_FCSB_GPIO, CMT_FCSB_GPIO_PIN);
}

void cmt_spi3_fcsb_0()
{
    GPIO_ResetBits(CMT_FCSB_GPIO, CMT_FCSB_GPIO_PIN);
}

void cmt_spi3_sclk_1()
{
    GPIO_SetBits(CMT_SCLK_GPIO, CMT_SCLK_GPIO_PIN);
}

void cmt_spi3_sclk_0()
{
    GPIO_ResetBits(CMT_SCLK_GPIO, CMT_SCLK_GPIO_PIN);
}

void cmt_spi3_sdio_1()
{
    GPIO_SetBits(CMT_SDIO_GPIO, CMT_SDIO_GPIO_PIN);
}

void cmt_spi3_sdio_0()
{
    GPIO_ResetBits(CMT_SDIO_GPIO, CMT_SDIO_GPIO_PIN);
}

uint8_t cmt_spi3_sdio_read()
{
    uint8_t bit_read = GPIO_ReadInputDataBit(CMT_SDIO_GPIO, CMT_SDIO_GPIO_PIN);
		// if (bit_read == 0)
		// {
		// 	printf("0");
		// }
		// else if (bit_read == 1)
		// {
		// 	printf("1");
		// }
		// else
		// {
		// 	printf("x");
		// }
		return bit_read;	
}
// void cmt_spi3_delay(void)
// {
//     m_system_delay_us(100);
// }

// void cmt_spi3_delay_us(void)
// {
//     m_system_delay_us(20);
// }

void cmt_spi3_init(void)
{
    //cmt_spi3_csb_1();
    cmt_spi3_csb_out();
    cmt_spi3_csb_1();   /* CSB has an internal pull-up resistor */

    //cmt_spi3_sclk_0();
    cmt_spi3_sclk_out();
    cmt_spi3_sclk_0();   /* SCLK has an internal pull-down resistor */

    //cmt_spi3_sdio_1();
    cmt_spi3_sdio_out();
    cmt_spi3_sdio_1();

    //cmt_spi3_fcsb_1();
    cmt_spi3_fcsb_out();
    cmt_spi3_fcsb_1();  /* FCSB has an internal pull-up resistor */

    cmt_spi3_delay();
}

void cmt_spi3_send(U8 data8)
{
    U8 i;

    for(i=0; i<8; i++)
    {
        cmt_spi3_sclk_0();

        /* Send byte on the rising edge of SCLK */
        if(data8 & 0x80)
				{
            cmt_spi3_sdio_1();
				}
        else
				{
            cmt_spi3_sdio_0();
				}

        cmt_spi3_delay();

        data8 <<= 1;
        cmt_spi3_sclk_1();
        cmt_spi3_delay();
    }
}

U8 cmt_spi3_recv(void)
{
    U8 i;
    U8 data8 = 0xFF;
    for(i=0; i<8; i++)
    {
        cmt_spi3_sclk_0();
        cmt_spi3_delay();
        data8 <<= 1;

        cmt_spi3_sclk_1();

        /* Read byte on the rising edge of SCLK */
			
        if(cmt_spi3_sdio_read())
		{
            data8 |= 0x01;
		}
        else
		{
            data8 &= ~0x01;
		}

        cmt_spi3_delay();
    }
    return data8;
}

void cmt_spi3_write(U8 addr, U8 dat)
{
    cmt_spi3_sdio_1();
    cmt_spi3_sdio_out();

    cmt_spi3_sclk_0();
    cmt_spi3_sclk_out();
    cmt_spi3_sclk_0();

    cmt_spi3_fcsb_1();
    cmt_spi3_fcsb_out();
    cmt_spi3_fcsb_1();

    cmt_spi3_csb_0();

    /* > 0.5 SCLK cycle */
    cmt_spi3_delay();
    cmt_spi3_delay();

    /* r/w = 0 */
    cmt_spi3_send(addr&0x7F);

    cmt_spi3_send(dat);

    cmt_spi3_sclk_0();

    /* > 0.5 SCLK cycle */
    cmt_spi3_delay();
    cmt_spi3_delay();

    cmt_spi3_csb_1();

    cmt_spi3_sdio_1();
    cmt_spi3_sdio_in();

    cmt_spi3_fcsb_1();
}

void cmt_spi3_read(U8 addr, U8* p_dat)
{
    cmt_spi3_sdio_1();
    cmt_spi3_sdio_out();

    cmt_spi3_sclk_0();
    cmt_spi3_sclk_out();
    cmt_spi3_sclk_0();

    cmt_spi3_fcsb_1();
    cmt_spi3_fcsb_out();
    cmt_spi3_fcsb_1();

    cmt_spi3_csb_0();

    /* > 0.5 SCLK cycle */
    cmt_spi3_delay();
    cmt_spi3_delay();

    /* r/w = 1 */
    cmt_spi3_send(addr|0x80);

    /* Must set SDIO to input before the falling edge of SCLK */
    cmt_spi3_sdio_in();

    *p_dat = cmt_spi3_recv();

    cmt_spi3_sclk_0();

    /* > 0.5 SCLK cycle */
    cmt_spi3_delay();
    cmt_spi3_delay();

    cmt_spi3_csb_1();

    cmt_spi3_sdio_1();
    cmt_spi3_sdio_in();

    cmt_spi3_fcsb_1();
}

void cmt_spi3_write_fifo(const U8* p_buf, U16 len)
{
    U16 i;

    cmt_spi3_fcsb_1();
    cmt_spi3_fcsb_out();
    cmt_spi3_fcsb_1();

    cmt_spi3_csb_1();
    cmt_spi3_csb_out();
    cmt_spi3_csb_1();

    cmt_spi3_sclk_0();
    cmt_spi3_sclk_out();
    cmt_spi3_sclk_0();

    cmt_spi3_sdio_out();

    for(i=0; i<len; i++)
    {
        cmt_spi3_fcsb_0();

        /* > 1 SCLK cycle */
        cmt_spi3_delay();
        cmt_spi3_delay();

        cmt_spi3_send(p_buf[i]);

        cmt_spi3_sclk_0();

        /* > 2 us */
        cmt_spi3_delay_us();
        cmt_spi3_delay_us();
        cmt_spi3_delay_us();

        cmt_spi3_fcsb_1();

        /* > 4 us */
        cmt_spi3_delay_us();
        cmt_spi3_delay_us();
        cmt_spi3_delay_us();
        cmt_spi3_delay_us();
        cmt_spi3_delay_us();
        cmt_spi3_delay_us();
    }

    cmt_spi3_sdio_in();

    cmt_spi3_fcsb_1();
}

void cmt_spi3_read_fifo(U8* p_buf, U16 len)
{
    U16 i;
		// char var[1];
    cmt_spi3_fcsb_1();
    cmt_spi3_fcsb_out();
    cmt_spi3_fcsb_1();

    cmt_spi3_csb_1();
    cmt_spi3_csb_out();
    cmt_spi3_csb_1();

    cmt_spi3_sclk_0();
    cmt_spi3_sclk_out();
    cmt_spi3_sclk_0();

    cmt_spi3_sdio_in();
		
    for(i=0; i<len; i++)
    {
        cmt_spi3_fcsb_0();

        /* > 1 SCLK cycle */
        cmt_spi3_delay();
        cmt_spi3_delay();

        p_buf[i] = cmt_spi3_recv();
			
        cmt_spi3_sclk_0();

        /* > 2 us */
        cmt_spi3_delay_us();
        cmt_spi3_delay_us();
        cmt_spi3_delay_us();

        cmt_spi3_fcsb_1();

        /* > 4 us */
        cmt_spi3_delay_us();
        cmt_spi3_delay_us();
        cmt_spi3_delay_us();
        cmt_spi3_delay_us();
        cmt_spi3_delay_us();
        cmt_spi3_delay_us();
    }

	cmt_spi3_sdio_in();

    cmt_spi3_fcsb_1();

}
