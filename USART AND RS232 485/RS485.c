/*
 * RS485.c
 *
 *  Created on: 23 Ara 2026
 *      Author: Yiğit Durmaz
 */


#include "stm32g431rbxx.h"
#include "stm32g431rbxx_gpio_driver.h"
#include "stm32g431rbxx_usart_driver.h"

USART_Handle_t Terminal = {0};      // USART2: bilgisayar
USART_Handle_t Hat      = {0};      // USART1: dış hat

void UART_PinAyarla(GPIO_RegDef_t *port, uint8_t pin)
{
    GPIO_Handle_t p = {0};
    p.pGPIOx = port;
    p.GPIO_PinConfig.GPIO_PinNumber      = pin;
    p.GPIO_PinConfig.GPIO_PinMode        = GPIO_MODE_ALTFN;
    p.GPIO_PinConfig.GPIO_PinAltFunMode  = 7;
    p.GPIO_PinConfig.GPIO_PinOPType      = GPIO_OP_TYPE_PP;
    p.GPIO_PinConfig.GPIO_PinPuPdControl = GPIO_PIN_PU;
    GPIO_Init(&p);
}

void UART_Ayarla(USART_Handle_t *h, USART_RegDef_t *birim, uint32_t baud)
{
    h->pUSARTx = birim;
    h->USART_Config.USART_Mode          = USART_MODE_TXRX;
    h->USART_Config.USART_Baud          = baud;
    h->USART_Config.USART_NoOfStopBits  = USART_STOPBITS_1;
    h->USART_Config.USART_WordLength    = USART_WORDLEN_8BITS;
    h->USART_Config.USART_ParityControl = USART_PARITY_DISABLE;
    h->USART_Config.USART_HWFlowControl = USART_HW_FLOW_CTRL_NONE;
    USART_Init(h);
}

void RS485_YonAyarla(USART_RegDef_t *birim)   // UE = 0 iken çağrılmalı
{
    birim->CR1 &= ~((0x1FU << USART_CR1_DEAT) | (0x1FU << USART_CR1_DEDT));
    birim->CR1 |=  ((16U << USART_CR1_DEAT) | (16U << USART_CR1_DEDT));  // 1'er bit pay
    birim->CR3 &= ~(1U << USART_CR3_DEP);     // gönderirken DE = HIGH
    birim->CR3 |=  (1U << USART_CR3_DEM);     // DE pinini donanım yönetsin
}

int main(void)
{
    uint8_t satir[64];
    uint8_t uzunluk = 0;
    uint8_t bayt;

    UART_PinAyarla(GPIOA, GPIO_PIN_NO_2);     // terminal TX
    UART_PinAyarla(GPIOA, GPIO_PIN_NO_3);     // terminal RX
    UART_PinAyarla(GPIOA, GPIO_PIN_NO_9);     // hat TX → DI
    UART_PinAyarla(GPIOA, GPIO_PIN_NO_10);    // hat RX ← RO
    UART_PinAyarla(GPIOA, GPIO_PIN_NO_12);    // yön    → DE ve /RE

    UART_Ayarla(&Terminal, USART2, 115200);
    UART_Ayarla(&Hat,      USART1, 9600);
    RS485_YonAyarla(USART1);                  // Init'ten sonra, ENABLE'dan önce
    USART_PeripheralControl(USART2, ENABLE);
    USART_PeripheralControl(USART1, ENABLE);

    while(1)
    {
        if(USART_GetFlagStatus(USART2, USART_FLAG_RXNE))    // satırı topla
        {
            USART_ReceiveData(&Terminal, &bayt, 1);
            satir[uzunluk] = bayt;
            uzunluk++;

            if(bayt == '\r' || uzunluk == sizeof(satir))    // Enter: hepsini gönder
            {
                USART_SendData(&Hat, satir, uzunluk);
                uzunluk = 0;
            }
        }
        if(USART_GetFlagStatus(USART1, USART_FLAG_RXNE))    // hat → terminal
        {
            USART_ReceiveData(&Hat, &bayt, 1);
            USART_SendData(&Terminal, &bayt, 1);
        }
    }
}
