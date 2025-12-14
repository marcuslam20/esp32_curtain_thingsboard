#ifndef DEFINE_H
#define DEFINE_H

#include <stdio.h>
#include <stdint.h>
#include <math.h>
#include <string.h>
#include <time.h>
// #include "n32g030.h"
// #include "log.h"

// #include "n32g030_gpio.h"
#include "cmt2300a_hal.h"

extern uint8_t led_solid;
extern uint8_t button_state;

// #define DEV_KIT
//#define SIMULATE_MOTOR
// #ifdef SIMULATE_MOTOR
// #define SIMULATE_MOTOR_GPIOX GPIOB
// #define SIMULATE_MOTOR_1_PIN GPIO_PIN_12
// #define SIMULATE_MOTOR_2_PIN GPIO_PIN_13
// #endif //SIMULATE_MOTOR

// #define UID_ADRESS ((uint32_t)0x1FFFF4FC)

//LPUART for bluetooth moudule
// #define LPUART_RCC 				RCC_LPUARTCLK_SRC_APB1
// #define LPUARTx_GPIO 			GPIOA
// #define LPUARTx_RxPin 			GPIO_PIN_3
// #define LPUARTx_TxPin 			GPIO_PIN_4
// #define LPUARTx_Rx_GPIO_AF  	GPIO_AF6_LPUART
// #define LPUARTx_Tx_GPIO_AF  	GPIO_AF10_LPUART
// #define LPUARTx_GPIO_CLK    	RCC_APB2_PERIPH_GPIOA
// #define LPUARTx_RCC_CLK     	RCC_APB1_PERIPH_LPUART
// #define BLT_GPIOX               GPIOB
// #define BLT_SLEEP_CTRL_PIN      GPIO_PIN_13 // LOW for sleep mode
// #define BLT_WAKE_UP_PIN         GPIO_PIN_14
// #define BLT_WAKE_UP_PORT_SOURCE GPIOB_PORT_SOURCE
// #define BLT_WAKE_UP_PIN_SOURCE  GPIO_PIN_SOURCE14
// #define BLT_WAKE_UP_EXTI_LINE   EXTI_LINE14
// #define BLT_WAKE_UP_IRQn        EXTI4_15_IRQn

#define MOTOR_DEFAULT_LEFT 		0
#define MOTOR_DEFAULT_RIGHT 	1
#define LEARNING_START 			0
#define LEARNING_STOP 			1
#define LEARNING_2ND_START      2
#define LEARNING_2ND_STOP       3
#define WORKSTATE_STANDBY       0
#define WORKSTATE_LEARNING      1
#define WORKSTATE_SUCCESS       2
#define WORKSTATE_FAIL          3

// #define TEMP_SET_DEFAULT 		40
// #define LUMI_SET_DEFAULT 		40

// #define MOTOR_GPIOX 			GPIOA
// #define MOTOR_APB2_GPIOX 		RCC_APB2_PERIPH_GPIOA
// #define MOTOR_IN1_PIN          GPIO_PIN_12
// #define MOTOR_IN2_PIN          GPIO_PIN_11
// #define MOTOR_SLEEP_MODE_PIN    GPIO_PIN_2             
// #define MOTOR_CW_CCW_PIN 		MOTOR_IN1_PIN
// #define MOTOR_PWM_PIN 		MOTOR_IN2_PIN

// #define IO_12V_MOTOR_CONTROL_GPIOX GPIOF
// #define IO_12V_MOTOR_CONTROL_PIN GPIO_PIN_6
// #define IO_12V_MOTOR_GPIO_CLK RCC_APB2_PERIPH_GPIOF

// #define ROTATE_LEFT 			false
// #define ROTATE_RIGHT 			true
// #define IGNORE_POSITION_TARGET  -1
// #define IGNORE_ROTATE_STOP      -2

// #define LEFT_SIDE false
// #define RIGHT_SIDE true

