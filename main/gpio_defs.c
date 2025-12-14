#include <stdbool.h>
/*
 * gpio_defs.c
 *
 *  Created on: Feb 27, 2024
 *      Author: Osprey Staff
 */
#include "gpio_defs.h"
#include "defines.h"

uint8_t led_solid = false;
uint8_t button_state = BUTTON_NO_PRESS;

// void M_GPIO_Pin_Setting(uint8_t GPIOx, uint8_t nPin, uint8_t mode)
// {
  
// }
// void M_GPIO_Pin_Setting(GPIO_TypeDef *gpio, uint16_t nPin, GPIOSpeed_TypeDef speed, GPIOMode_TypeDef mode)
// {
//     GPIO_InitType GPIO_InitStruct;

//     GPIO_InitStruct.Pin = nPin;
//     GPIO_InitStruct.GPIO_Mode = mode;
//     //GPIO_InitStruct.Speed = speed;
		
//     GPIO_InitPeripheral(gpio, &GPIO_InitStruct);
// }

// void M_GPIO_Pin_Setting(GPIO_Module *GPIOx, uint16_t nPin, uint32_t mode)
// {
//     GPIO_InitType GPIO_InitStructure;

//     /* Check the parameters */
//     // assert_param(IS_GPIO_ALL_PERIPH(GPIOx));

//     /* Enable the GPIO Clock */
//     if (GPIOx == GPIOA)
//     {
//          RCC_EnableAPB2PeriphClk(RCC_APB2_PERIPH_GPIOA, ENABLE);
//     }
//     else if (GPIOx == GPIOB)
//     {
//          RCC_EnableAPB2PeriphClk(RCC_APB2_PERIPH_GPIOB, ENABLE);
//     }
//     else if (GPIOx == GPIOC)
//     {
//          RCC_EnableAPB2PeriphClk(RCC_APB2_PERIPH_GPIOC, ENABLE);
//     }
//     else if (GPIOx == GPIOF)
//     {
//          RCC_EnableAPB2PeriphClk(RCC_APB2_PERIPH_GPIOF, ENABLE);
//     }
//     else
//     {
//          return;
//     }

//     /* Configure the GPIO pin */
//     if (nPin <= GPIO_PIN_ALL)
//     {
//         GPIO_InitStruct(&GPIO_InitStructure);

//         GPIO_InitStructure.Pin = nPin;
//         GPIO_InitStructure.GPIO_Mode = mode;
//         if (mode == GPIO_MODE_INPUT)
//         {
//           GPIO_InitStructure.GPIO_Pull = GPIO_PULL_DOWN;
//         }
//         // GPIO_InitStructure.GPIO_Speed = speed;
//         GPIO_InitPeripheral(GPIOx, &GPIO_InitStructure);
//     }
//     m_system_delay_ms(20);
// }

// void M_GPIO_Set_H(GPIO_Module *GPIOx, uint16_t Pin)
// {
// 	GPIO_SetBits(GPIOx, Pin);
// }

// void M_GPIO_Set_L(GPIO_Module *GPIOx, uint16_t Pin)
// {
// 	GPIO_ResetBits(GPIOx, Pin);
// }

// uint8_t M_GPIO_Read(GPIO_Module *GPIOx, uint16_t Pin)
// {
//     return GPIO_ReadInputDataBit(GPIOx, Pin);
// }
