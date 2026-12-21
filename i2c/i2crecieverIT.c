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
#include <stdio.h>
#define SLAVE_ADDR   0x68
#define CMD_LEN       0x51
#define CMD_DATA      0x52

#define DEMCR      (*(volatile uint32_t*)0xE000EDFC)
#define ITM_TER    (*(volatile uint32_t*)0xE0000E00)
#define ITM_STIM0  (*(volatile uint32_t*)0xE0000000)

void delay(uint32_t bekle)
{
    for (volatile uint32_t i = 0; i < bekle; i++);
}

I2C_Handle_t I2C1Handler = {0};
uint8_t rxBuf[64];
volatile uint8_t txBitti = 0;
volatile uint8_t rxBitti = 0;

int __io_putchar(int ch)
{
    DEMCR   |= (1 << 24);           // trace birimini aç
    ITM_TER |= (1 << 0);            // ITM port 0'ı aç
    while(!(ITM_STIM0 & 1));        // port hazır olana kadar bekle
    ITM_STIM0 = (uint8_t)ch;        // karakteri gönder
    return ch;
}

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

void I2C1_EV_IRQHandler(void)
{
    I2C_EV_IRQHandling(&I2C1Handler);
}

void I2C1_ER_IRQHandler(void)
{
    I2C_ER_IRQHandling(&I2C1Handler);
}

void I2C_ApplicationEventCallback(I2C_Handle_t *pI2CHandle, uint8_t AppEv)
{
    if(AppEv == I2C_EV_TX_CMPLT)       txBitti = 1;
    else if(AppEv == I2C_EV_RX_CMPLT)  rxBitti = 1;
    else                               printf("I2C hata: %d\n", AppEv);
}


int main()
{
	uint8_t cmd, len;

	I2C1_GPIOInits();
	I2C1_Inits();
	GPIO_ButtonInit();
	I2C_PeripheralControl(I2C1, ENABLE);


    I2C_IRQInterruptConfig(IRQ_NO_I2C1_EV, ENABLE);
    I2C_IRQInterruptConfig(IRQ_NO_I2C1_ER, ENABLE);
	for(;;)
	{
		while(!GPIO_ReadFromInputPin(GPIOC, GPIO_PIN_NO_13));
		delay(250000);

		cmd = CMD_LEN;
		txbitti = 0;
        while(I2C_MasterSendDataIT(&I2C1Handler, &cmd, 1, SLAVE_ADDR) != I2C_READY);
        while(!txBitti);
        delay(50000);

        rxBitti = 0;
        while(I2C_MasterReceiveDataIT(&I2C1Handler, &len, 1, SLAVE_ADDR) != I2C_READY);
        while(!rxBitti);
        if(len > 63) len = 63;

        cmd=CMD_DATA;
        txbitti = 0;
		while(I2C_MasterSendDataIT(&I2C1Handler, &cmd,1 , SLAVE_ADDR) != I2C_READY);
		while(!txBitti);
		delay(50000);

		rxBitti = 0;
		while(I2C_MasterReceiveDataIT(&I2C1Handler, &rxBuf, len, SLAVE_ADDR) != I2C_READY);
		while(!rxBitti);

		rxBuf[len] = '\0';
		printf("Gelen: %s\n", rxBuf);

	}
}
