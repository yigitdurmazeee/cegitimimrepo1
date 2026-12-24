/*
 * usartIT.c
 *
 *  Created on: 23 Ara 2026
 *      Author: Yiğit Durmaz
 */


#include "stm32g431rbxx.h"
#include "stm32g431rbxx_gpio_driver.h"
#include "stm32g431rbxx_usart_driver.h"
#include <string.h>

USART_Handle_t USART2Handle = {0};

uint8_t gelen;                          // kesmenin aldığı tek harf
char satir[64];                         // toplanan mesaj
volatile uint8_t mesajHazir = 0;

void delay(uint32_t bekle)
{
    for(volatile uint32_t i = 0; i < bekle; i++);
}

void GPIO_Inits(void)
{
    GPIO_Handle_t pin = {0};
    pin.pGPIOx = GPIOA;

    // PA2 = TX, PA3 = RX
    pin.GPIO_PinConfig.GPIO_PinMode        = GPIO_MODE_ALTFN;
    pin.GPIO_PinConfig.GPIO_PinAltFunMode  = 7;
    pin.GPIO_PinConfig.GPIO_PinOPType      = GPIO_OP_TYPE_PP;
    pin.GPIO_PinConfig.GPIO_PinPuPdControl = GPIO_PIN_PU;
    pin.GPIO_PinConfig.GPIO_PinNumber      = GPIO_PIN_NO_2;
    GPIO_Init(&pin);
    pin.GPIO_PinConfig.GPIO_PinNumber      = GPIO_PIN_NO_3;
    GPIO_Init(&pin);

    // PA5 = LED
    pin.GPIO_PinConfig.GPIO_PinMode        = GPIO_MODE_OUT;
    pin.GPIO_PinConfig.GPIO_PinPuPdControl = GPIO_NO_PUPD;
    pin.GPIO_PinConfig.GPIO_PinNumber      = GPIO_PIN_NO_5;
    GPIO_Init(&pin);
}

void USART2_Inits(void)
{
    USART2Handle.pUSARTx = USART2;
    USART2Handle.USART_Config.USART_Mode          = USART_MODE_TXRX;
    USART2Handle.USART_Config.USART_Baud          = USART_STD_BAUD_115200;
    USART2Handle.USART_Config.USART_NoOfStopBits  = USART_STOPBITS_1;
    USART2Handle.USART_Config.USART_WordLength    = USART_WORDLEN_8BITS;
    USART2Handle.USART_Config.USART_ParityControl = USART_PARITY_DISABLE;
    USART2Handle.USART_Config.USART_HWFlowControl = USART_HW_FLOW_CTRL_NONE;
    USART_Init(&USART2Handle);
}

void USART2_IRQHandler(void)
{
    USART_IRQHandling(&USART2Handle);
}

void USART_ApplicationEventCallback(USART_Handle_t *pUSARTHandle, uint8_t AppEv)
{
    static uint8_t i = 0;

    if(AppEv == USART_EV_RX_CMPLT)
    {
        if(!mesajHazir)                              // main eskiyi işlediyse
        {
            if(gelen == '\r' || i == sizeof(satir) - 1)
            {
                satir[i] = '\0';                     // mesaj bitti
                i = 0;
                mesajHazir = 1;
            }
            else
            {
                satir[i] = gelen;                    // harfi ekle
                i++;
            }
        }
        USART_ReceiveDataIT(pUSARTHandle, &gelen, 1);   // sıradaki harfi bekle
    }
}

void Yaz(char *metin)
{
    USART_SendData(&USART2Handle, (uint8_t*)metin, strlen(metin));
}

int main(void)
{
    GPIO_Inits();
    USART2_Inits();
    USART_IRQInterruptConfig(IRQ_NO_USART2, ENABLE);
    USART_PeripheralControl(USART2, ENABLE);

    Yaz("Bir sey yaz ve Enter'a bas\r\n");
    USART_ReceiveDataIT(&USART2Handle, &gelen, 1);      // ilk harf için kesmeyi kur

    while(1)
    {
        GPIO_ToggleOutputPin(GPIOA, GPIO_PIN_NO_5);     // main kendi işini yapıyor
        delay(200000);

        if(mesajHazir)
        {
            Yaz("Gelen: ");
            Yaz(satir);
            Yaz("\r\n");
            mesajHazir = 0;                             // yeni mesaja izin ver
        }
    }
}
