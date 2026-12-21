/*
 * i2c.c
 *
 *  Created on: 19 Ara 2026
 *      Author: Yiğit Durmaz
 */
#include "stm32g431rbxx.h"
#include "stm32g431rbxx_i2c_driver.h"
#include "stm32g431rbxx_gpio_driver.h"
#include <string.h>
#define SLAVE_ADDR   0x68
void delay(uint32_t bekle)
{
    for (volatile uint32_t i = 0; i < bekle; i++);
}

I2C_Handle_t I2C1Handler = {0};

void I2C1_GPIOInits()
{
	GPIO_Handle_t I2C1Pins = {0};
	I2C1Pins.pGPIOx = GPIOB;
	I2C1Pins.GPIO_PinConfig.GPIO_PinMode = GPIO_MODE_ALTFN;
	I2C1Pins.GPIO_PinConfig.GPIO_PinAltFunMode = 4;
	I2C1Pins.GPIO_PinConfig.GPIO_PinOPType = GPIO_OP_TYPE_OD;
	I2C1Pins.GPIO_PinConfig.GPIO_PinPuPdControl = GPIO_NO_PUPD;

	I2C1Pins.GPIO_PinConfig.GPIO_PinNumber = GPIO_PIN_NO_8;
	GPIO_Init(&I2C1Pins);
	I2C1Pins.GPIO_PinConfig.GPIO_PinNumber = GPIO_PIN_NO_9;
	GPIO_Init(&I2C1Pins);

}

void I2C1_Inits()
{
	I2C1Handler.pI2Cx = I2C1;
	I2C1Handler.I2C_Config.I2C_Timing = I2C_TIMING_SM_16MHZ;
	I2C1Handler.I2C_Config.I2C_DeviceAddress = 0x61;
	I2C_Init(&I2C1Handler);
}

void GPIO_ButtonInit(void)
{
	GPIO_Handle_t button = {0};

	button.pGPIOx = GPIOC;
	button.GPIO_PinConfig.GPIO_PinNumber = GPIO_PIN_NO_13;
	button.GPIO_PinConfig.GPIO_PinMode = GPIO_MODE_INPUT;
	button.GPIO_PinConfig.GPIO_PinPuPdControl = GPIO_NO_PUPD;

	GPIO_Init(&button);
}

int main()
{
	I2C1_GPIOInits();
	I2C1_Inits();
	GPIO_ButtonInit();
	I2C_PeripheralControl(I2C1, ENABLE);
	char veri[]= "yigitdurmaz";
	for(;;)
	{
		while(!GPIO_ReadFromInputPin(GPIOC, GPIO_PIN_NO_13));
		delay(250000);
		I2C_MasterSendData(&I2C1Handler, (uint8_t*)veri, strlen(veri), SLAVE_ADDR);
	}
}
