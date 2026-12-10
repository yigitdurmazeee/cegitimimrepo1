/*
 * stm32g431rbxx_spi_driver.c
 *
 *  Author: Yigit Durmaz
 */

#include "stm32g431rbxx_spi_driver.h"

/*
 * Clock kontrolu
 */
void SPI_PeriClockControl(SPI_RegDef_t *pSPIx, uint8_t EnorDi)
{
    if(EnorDi == ENABLE)
    {
        if(pSPIx == SPI1)      SPI1_PCLK_EN();
        else if(pSPIx == SPI2) SPI2_PCLK_EN();
        else if(pSPIx == SPI3) SPI3_PCLK_EN();
    }
    else
    {
        if(pSPIx == SPI1)      SPI1_PCLK_DI();
        else if(pSPIx == SPI2) SPI2_PCLK_DI();
        else if(pSPIx == SPI3) SPI3_PCLK_DI();
    }
}

/*
 * Init
 */
void SPI_Init(SPI_Handle_t *pSPIHandle)
{
    uint32_t tempreg = 0;

    // Clock'u burada acmak kullanicinin unutmasini engeller
    SPI_PeriClockControl(pSPIHandle->pSPIx, ENABLE);

    /* ----- CR1 ----- */

    // 1. Master / slave
    tempreg |= (pSPIHandle->SPIConfig.SPI_DeviceMode << SPI_CR1_MSTR);

    // 2. Bus ayari
    if(pSPIHandle->SPIConfig.SPI_BusConfig == SPI_BUS_CONFIG_FD)
    {
        tempreg &= ~(1 << SPI_CR1_BIDIMODE);        // 2 hat
    }
    else if(pSPIHandle->SPIConfig.SPI_BusConfig == SPI_BUS_CONFIG_HD)
    {
        tempreg |= (1 << SPI_CR1_BIDIMODE);         // tek hat
    }
    else if(pSPIHandle->SPIConfig.SPI_BusConfig == SPI_BUS_CONFIG_SIMPLEX_RXONLY)
    {
        tempreg &= ~(1 << SPI_CR1_BIDIMODE);
        tempreg |=  (1 << SPI_CR1_RXONLY);
    }

    // 3. Saat hizi (BR, 3 bit)
    tempreg |= (pSPIHandle->SPIConfig.SPI_SclkSpeed << SPI_CR1_BR);

    // 4. CPOL / CPHA
    tempreg |= (pSPIHandle->SPIConfig.SPI_CPOL << SPI_CR1_CPOL);
    tempreg |= (pSPIHandle->SPIConfig.SPI_CPHA << SPI_CR1_CPHA);

    // 5. Yazilim NSS
    tempreg |= (pSPIHandle->SPIConfig.SPI_SSM << SPI_CR1_SSM);

    // SPE kapali yazilir. Acmak icin SPI_PeripheralControl kullanilir.
    pSPIHandle->pSPIx->CR1 = tempreg;

    /* ----- CR2 (G4'e ozel: veri boyutu burada) ----- */

    // 6. Veri boyutu (DS, 4 bit)
    pSPIHandle->pSPIx->CR2 &= ~(0xF << SPI_CR2_DS);
    pSPIHandle->pSPIx->CR2 |=  (pSPIHandle->SPIConfig.SPI_DS << SPI_CR2_DS);

    // 7. FRXTH: 8 bit (ve alti) aliminda 1, 16 bitte 0 olmali
    if(pSPIHandle->SPIConfig.SPI_DS <= SPI_DS_8BITS)
        pSPIHandle->pSPIx->CR2 |=  (1 << SPI_CR2_FRXTH);
    else
        pSPIHandle->pSPIx->CR2 &= ~(1 << SPI_CR2_FRXTH);
}

/*
 * DeInit
 */
void SPI_DeInit(SPI_RegDef_t *pSPIx)
{
    if(pSPIx == SPI1)      SPI1_REG_RESET();
    else if(pSPIx == SPI2) SPI2_REG_RESET();
    else if(pSPIx == SPI3) SPI3_REG_RESET();
}

/*
 * Bayrak okuma
 */
uint8_t SPI_GetFlagStatus(SPI_RegDef_t *pSPIx, uint32_t FlagName)
{
    if(pSPIx->SR & FlagName)
        return FLAG_SET;
    return FLAG_RESET;
}

/*
 * Veri gonderme (blocking / polling)
 */
void SPI_SendData(SPI_RegDef_t *pSPIx, uint8_t *pTxBuffer, uint32_t Len)
{
    uint8_t is16bit = (((pSPIx->CR2 >> SPI_CR2_DS) & 0xF) > SPI_DS_8BITS);

    while(Len > 0)
    {
        // 1. TX tamponu bos olana kadar bekle
        while(SPI_GetFlagStatus(pSPIx, SPI_TXE_FLAG) == FLAG_RESET);

        if(is16bit)
        {
            // 2a. 16 bit yaz
            pSPIx->DR = *((uint16_t*)pTxBuffer);
            Len -= 2;
            pTxBuffer += 2;
        }
        else
        {
            // 2b. 8 bit yaz
            // G4'te DR'a 32 bit yazarsan 2 bayt birden gonderilir (data packing).
            // Bu yuzden 8 bit erisim sart.
            *((__vo uint8_t*)&pSPIx->DR) = *pTxBuffer;
            Len--;
            pTxBuffer++;
        }
    }
}

