/*
 * stm32g431rbxx_gpio_driver.h
 *
 *  Created on: 26 Kas 2026
 *      Author: Yiğit Durmaz
 */

#ifndef DRIVERS_SRC_STM32G431RBXX_GPIO_DRIVER_H_
#define DRIVERS_SRC_STM32G431RBXX_GPIO_DRIVER_H_

#include "stm32g431rbxx.h"
#include <stdint.h>

typedef struct
{
    uint8_t GPIO_PinNumber;        // @GPIO_PIN_NUMBERS
    uint8_t GPIO_PinMode;          // @GPIO_PIN_MODES
    uint8_t GPIO_PinSpeed;         // @GPIO_PIN_SPEED
    uint8_t GPIO_PinPuPdControl;   // @GPIO_PIN_PUPD
    uint8_t GPIO_PinOPType;        // @GPIO_PIN_OPTYPE
    uint8_t GPIO_PinAltFunMode;    // 0–15 (AF0–AF15)
} GPIO_PinConfig_t;


typedef struct {

	GPIO_RegDef_t *pGPIOx;
	GPIO_PinConfig_t GPIO_PinConfig;
}GPIO_Handle_t;
#define GPIO_PIN_NO_0	  0
#define GPIO_PIN_NO_1	  1
#define GPIO_PIN_NO_2	  2
#define GPIO_PIN_NO_3	  3
#define GPIO_PIN_NO_4	  4
#define GPIO_PIN_NO_5	  5
#define GPIO_PIN_NO_6	  6
#define GPIO_PIN_NO_7	  7
#define GPIO_PIN_NO_8	  8
#define GPIO_PIN_NO_9	  9
#define GPIO_PIN_NO_10	  10
#define GPIO_PIN_NO_11	  11
#define GPIO_PIN_NO_12	  12
#define GPIO_PIN_NO_13	  13
#define GPIO_PIN_NO_14	  14
#define GPIO_PIN_NO_15	  15

#define GPIO_MODE_INPUT		0
#define GPIO_MODE_OUT 		1
#define GPIO_MODE_ALTFN		2
#define GPIO_MODE_ANALOG	3
#define GPIO_MODE_IT_FT		4
#define GPIO_MODE_IT_RT		5
#define GPIO_MODE_IT_RFT	6

#define GPIO_OP_TYPE_PP		0
#define GPIO_OP_TYPE_OD		1

#define GPIO_SPEED_LOW 		0
#define GPIO_SPEED_MEDIUM 	1
#define GPIO_SPEED_FAST 	2
#define GPIO_SPEED_HIGH 	3

#define GPIO_NO_PUPD 		0
#define GPIO_PIN_PU				1
#define GPIO_PIN_PD				2
/*
 * Clock kontrolü
 */
void GPIO_PeriClockControl(GPIO_RegDef_t *pGPIOx, uint8_t EnorDi);

/*
 * Init / DeInit
 */
void GPIO_Init(GPIO_Handle_t *pGPIOHandle);
void GPIO_DeInit(GPIO_RegDef_t *pGPIOx);

/*
 * Okuma / yazma
 */
uint8_t  GPIO_ReadFromInputPin(GPIO_RegDef_t *pGPIOx, uint8_t PinNumber);
uint16_t GPIO_ReadFromInputPort(GPIO_RegDef_t *pGPIOx);
void     GPIO_WriteToOutputPin(GPIO_RegDef_t *pGPIOx, uint8_t PinNumber, uint8_t Value);
void     GPIO_WriteToOutputPort(GPIO_RegDef_t *pGPIOx, uint16_t Value);
void     GPIO_ToggleOutputPin(GPIO_RegDef_t *pGPIOx, uint8_t PinNumber);

/*
 * Kesme
 */
void GPIO_IRQConfig(uint8_t IRQNumber, uint8_t EnorDi);
void GPIO_IRQPriorityConfig(uint8_t IRQNumber, uint32_t IRQPriority);
void GPIO_IRQHandling(uint8_t PinNumber);
#endif /* DRIVERS_SRC_STM32G431RBXX_GPIO_DRIVER_H_ */

