#include "stm32g431rbxx.h"
#include "stm32g431rbxx_gpio_driver.h"
#include "stm32g431rbxx_usart_driver.h"
#include <string.h>

USART_Handle_t USART2Handle = {0};

void USART2_GPIOInits(void)
{
    GPIO_Handle_t pins = {0};
    pins.pGPIOx = GPIOA;
    pins.GPIO_PinConfig.GPIO_PinMode        = GPIO_MODE_ALTFN;
    pins.GPIO_PinConfig.GPIO_PinAltFunMode  = 7;
    pins.GPIO_PinConfig.GPIO_PinOPType      = GPIO_OP_TYPE_PP;
    pins.GPIO_PinConfig.GPIO_PinPuPdControl = GPIO_PIN_PU;

    pins.GPIO_PinConfig.GPIO_PinNumber = GPIO_PIN_NO_2;
    GPIO_Init(&pins);
    pins.GPIO_PinConfig.GPIO_PinNumber = GPIO_PIN_NO_3;
    GPIO_Init(&pins);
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

int main(void)
{
    char mesaj[] = "Merhaba, bir harf yaz:\r\n";
    uint8_t gelen;

    USART2_GPIOInits();
    USART2_Inits();
    USART_PeripheralControl(USART2, ENABLE);

    USART_SendData(&USART2Handle, (uint8_t*)mesaj, strlen(mesaj));

    while(1)
    {
        USART_ReceiveData(&USART2Handle, &gelen, 1);   // bir harf bekle
        USART_SendData(&USART2Handle, &gelen, 1);      // aynısını geri gönder
    }
}
