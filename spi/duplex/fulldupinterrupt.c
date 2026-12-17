#include "stm32g431rbxx.h"
#include "stm32g431rbxx_spi_driver.h"
#include "stm32g431rbxx_gpio_driver.h"
#include <string.h>
#include <stdio.h>

#define ACK          0xA5
#define NACK         0x5A
#define MAX_DENEME   3

#define DEMCR      (*(volatile uint32_t*)0xE000EDFC)
#define ITM_TER    (*(volatile uint32_t*)0xE0000E00)
#define ITM_STIM0  (*(volatile uint32_t*)0xE0000000)

void delay(uint32_t bekle)
{
	for(volatile uint32_t i =0; i<bekle; i++);
}

void SPI2_GPIO_Inits()
{
	GPIO_Handle_t SPIPins = {0};
	SPIPins.pGPIOx = GPIOB;
	SPIPins.GPIO_PinConfig.GPIO_PinMode = GPIO_MODE_ALTFN;
	SPIPins.GPIO_PinConfig.GPIO_PinAltFunMode = 5;
	SPIPins.GPIO_PinConfig.GPIO_PinOPType = GPIO_OP_TYPE_PP;
	SPIPins.GPIO_PinConfig.GPIO_PinPuPdControl = GPIO_NO_PUPD;

	SPIPins.GPIO_PinConfig.GPIO_PinNumber = GPIO_PIN_NO_13;
	GPIO_Init(&SPIPins);

	SPIPins.GPIO_PinConfig.GPIO_PinNumber = GPIO_PIN_NO_14;
	GPIO_Init(&SPIPins);

	SPIPins.GPIO_PinConfig.GPIO_PinNumber = GPIO_PIN_NO_15;
	GPIO_Init(&SPIPins);

	SPIPins.GPIO_PinConfig.GPIO_PinPuPdControl = GPIO_PIN_PU;
	SPIPins.GPIO_PinConfig.GPIO_PinNumber = GPIO_PIN_NO_12;
	GPIO_Init(&SPIPins);
}

void SPI2_Inits()
{
	SPI_Handle_t SPI2Handler = {0};
	SPI2Handler.pSPIx = SPI2;
	SPI2Handler.SPIConfig.SPI_BusConfig = SPI_BUS_CONFIG_FD;
	SPI2Handler.SPIConfig.SPI_DeviceMode = SPI_DEVICE_MODE_MASTER;
	SPI2Handler.SPIConfig.SPI_SclkSpeed = SPI_SCLK_SPEED_DIV32;
	SPI2Handler.SPIConfig.SPI_CPHA = SPI_CPHA_LOW;
	SPI2Handler.SPIConfig.SPI_CPOL = SPI_CPOL_LOW;
	SPI2Handler.SPIConfig.SPI_DS = SPI_DS_8BITS;
	SPI2Handler.SPIConfig.SPI_SSM = SPI_SSM_DI;

	SPI_Init(&SPI2Handler);
}

void GPIO_NotifyInit(void)
{
    GPIO_Handle_t notify = {0};

    notify.pGPIOx = GPIOB;
    notify.GPIO_PinConfig.GPIO_PinNumber      = GPIO_PIN_NO_10;
    notify.GPIO_PinConfig.GPIO_PinMode        = GPIO_MODE_IT_RT;   // LOW → HIGH = mesaj hazır
    notify.GPIO_PinConfig.GPIO_PinPuPdControl = GPIO_PIN_PD;       // ESP bağlı değilken LOW kalsın

    GPIO_Init(&notify);

    GPIO_IRQPriorityConfig(IRQ_NO_EXTI15_10, NVIC_IRQ_PRI15);
    GPIO_IRQConfig(IRQ_NO_EXTI15_10, ENABLE);
}

volatile uint8_t mesajHazir = 0;
uint8_t rxBuf[64];

void EXTI15_10_IRQHandler(void)
{
    GPIO_IRQHandling(GPIO_PIN_NO_10);   // EXTI bayrağını temizle
    mesajHazir = 1;                     // main'e "mesaj var" de
}

int __io_putchar(int ch)
{
    DEMCR   |= (1 << 24);           // trace birimini aç
    ITM_TER |= (1 << 0);            // port 0'ı aç
    while(!(ITM_STIM0 & 1));        // port hazır olana kadar bekle
    ITM_STIM0 = (uint8_t)ch;        // karakteri gönder
    return ch;
}

int main()
{
	SPI2_GPIO_Inits();
	SPI2_Inits();
	GPIO_NotifyInit();
	SPI_SSOEConfig(SPI2, ENABLE);

	while(1)
	{
		if(mesajHazir)
		{
			mesajHazir = 0;
			SPI_PeripheralControl(SPI2, ENABLE);
			while(SPI_GetFlagStatus(SPI2, SPI_RXNE_FLAG))
			{
				(void)*((__vo uint8_t*)&SPI2->DR);
			}
			(void)SPI2->SR;

			uint8_t dummy = 0xFF;
			uint8_t len = 0;

			SPI_SendData(SPI2, &dummy, 1);
			SPI_ReceiveData(SPI2, &len, 1);

			if(len > 63) len = 63;
			uint8_t dummy4[4] = {0xFF, 0xFF, 0xFF, 0xFF};
			for(uint8_t i = 0; i < len; i += 4)
			{
			    uint8_t n = (len - i >= 4) ? 4 : (len - i);

			    SPI_SendData(SPI2, dummy4, n);
			    SPI_ReceiveData(SPI2, &rxBuf[i], n);
			}
			SPI_PeripheralControl(SPI2, DISABLE);
			rxBuf[len] = '\0';
			printf("Gelen mesaj: %s\n", rxBuf);
		}
	}
}
