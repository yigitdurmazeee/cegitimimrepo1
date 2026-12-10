#include "stm32g431rbxx.h"
#include "stm32g431rbxx_spi_driver.h"
#include "stm32g431rbxx_gpio_driver.h"
#include <string.h>
#define ACK          0xA5
#define NACK         0x5A
#define MAX_DENEME   3

uint8_t SPI2_PaketGonder(uint8_t *data, uint8_t len)
{
    // 1. Checksum hesapla
    uint8_t checksum = len;
    for(uint8_t i = 0; i < len; i++)
        checksum += data[i];

    // 2. Transfer 1: paket
    SPI_PeripheralControl(SPI2, ENABLE);            // CS LOW
    SPI_SendData(SPI2, &len, 1);
    SPI_SendData(SPI2, data, len);
    SPI_SendData(SPI2, &checksum, 1);

    // 3. Gönderim sırasında RX'e dolan önemsiz baytları at
    while(SPI_GetFlagStatus(SPI2, SPI_BUSY_FLAG));
    while(SPI_GetFlagStatus(SPI2, SPI_RXNE_FLAG))
        (void)*((__vo uint8_t*)&SPI2->DR);
    (void)SPI2->SR;                                  // OVR bayrağını temizle (DR + SR okuma)

    SPI_PeripheralControl(SPI2, DISABLE);           // CS HIGH

    // 4. ESP'nin paketi kontrol edip cevabı hazırlaması için bekle
    delay(50000);

    // 5. Transfer 2: cevabı oku
    uint8_t dummy = 0xFF;
    uint8_t cevap = 0;

    SPI_PeripheralControl(SPI2, ENABLE);            // CS LOW
    SPI_SendData(SPI2, &dummy, 1);                  // saat üret
    SPI_ReceiveData(SPI2, &cevap, 1);               // MISO'dan gelen bayt
    SPI_PeripheralControl(SPI2, DISABLE);           // CS HIGH

    return cevap;
}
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
	SPIPins.GPIO_PinConfig.GPIO_PinNumber = GPIO_PIN_NO_14;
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

int main(void)
{
    char datatosend[] = "Hasan2SalakOsman4";

    GPIO_ButtonInit();
    SPI2_GPIO_Inits();
    SPI2_Inits();
    SPI_SSOEConfig(SPI2, ENABLE);

    for(;;)
    {
        if(GPIO_ReadFromInputPin(GPIOC, GPIO_PIN_NO_13) == 1)
        {
            delay(250000);                                   // bounce

            uint8_t sonuc = NACK;
            for(uint8_t deneme = 0; deneme < MAX_DENEME && sonuc != ACK; deneme++)
            {
                sonuc = SPI2_PaketGonder((uint8_t*)datatosend, strlen(datatosend));
            }

            (void)sonuc;   // istersen breakpoint koyup değerine bak

            while(GPIO_ReadFromInputPin(GPIOC, GPIO_PIN_NO_13));   // bırakılmasını bekle
            delay(250000);
        }
    }
}
