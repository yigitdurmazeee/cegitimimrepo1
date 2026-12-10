#include <string.h>
#include "stm32g431rbxx.h"
#include "stm32g431rbxx_gpio_driver.h"
#include "stm32g431rbxx_spi_driver.h"

/*
 * PB13 → SPI2_SCK
 * PB14 → SPI2_MISO
 * PB15 → SPI2_MOSI
 * AF5
 */
void SPI2_GPIO_Inits(void)
{
    GPIO_Handle_t SPIPins = {0};

    SPIPins.pGPIOx = GPIOB;
    SPIPins.GPIO_PinConfig.GPIO_PinMode        = GPIO_MODE_ALTFN;
    SPIPins.GPIO_PinConfig.GPIO_PinAltFunMode  = 5;
    SPIPins.GPIO_PinConfig.GPIO_PinOPType      = GPIO_OP_TYPE_PP;
    SPIPins.GPIO_PinConfig.GPIO_PinPuPdControl = GPIO_NO_PUPD;
    SPIPins.GPIO_PinConfig.GPIO_PinSpeed       = GPIO_SPEED_FAST;

    GPIO_PeriClockControl(GPIOB, ENABLE);

    // SCK
    SPIPins.GPIO_PinConfig.GPIO_PinNumber = GPIO_PIN_NO_13;
    GPIO_Init(&SPIPins);

    // MOSI
    SPIPins.GPIO_PinConfig.GPIO_PinNumber = GPIO_PIN_NO_15;
    GPIO_Init(&SPIPins);

    // MISO (sadece gönderiyorsan gerekmez)
    SPIPins.GPIO_PinConfig.GPIO_PinNumber = GPIO_PIN_NO_14;
    GPIO_Init(&SPIPins);
}

void SPI2_Inits(void)
{
    SPI_Handle_t SPI2handle = {0};

    SPI2handle.pSPIx = SPI2;
    SPI2handle.SPIConfig.SPI_BusConfig  = SPI_BUS_CONFIG_FD;
    SPI2handle.SPIConfig.SPI_DeviceMode = SPI_DEVICE_MODE_MASTER;
    SPI2handle.SPIConfig.SPI_SclkSpeed  = SPI_SCLK_SPEED_DIV8;    // 2 MHz → analyzer rahat okur
    SPI2handle.SPIConfig.SPI_DS         = SPI_DS_8BITS;
    SPI2handle.SPIConfig.SPI_CPOL       = SPI_CPOL_LOW;
    SPI2handle.SPIConfig.SPI_CPHA       = SPI_CPHA_LOW;
    SPI2handle.SPIConfig.SPI_SSM        = SPI_SSM_EN;

    SPI_Init(&SPI2handle);
}

int main(void)
{
    char user_data[] = "merhabagalar";

    SPI2_GPIO_Inits();
    SPI2_Inits();

    SPI_SSIConfig(SPI2, ENABLE);            // SSM=1 + master → MODF olmasın

    SPI_PeripheralControl(SPI2, ENABLE);    // SPE = 1

    SPI_SendData(SPI2, (uint8_t*)user_data, strlen(user_data));

    SPI_PeripheralControl(SPI2, DISABLE);   // BSY bekle, SPE = 0

    for(;;);
}
