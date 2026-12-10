/*
 * spivarduino.c
 *
 *  Created on: 7 Ara 2026
 *      Author: Yiğit Durmaz
 */
#include "stm32g431rbxx.h"
#include "stm32g431rbxx_spi_driver.h"
#include "stm32g431rbxx_gpio_driver.h"
#include <string.h>
void delay(uint32_t bekle)
{
    for (volatile uint32_t i = 0; i < bekle; i++)
    {

    }
}
void SPI2_GPIO_Inits(void){
	GPIO_Handle_t SPIPins = {0};
	SPIPins.pGPIOx = GPIOB;
	SPIPins.GPIO_PinConfig.GPIO_PinMode = GPIO_MODE_ALTFN;
	SPIPins.GPIO_PinConfig.GPIO_PinAltFunMode = 5;
	SPIPins.GPIO_PinConfig.GPIO_PinOPType = GPIO_OP_TYPE_PP;
	SPIPins.GPIO_PinConfig.GPIO_PinPuPdControl = GPIO_NO_PUPD;
	SPIPins.GPIO_PinConfig.GPIO_PinSpeed = GPIO_SPEED_FAST;

	SPIPins.GPIO_PinConfig.GPIO_PinNumber = GPIO_PIN_NO_13;
	GPIO_Init(&SPIPins);
	SPIPins.GPIO_PinConfig.GPIO_PinNumber = GPIO_PIN_NO_15;
	GPIO_Init(&SPIPins);
	SPIPins.GPIO_PinConfig.GPIO_PinNumber = GPIO_PIN_NO_12;
	GPIO_Init(&SPIPins);
}

void SPI2_Inits()
{
	SPI_Handle_t SPI2Handler = {0};
	SPI2Handler.pSPIx = SPI2;
	SPI2Handler.SPIConfig.SPI_BusConfig = SPI_BUS_CONFIG_FD;
	SPI2Handler.SPIConfig.SPI_DeviceMode = SPI_DEVICE_MODE_MASTER;
	SPI2Handler.SPIConfig.SPI_SclkSpeed = SPI_SCLK_SPEED_DIV8;
	SPI2Handler.SPIConfig.SPI_CPHA = SPI_CPHA_LOW;
	SPI2Handler.SPIConfig.SPI_CPOL = SPI_CPOL_LOW;
	SPI2Handler.SPIConfig.SPI_DS = SPI_DS_8BITS;
	SPI2Handler.SPIConfig.SPI_SSM = SPI_SSM_DI;

	SPI_Init(&SPI2Handler);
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

int main(){
	char datatosend [] = "Hasan2SalakOsman4";
	GPIO_ButtonInit();
	SPI2_GPIO_Inits();
	SPI2_Inits();
	SPI_SSOEConfig(SPI2, ENABLE);


	for(;;)
	{
        if(GPIO_ReadFromInputPin(GPIOC, GPIO_PIN_NO_13) == 1)
        {
            delay(250000);
            SPI_PeripheralControl(SPI2, ENABLE);

            uint8_t Len = strlen(datatosend);
            SPI_SendData(SPI2, &Len, 1);
            SPI_SendData(SPI2, (uint8_t*)datatosend, Len);

            SPI_PeripheralControl(SPI2, DISABLE);

            while(GPIO_ReadFromInputPin(GPIOC, GPIO_PIN_NO_13));
            delay(250000);
        }
	}
}