/*
 * Veri alma (blocking / polling)
 */
void SPI_ReceiveData(SPI_RegDef_t *pSPIx, uint8_t *pRxBuffer, uint32_t Len)
{
    uint8_t is16bit = (((pSPIx->CR2 >> SPI_CR2_DS) & 0xF) > SPI_DS_8BITS);

    while(Len > 0)
    {
        // 1. RX tamponunda veri olana kadar bekle
        while(SPI_GetFlagStatus(pSPIx, SPI_RXNE_FLAG) == FLAG_RESET);

        if(is16bit)
        {
            *((uint16_t*)pRxBuffer) = (uint16_t)pSPIx->DR;
            Len -= 2;
            pRxBuffer += 2;
        }
        else
        {
            *pRxBuffer = *((__vo uint8_t*)&pSPIx->DR);   // 8 bit okuma
            Len--;
            pRxBuffer++;
        }
    }
}

/*
 * SPE: SPI'yi ac / kapat
 */
void SPI_PeripheralControl(SPI_RegDef_t *pSPIx, uint8_t EnorDi)
{
    if(EnorDi == ENABLE)
    {
        pSPIx->CR1 |= (1 << SPI_CR1_SPE);
    }
    else
    {
        // Kapatmadan once son verinin gitmesini bekle
        while(SPI_GetFlagStatus(pSPIx, SPI_BUSY_FLAG));
        pSPIx->CR1 &= ~(1 << SPI_CR1_SPE);
    }
}

/*
 * SSI: SSM=1 iken master modda 1 olmali (yoksa MODF hatasi)
 */
void SPI_SSIConfig(SPI_RegDef_t *pSPIx, uint8_t EnorDi)
{
    if(EnorDi == ENABLE)
        pSPIx->CR1 |=  (1 << SPI_CR1_SSI);
    else
        pSPIx->CR1 &= ~(1 << SPI_CR1_SSI);
}

/*
 * SSOE: SSM=0 iken NSS pinini master'in surmesi icin
 */
void SPI_SSOEConfig(SPI_RegDef_t *pSPIx, uint8_t EnorDi)
{
    if(EnorDi == ENABLE)
        pSPIx->CR2 |=  (1 << SPI_CR2_SSOE);
    else
        pSPIx->CR2 &= ~(1 << SPI_CR2_SSOE);
}

/*
 * Kesme (NVIC kismi GPIO ile ayni)
 */
void SPI_IRQInterruptConfig(uint8_t IRQNumber, uint8_t EnorDi)
{
    if(EnorDi == ENABLE)
    {
        if(IRQNumber <= 31)                         *NVIC_ISER0 |= (1 << IRQNumber);
        else if(IRQNumber > 31 && IRQNumber < 64)   *NVIC_ISER1 |= (1 << (IRQNumber % 32));
        else if(IRQNumber >= 64 && IRQNumber < 96)  *NVIC_ISER2 |= (1 << (IRQNumber % 64));
        else if(IRQNumber >= 96 && IRQNumber < 128) *NVIC_ISER3 |= (1 << (IRQNumber % 96));
    }
    else
    {
        if(IRQNumber <= 31)                         *NVIC_ICER0 |= (1 << IRQNumber);
        else if(IRQNumber > 31 && IRQNumber < 64)   *NVIC_ICER1 |= (1 << (IRQNumber % 32));
        else if(IRQNumber >= 64 && IRQNumber < 96)  *NVIC_ICER2 |= (1 << (IRQNumber % 64));
        else if(IRQNumber >= 96 && IRQNumber < 128) *NVIC_ICER3 |= (1 << (IRQNumber % 96));
    }
}

void SPI_IRQPriorityConfig(uint8_t IRQNumber, uint32_t IRQPriority)
{
    uint8_t iprx         = IRQNumber / 4;
    uint8_t iprx_section = IRQNumber % 4;
    uint8_t shift_amount = (8 * iprx_section) + (8 - NO_PR_BITS_IMPLEMENTED);

    *(NVIC_PR_BASE_ADDR + iprx) &= ~(0xFF << (8 * iprx_section));
    *(NVIC_PR_BASE_ADDR + iprx) |=  (IRQPriority << shift_amount);
}

void SPI_IRQHandling(SPI_Handle_t *pHandle)
{
    // Kurs ilerleyince doldurulacak (TXE / RXNE / OVR kesmeleri)
    (void)pHandle;
}