// #define HALL_SENSOR_GPIOX GPIOB
// #define HALL_SENSOR_PORT_SOURCE GPIOB_PORT_SOURCE
// #define HALL_SENSOR_1_PIN GPIO_PIN_10
// #define HALL_SENSOR_2_PIN GPIO_PIN_11
// #define HALL_SENSOR_3_PIN GPIO_PIN_2
// #define HALL_SENSOR_1_PIN_SOURCE GPIO_PIN_SOURCE10
// #define HALL_SENSOR_2_PIN_SOURCE GPIO_PIN_SOURCE11
// #define HALL_SENSOR_3_PIN_SOURCE GPIO_PIN_SOURCE2
// #define HALL_SENSOR_APB2_GPIOX RCC_APB2_PERIPH_GPIOB
// #define HALL_SENSOR_1_EXTI_LINE EXTI_LINE10
// #define HALL_SENSOR_2_EXTI_LINE EXTI_LINE11
// #define HALL_SENSOR_3_EXTI_LINE EXTI_LINE2
// #define HALL_SENSOR_IRQn EXTI4_15_IRQn
// #define HALL_SENSOR_ENDSTOP_IRQn EXTI2_3_IRQn

// #define LDR_GPIOX GPIOB
// #define LDR_PIN GPIO_PIN_1
// #define LDR_PARAM_A 1
// #define LDR_PARAM_B 0
// #define LDR_ADC_CH ADC_CH_9_PB1
// #define LDR_REF_RESISTOR 100000
// luminosity = LDR_PARAM_A*ADC_VALUE + LDR_PARAM_B
// #define LDR_VALUE_MAX 100.0
// #define LDR_VALUE_MAX 275

// #define RF_CSB_GPIOX GPIOA
// #define RF_CSB_PIN GPIO_PIN_4
// #define RF_DIO_GPIOX 
// #define RF_DIO_PIN
// #define RF_FCSB_GPIOX
// #define RF_FCSB_PIN
// #define RF_SCLK_GPIOX
// #define RF_SCLK_PIN

//ADC0 for battery voltage measre
// #define BAT_GPIOX GPIOA
// #define BAT_PIN GPIO_PIN_0
// #define BAT_ADC_CHANNEL 1
// #define BAT_ADC_CH ADC_CH_0_PA0
// #define ADC_MAX_REF 0xFFF
// #define BAT_MAX_VOLTAGE 4.2
// #define BAT_MIN_VOLTAGE 3.3
// #define ADC_REF_VOLTAGE 3.45

// #define IO_LED_GPIOX GPIOB
// #define IO_LED_D0_PIN GPIO_PIN_0
// #define IO_LED_D1_PIN GPIO_PIN_1
// #define IO_LED_D2_PIN GPIO_PIN_6
// #define IO_LED_D3_PIN GPIO_PIN_7
// #define IO_3V3_CONTROL_GPIOX IO_LED_GPIOX
// #define IO_3V3_CONTROL_PIN GPIO_PIN_15
// #define IO_LED_GPIO_CLK RCC_APB2_PERIPH_GPIOB

// #define LED_ON(GPIOX,GPIO_PIN) GPIO_ResetBits(GPIOX,GPIO_PIN_0)
// #define LED_OFF(GPIOX,GPIO_PIN) GPIO_SetBits(GPIOX,GPIO_PIN_0)

#define LED_ON(GPIO_PIN) GPIO_ResetBits(GPIO_PIN)
#define LED_OFF(GPIO_PIN) GPIO_SetBits(GPIO_PIN)

// #define IO_3V3_BLE_CONTROL_GPIOX GPIOA
// #define IO_3V3_BLE_CONTROL_PIN GPIO_PIN_8
// #define IO_3V3_BLE_GPIO_CLK RCC_APB2_PERIPH_GPIOA




// #define DEBUG_UART          USART1
// #define DEBUG_UART_CLK      RCC_APB2_PERIPH_USART1
// #define DEBUG_UART_GPIO     GPIOA
// #define DEBUG_UART_GPIO_CLK     RCC_APB2_PERIPH_GPIOA
// #define DEBUG_UART_RxPin        GPIO_PIN_10
// #define DEBUG_UART_TxPin        GPIO_PIN_9
// #define DEBUG_UART_Rx_GPIO_AF   GPIO_AF4_USART1
// #define DEBUG_UART_Tx_GPIO_AF   GPIO_AF4_USART1


