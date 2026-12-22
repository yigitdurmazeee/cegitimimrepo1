/*
 * i2cslave.c
 *
 *  Created on: 22 Ara 2026
 *      Author: Yiğit Durmaz
 */



#include "stm32g431rbxx.h"
#include "stm32g431rbxx_i2c_driver.h"
#include "stm32g431rbxx_gpio_driver.h"
#include <string.h>
#include <stdio.h>

#define MY_ADDR      0x61
#define CMD_LEN      0x51
#define CMD_DATA     0x52

#define DEMCR      (*(volatile uint32_t*)0xE000EDFC)
#define ITM_TER    (*(volatile uint32_t*)0xE0000E00)
#define ITM_STIM0  (*(volatile uint32_t*)0xE0000000)


I2C_Handle_t I2C1Handler = {0};
uint8_t mesaj[] = "Merhaba ESP, ben STM32";


int __io_putchar(int ch)
{
    DEMCR   |= (1 << 24);
    ITM_TER |= (1 << 0);
    while(!(ITM_STIM0 & 1));
    ITM_STIM0 = (uint8_t)ch;
    return ch;
}

void I2C1_GPIOInits(void)
{
    GPIO_Handle_t I2C1Pins = {0};
    I2C1Pins.pGPIOx = GPIOB;
    I2C1Pins.GPIO_PinConfig.GPIO_PinMode        = GPIO_MODE_ALTFN;
    I2C1Pins.GPIO_PinConfig.GPIO_PinAltFunMode  = 4;
    I2C1Pins.GPIO_PinConfig.GPIO_PinOPType      = GPIO_OP_TYPE_OD;
    I2C1Pins.GPIO_PinConfig.GPIO_PinPuPdControl = GPIO_NO_PUPD;

    I2C1Pins.GPIO_PinConfig.GPIO_PinNumber = GPIO_PIN_NO_8;
    GPIO_Init(&I2C1Pins);
    I2C1Pins.GPIO_PinConfig.GPIO_PinNumber = GPIO_PIN_NO_9;
    GPIO_Init(&I2C1Pins);
}

void I2C1_Inits(void)
{
    I2C1Handler.pI2Cx = I2C1;
    I2C1Handler.I2C_Config.I2C_Timing        = I2C_TIMING_SM_16MHZ;
    I2C1Handler.I2C_Config.I2C_DeviceAddress = MY_ADDR;
    I2C_Init(&I2C1Handler);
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
    static uint8_t komut = 0;
    static uint8_t indeks = 0;
    uint8_t uzunluk = (uint8_t)strlen((char*)mesaj);

    if(AppEv == I2C_EV_DATA_RCV)
    {
        komut  = I2C_SlaveReceiveData(pI2CHandle->pI2Cx);
        indeks = 0;
    }
    else if(AppEv == I2C_EV_DATA_REQ)
    {
        if(komut == CMD_LEN)
        {
            I2C_SlaveSendData(pI2CHandle->pI2Cx, uzunluk);
        }
        else if(komut == CMD_DATA && indeks < uzunluk)
        {
            I2C_SlaveSendData(pI2CHandle->pI2Cx, mesaj[indeks++]);
        }
        else
        {
            I2C_SlaveSendData(pI2CHandle->pI2Cx, 0xFF);
        }
    }
    else if(AppEv == I2C_EV_STOP)
    {

    }
    else
    {
        printf("I2C hata: %d\n", AppEv);
    }
}

int main(void)
{
    I2C1_GPIOInits();
    I2C1_Inits();
    I2C_PeripheralControl(I2C1, ENABLE);

    I2C_SlaveEnableDisableCallbackEvents(I2C1, ENABLE);
    I2C_IRQInterruptConfig(IRQ_NO_I2C1_EV, ENABLE);
    I2C_IRQInterruptConfig(IRQ_NO_I2C1_ER, ENABLE);

    printf("Slave hazir, adres 0x%02X\n", MY_ADDR);

    while(1)
    {

    }
}
