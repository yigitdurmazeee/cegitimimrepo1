#include "stm32g431rbxx.h"
#include "stm32g431rbxx_spi_driver.h"
#include "stm32g431rbxx_gpio_driver.h"
#include <string.h>
#include <stdio.h>

#define MAX_LEN     64

#define DEMCR      (*(volatile uint32_t*)0xE000EDFC)
#define ITM_TER    (*(volatile uint32_t*)0xE0000E00)
#define ITM_STIM0  (*(volatile uint32_t*)0xE0000000)

/* ---------- global'ler ---------- */
SPI_Handle_t SPI2Handle;            // ISR de kullanacak → global olmak zorunda

uint8_t rxBuf[MAX_LEN];
volatile uint8_t ReadByte;
volatile uint8_t rcvStop    = 0;    // callback '\0' görünce 1 yapar
volatile uint8_t mesajHazir = 0;    // EXTI 1 yapar

/* ---------- printf → SWO ---------- */
int __io_putchar(int ch)
{
    DEMCR   |= (1 << 24);
    ITM_TER |= (1 << 0);
    while(!(ITM_STIM0 & 1));
    ITM_STIM0 = (uint8_t)ch;
    return ch;
}

/* ---------- init'ler ---------- */
void SPI2_GPIO_Inits(void)
{
    GPIO_Handle_t SPIPins = {0};
    SPIPins.pGPIOx = GPIOB;
    SPIPins.GPIO_PinConfig.GPIO_PinMode        = GPIO_MODE_ALTFN;
    SPIPins.GPIO_PinConfig.GPIO_PinAltFunMode  = 5;
    SPIPins.GPIO_PinConfig.GPIO_PinOPType      = GPIO_OP_TYPE_PP;
    SPIPins.GPIO_PinConfig.GPIO_PinPuPdControl = GPIO_NO_PUPD;

    SPIPins.GPIO_PinConfig.GPIO_PinNumber = GPIO_PIN_NO_13;  GPIO_Init(&SPIPins); // SCK
    SPIPins.GPIO_PinConfig.GPIO_PinNumber = GPIO_PIN_NO_14;  GPIO_Init(&SPIPins); // MISO
    SPIPins.GPIO_PinConfig.GPIO_PinNumber = GPIO_PIN_NO_15;  GPIO_Init(&SPIPins); // MOSI

    SPIPins.GPIO_PinConfig.GPIO_PinPuPdControl = GPIO_PIN_PU;
    SPIPins.GPIO_PinConfig.GPIO_PinNumber = GPIO_PIN_NO_12;  GPIO_Init(&SPIPins); // NSS
}

void SPI2_Inits(void)
{
    SPI2Handle.pSPIx = SPI2;
    SPI2Handle.SPIConfig.SPI_BusConfig  = SPI_BUS_CONFIG_FD;
    SPI2Handle.SPIConfig.SPI_DeviceMode = SPI_DEVICE_MODE_MASTER;
    SPI2Handle.SPIConfig.SPI_SclkSpeed  = SPI_SCLK_SPEED_DIV32;
    SPI2Handle.SPIConfig.SPI_CPHA       = SPI_CPHA_LOW;
    SPI2Handle.SPIConfig.SPI_CPOL       = SPI_CPOL_LOW;
    SPI2Handle.SPIConfig.SPI_DS         = SPI_DS_8BITS;
    SPI2Handle.SPIConfig.SPI_SSM        = SPI_SSM_DI;

    SPI_Init(&SPI2Handle);
}

void GPIO_NotifyInit(void)
{
    GPIO_Handle_t notify = {0};
    notify.pGPIOx = GPIOB;
    notify.GPIO_PinConfig.GPIO_PinNumber      = GPIO_PIN_NO_10;
    notify.GPIO_PinConfig.GPIO_PinMode        = GPIO_MODE_IT_RT;
    notify.GPIO_PinConfig.GPIO_PinPuPdControl = GPIO_PIN_PD;
    GPIO_Init(&notify);

    GPIO_IRQPriorityConfig(IRQ_NO_EXTI15_10, NVIC_IRQ_PRI15);
    GPIO_IRQConfig(IRQ_NO_EXTI15_10, ENABLE);
}

/* ---------- ISR'ler ---------- */
void EXTI15_10_IRQHandler(void)
{
    GPIO_IRQHandling(GPIO_PIN_NO_10);
    mesajHazir = 1;
}

void SPI2_IRQHandler(void)
{
    SPI_IRQHandling(&SPI2Handle);   // TXE / RXNE / OVR → driver halleder
}

/* ---------- callback: driver RX bitince çağırır ---------- */
void SPI_ApplicationEventCallback(SPI_Handle_t *pSPIHandle, uint8_t AppEv)
{
    static uint32_t i = 0;

    if(AppEv == SPI_EVENT_RX_CMPLT)
    {
        rxBuf[i++] = ReadByte;

        if(ReadByte == '\0' || i == MAX_LEN)
        {
            rxBuf[MAX_LEN - 1] = '\0';   // taşmaya karşı garanti
            rcvStop = 1;
            i = 0;
        }
    }
    else if(AppEv == SPI_EVENT_OVR_ERR)
    {
        SPI_ClearOVRFlag(pSPIHandle->pSPIx);
    }
}

/* ---------- main ---------- */
int main(void)
{
    uint8_t dummy = 0xFF;

    SPI2_GPIO_Inits();
    SPI2_Inits();
    SPI_SSOEConfig(SPI2, ENABLE);

    SPI_IRQPriorityConfig(IRQ_NO_SPI2, NVIC_IRQ_PRI15);
    SPI_IRQConfig(IRQ_NO_SPI2, ENABLE);

    GPIO_NotifyInit();

    while(1)
    {
        /* 1 */ while(!mesajHazir);

        /* 2 */ GPIO_IRQConfig(IRQ_NO_EXTI15_10, DISABLE);

        /* 3 */ SPI_PeripheralControl(SPI2, ENABLE);       // CS LOW

        // eski çöp baytları temizle
        while(SPI_GetFlagStatus(SPI2, SPI_RXNE_FLAG))
            (void)*((__vo uint8_t*)&SPI2->DR);
        (void)SPI2->SR;

        rcvStop = 0;

        /* 4–5 */
        while(!rcvStop)
        {
            while(SPI_SendDataIT(&SPI2Handle, &dummy, 1) == SPI_BUSY_IN_TX);
            while(SPI_ReceiveDataIT(&SPI2Handle, (uint8_t*)&ReadByte, 1) == SPI_BUSY_IN_RX);
        }

        /* 6 */ while(SPI_GetFlagStatus(SPI2, SPI_BUSY_FLAG));
                SPI_PeripheralControl(SPI2, DISABLE);      // CS HIGH

        /* 7 */ printf("Gelen mesaj: %s\n", &rxBuf[1]);   // [0] = uzunluk baytı

        /* 8 */ mesajHazir = 0;
                GPIO_IRQConfig(IRQ_NO_EXTI15_10, ENABLE);
    }
}