//Counter TIM1 for delay
// #define DELAY_MS_TIM3_TICK 10
// #define TIM3_MAX_COUNTER 9999
// #define PRESCALER_48MHZ 2399 // 20KHz for sysclock 48MHz
// #define PRESCALER_16MHZ 799 // 20KHz for sysclock 16MHz
// #define PRESCALER_12MHZ 599 // 20KHz for sysclock 12MHz

// #define MATCH_INDEX_STOP_CURTAIN 13
// #define MATCH_INDEX_STOP_LEARNING 12
// #define MATCH_INDEX_RESET 12

// #define MAIN_PAGE_127_BASE (uint32_t)0x0800FE00


// static void delay_1_ms(){
//     // uint16_t startCounter = TIM_GetCnt(TIM3);
//     // uint16_t endCounter = startCounter + DELAY_MS_TIM3_TICK;
//     // if(endCounter>TIM3_MAX_COUNTER){
//     //     endCounter -= TIM3_MAX_COUNTER;
//     //     while(TIM_GetCnt(TIM3)>startCounter);
//     // }
//     // while( TIM_GetCnt(TIM3)< endCounter);
// }

// static void delay_ms(int count){
//     int i =0;
//     for(i=0;i<count;i++){
//         // delay_1_ms();
//         delay(1);
//     }
// }
#define delay_ms(x) vTaskDelay(pdMS_TO_TICKS(x))
#define CPU_UID_FULL ((uint8_t)0x0C)
#define CPU_UID_SHORT 6
#define CPU_UID_OFFSET 3
#define CPU_UID_SEND_OFFSET 3
// #define CPU_UID_RECEIVE_OFFSET 9
// #define CPU_UID_RECEIVE_OFFSET 9
// #define CPU_UID_DB_REMOTE_OFFSET 18
// #define CPU_UID_DB_GATEWAY_OFFSET 24

#define BUTTON_NO_PRESS 0
#define BUTTON_PRESS_SINGLE 1
#define BUTTON_PRESS_DOUBLE 2
#define BUTTON_PRESS_TRIPLE 3
#define BUTTON_PRESS_QUADRA 4
#define BUTTON_PRESS_PENTA 5
#define BUTTON_RESET_PRESS 6
#define BUTTON_PRESS_PAIR 7
// #define BUTTON_PRESS_POWER_OFF 8
// #define BUTTON_BLUETOOTH_PAIR 9
// #define BUTTON_HOLD_LOOP_COUNT 10

#define BUTTON_HOLD_5S 800
#define BUTTON_HOLD_8S 1500
// #define BUTTON_PRESS_1S 250

#define BUTTON_PRESS_1S 200
#define BUTTON_RESET_HOLD 50
#define BUTTON_POWER_HOLD 200

// #define TASK_5S 9
// #define TASK_1S 2
// #define TASK_LOOP_500MS 25 

#define GPIOA 1
#define GPIOB 2


#define CMT_CSB_GPIO                GPIOB
#define CMT_CSB_GPIO_PIN            26

#define CMT_FCSB_GPIO               GPIOB
#define CMT_FCSB_GPIO_PIN           22

#define CMT_SCLK_GPIO               GPIOB
#define CMT_SCLK_GPIO_PIN           23
                             
#define CMT_SDIO_GPIO               GPIOB
#define CMT_SDIO_GPIO_PIN           27

#define CMT_GPIO1_GPIO              GPIOB
#define CMT_GPIO1_GPIO_PIN          14

#define CMT_GPIO2_GPIO              GPIOB
#define CMT_GPIO2_GPIO_PIN          19

#define CMT_GPIO3_GPIO              GPIOB
#define CMT_GPIO3_GPIO_PIN          21

#define CMT_GPIO4_GPIO              GPIOA
#define CMT_GPIO4_GPIO_PIN          15

// #define RF_RX_OK_IN_PORT        GPIOB
#define RF_RX_OK_IN_PIN         CMT_GPIO2_GPIO_PIN
// #define RF_RX_OK_IN_EXTI_LINE   EXTI_LINE8
// #define RF_RX_OK_IN_PORT_SOURCE GPIOB_PORT_SOURCE
// #define RF_RX_OK_IN_PIN_SOURCE  GPIO_PIN_SOURCE8
// #define RF_RX_OK_IN_IRQn        EXTI4_15_IRQn

