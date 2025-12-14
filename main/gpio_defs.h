#ifndef GPIO_DEFS_H
#define GPIO_DEFS_H

// #include "n32g030.h"
// #include "n32g030_gpio.h"
// #include "cmt2300a_hal.h"

// #define CMT_CSB_GPIO                GPIOA
// #define CMT_CSB_GPIO_PIN            GPIO_PIN_4

// #define CMT_FCSB_GPIO               GPIOB
// #define CMT_FCSB_GPIO_PIN           GPIO_PIN_2

// #define CMT_SCLK_GPIO               GPIOA
// #define CMT_SCLK_GPIO_PIN           GPIO_PIN_5

// #define CMT_SDIO_GPIO               GPIOA
// #define CMT_SDIO_GPIO_PIN           GPIO_PIN_6

// #define CMT_GPIO1_GPIO              GPIOA
// #define CMT_GPIO1_GPIO_PIN          GPIO_PIN_9

// #define CMT_GPIO2_GPIO              GPIOA
// #define CMT_GPIO2_GPIO_PIN          GPIO_PIN_10

// #define CMT_GPIO3_GPIO              GPIOA
// #define CMT_GPIO3_GPIO_PIN          GPIO_PIN_8

// #define CMT_GPIO4_GPIO              GPIOA
// #define CMT_GPIO4_GPIO_PIN          GPIO_PIN_3

// #define LCD12864_CS_GPIO            GPIOE
// #define LCD12864_CS_GPIO_PIN        GPIO_Pin_1

// #define LCD12864_RESET_GPIO         GPIOE
// #define LCD12864_RESET_GPIO_PIN     GPIO_Pin_0

// #define LCD12864_RS_GPIO            GPIOB
// #define LCD12864_RS_GPIO_PIN        GPIO_Pin_9

// #define LCD12864_SDA_GPIO           GPIOB
// #define LCD12864_SDA_GPIO_PIN       GPIO_Pin_8

// #define LCD12864_SCK_GPIO           GPIOB
// #define LCD12864_SCK_GPIO_PIN       GPIO_Pin_7

// #define LCD12864_LED_GPIO           GPIOB
// #define LCD12864_LED_GPIO_PIN       GPIO_Pin_5

//#define LED1_GPIO                   GPIOB
//#define LED1_GPIO_PIN               GPIO_PIN_2
//
//#define LED2_GPIO                   GPIOE
//#define LED2_GPIO_PIN               GPIO_PIN_7
//
//#define LED3_GPIO                   GPIOE
//#define LED3_GPIO_PIN               GPIO_PIN_13
//
//#define KEY1_GPIO                   GPIOE
//#define KEY1_GPIO_PIN               GPIO_PIN_8
//
//#define KEY2_GPIO                   GPIOE
//#define KEY2_GPIO_PIN               GPIO_PIN_9
//
//#define KEY3_GPIO                   GPIOE
//#define KEY3_GPIO_PIN               GPIO_PIN_10
//
//#define KEY4_GPIO                   GPIOE
//#define KEY4_GPIO_PIN               GPIO_PIN_11
//
//#define KEY5_GPIO                   GPIOE
//#define KEY5_GPIO_PIN               GPIO_PIN_12
//
//#define BUZZER_GPIO                 GPIOA
//#define BUZZER_GPIO_PIN             GPIO_Pin_10


// #define GPIO_MODE_INPUT                 ((uint32_t)0x00000000U) /*!< Input Floating Mode */
// #define GPIO_MODE_OUTPUT_PP             ((uint32_t)0x00000001U) /*!< Output Push Pull Mode */
// #define GPIO_MODE_OUTPUT_OD             ((uint32_t)0x00000011U) /*!< Output Open Drain Mode */
// #define GPIO_MODE_AF_PP                 ((uint32_t)0x00000002U) /*!< Alternate Function Push Pull Mode */  
// #define GPIO_MODE_AF_OD                 ((uint32_t)0x00000012U) /*!< Alternate Function Open Drain Mode */

// #define GPIO_MODE_ANALOG                ((uint32_t)0x00000003U)  /*!< Analog Mode */

// #define GPIO_MODE_IT_RISING             ((uint32_t)0x10110000U)
// #define GPIO_MODE_IT_FALLING            ((uint32_t)0x10210000U)
// #define GPIO_MODE_IT_RISING_FALLING     ((uint32_t)0x10310000U)

// #define GPIO_MODE_EVT_RISING            ((uint32_t)0x10132000U)
// #define GPIO_MODE_EVT_FALLING           ((uint32_t)0x10120000U)
// #define GPIO_MODE_EVT_RISING_FALLING    ((uint32_t)0x10320000U)

// void M_GPIO_Pin_Setting(GPIO_Module *GPIOx, uint16_t nPin, uint32_t mode);
// void M_GPIO_Set_H(GPIO_Module *GPIOx, uint16_t Pin);
// void M_GPIO_Set_L(GPIO_Module *GPIOx, uint16_t Pin);
// uint8_t M_GPIO_Read(GPIO_Module *GPIOx, uint16_t Pin);

// #define SET_GPIO_OUT(x, y)             M_GPIO_Pin_Setting(x, y, GPIO_MODE_OUTPUT_PP)
// #define SET_GPIO_IN(x, y)              M_GPIO_Pin_Setting(x, y, GPIO_MODE_INPUT)
// #define SET_GPIO_OD(x, y)              M_GPIO_Pin_Setting(x, y, GPIO_MODE_OUTPUT_OD)
// #define SET_GPIO_AIN(x, y)             M_GPIO_Pin_Setting(x, y, GPIO_MODE_ANALOG)
// #define SET_GPIO_AFOUT(x, y)           M_GPIO_Pin_Setting(x, y, GPIO_MODE_AF_PP)
// #define SET_GPIO_AFOD(x, y)            M_GPIO_Pin_Setting(x, y, GPIO_MODE_AF_OD)

// #define SET_GPIO_H(x, y)               M_GPIO_Set_H(x, y);
// #define SET_GPIO_L(x, y)               M_GPIO_Set_L(x, y);
// #define READ_GPIO_PIN(x, y)            M_GPIO_Read(x, y);

//#define SET_GPIO_H(x, y)               (x->BSRR = x##_PIN) //GPIO_SetBits(x, x##_PIN)
//#define SET_GPIO_L(x, y)               (x->BSRR = x##_PIN << 16) //GPIO_ResetBits(x, x##_PIN)
//#define READ_GPIO_PIN(x, y)            (((x->IDR & x##_PIN) != 0) ? 1 : 0) //GPIO_ReadInputDataBit(x, x##_PIN)

#endif /* INC_GPIO_DEFS_H_ */