#define MOTOR_S1_IN_PORT        GPIOA
#define MOTOR_S1_IN_PIN         1
// #define MOTOR_S1_IN_EXTI_LINE   EXTI_LINE1
// #define MOTOR_S1_IN_PORT_SOURCE GPIOA_PORT_SOURCE
// #define MOTOR_S1_IN_PIN_SOURCE  GPIO_PIN_SOURCE1
// #define MOTOR_S1_IN_IRQn        EXTI0_1_IRQn

// #define MOTOR_S2_IN_PORT        GPIOA
// #define MOTOR_S2_IN_PIN         GPIO_PIN_7
// #define MOTOR_S2_IN_EXTI_LINE   EXTI_LINE7
// #define MOTOR_S2_IN_PORT_SOURCE GPIOA_PORT_SOURCE
// #define MOTOR_S2_IN_PIN_SOURCE  GPIO_PIN_SOURCE7
// #define MOTOR_S2_IN_IRQn        EXTI4_15_IRQn

// #define RM_S1_IN_PORT        GPIOA
// #define RM_S1_IN_PIN         GPIO_PIN_12
// #define RM_S1_IN_EXTI_LINE   EXTI_LINE12
// #define RM_S1_IN_PORT_SOURCE GPIOA_PORT_SOURCE
// #define RM_S1_IN_PIN_SOURCE  GPIO_PIN_SOURCE12
// #define RM_S1_IN_IRQn        EXTI4_15_IRQn

// #define RM_S2_IN_PORT        GPIOA
// #define RM_S2_IN_PIN         GPIO_PIN_11
// #define RM_S2_IN_EXTI_LINE   EXTI_LINE11
// #define RM_S2_IN_PORT_SOURCE GPIOA_PORT_SOURCE
// #define RM_S2_IN_PIN_SOURCE  GPIO_PIN_SOURCE11
// #define RM_S2_IN_IRQn        EXTI4_15_IRQn

// #define RM_S3_IN_PORT        GPIOA
// #define RM_S3_IN_PIN         GPIO_PIN_10
// #define RM_S3_IN_EXTI_LINE   EXTI_LINE10
// #define RM_S3_IN_PORT_SOURCE GPIOA_PORT_SOURCE
// #define RM_S3_IN_PIN_SOURCE  GPIO_PIN_SOURCE10
// #define RM_S3_IN_IRQn        EXTI4_15_IRQn

// #define RM_S4_IN_PORT        GPIOA
// #define RM_S4_IN_PIN         GPIO_PIN_9
// #define RM_S4_IN_EXTI_LINE   EXTI_LINE9
// #define RM_S4_IN_PORT_SOURCE GPIOA_PORT_SOURCE
// #define RM_S4_IN_PIN_SOURCE  GPIO_PIN_SOURCE9
// #define RM_S4_IN_IRQn        EXTI4_15_IRQn

// #define RM_S5_IN_PORT        GPIOA
// #define RM_S5_IN_PIN         GPIO_PIN_8
// #define RM_S5_IN_EXTI_LINE   EXTI_LINE8
// #define RM_S5_IN_PORT_SOURCE GPIOA_PORT_SOURCE
// #define RM_S5_IN_PIN_SOURCE  GPIO_PIN_SOURCE8
// #define RM_S5_IN_IRQn        EXTI4_15_IRQn

#define CMT_GPIO_MODE_INPUT 1
#define CMT_GPIO_MODE_OUTPUT_PP 2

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
// #define SYSTICK_10MS                    ((uint32_t)100)
// #define SYSTICK_100MS                    ((uint32_t)10)

// #define CONTROL_COMMAND_SOURCE_TUYA 0
// #define CONTROL_COMMAND_SOURCE_REMOTE 1
// #define CONTROL_COMMAND_SOURCE_MAIN 2
// #define AI_ROUTE 0
// void M_GPIO_Pin_Setting(uint8_t GPIOx, uint8_t nPin, uint8_t mode);

#endif
