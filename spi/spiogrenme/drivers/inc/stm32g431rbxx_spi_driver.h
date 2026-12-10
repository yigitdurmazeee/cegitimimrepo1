/*
 * stm32g431rbxx_spi_driver.h
 *
 *  Author: Yigit Durmaz
 */

#ifndef DRIVERS_INC_STM32G431RBXX_SPI_DRIVER_H_
#define DRIVERS_INC_STM32G431RBXX_SPI_DRIVER_H_

#include "stm32g431rbxx.h"
#include <stdint.h>

/*
 * SPI ayar yapisi (kullanicinin istedikleri)
 */
typedef struct
{
    uint8_t SPI_DeviceMode;   // @SPI_DeviceMode
    uint8_t SPI_BusConfig;    // @SPI_BusConfig
    uint8_t SPI_SclkSpeed;    // @SPI_SclkSpeed
    uint8_t SPI_DS;           // @SPI_DS  (G4: veri boyutu 4-16 bit)
    uint8_t SPI_CPOL;         // @SPI_CPOL
    uint8_t SPI_CPHA;         // @SPI_CPHA
    uint8_t SPI_SSM;          // @SPI_SSM
} SPI_Config_t;

/*
 * Handle: hangi SPI + ayarlari
 */
typedef struct
{
    SPI_RegDef_t *pSPIx;
    SPI_Config_t  SPIConfig;
} SPI_Handle_t;

/*
 * @SPI_DeviceMode
 */
#define SPI_DEVICE_MODE_SLAVE       0
#define SPI_DEVICE_MODE_MASTER      1

/*
 * @SPI_BusConfig
 */
#define SPI_BUS_CONFIG_FD               1   // full duplex
#define SPI_BUS_CONFIG_HD               2   // half duplex
#define SPI_BUS_CONFIG_SIMPLEX_RXONLY   3

/*
 * @SPI_SclkSpeed  (fPCLK / x)
 */
#define SPI_SCLK_SPEED_DIV2     0
#define SPI_SCLK_SPEED_DIV4     1
#define SPI_SCLK_SPEED_DIV8     2
#define SPI_SCLK_SPEED_DIV16    3
#define SPI_SCLK_SPEED_DIV32    4
#define SPI_SCLK_SPEED_DIV64    5
#define SPI_SCLK_SPEED_DIV128   6
#define SPI_SCLK_SPEED_DIV256   7

/*
 * @SPI_DS  (DS degeri = bit sayisi - 1)
 * F4'teki DFF (8/16) yerine G4'te 4..16 bit secilebilir
 */
#define SPI_DS_8BITS    7
#define SPI_DS_16BITS   15

/*
 * @SPI_CPOL
 */
#define SPI_CPOL_LOW    0
#define SPI_CPOL_HIGH   1

/*
 * @SPI_CPHA
 */
#define SPI_CPHA_LOW    0
#define SPI_CPHA_HIGH   1

/*
 * @SPI_SSM
 */
#define SPI_SSM_DI      0   // donanim NSS
#define SPI_SSM_EN      1   // yazilim NSS

/*
 * Bayrak maskeleri (SR)
 */
#define SPI_RXNE_FLAG   (1 << SPI_SR_RXNE)
#define SPI_TXE_FLAG    (1 << SPI_SR_TXE)
#define SPI_BUSY_FLAG   (1 << SPI_SR_BSY)

/*
 * Clock kontrolu
 */
void SPI_PeriClockControl(SPI_RegDef_t *pSPIx, uint8_t EnorDi);

/*
 * Init / DeInit
 */
void SPI_Init(SPI_Handle_t *pSPIHandle);
void SPI_DeInit(SPI_RegDef_t *pSPIx);

/*
 * Veri gonderme / alma (blocking)
 */
void SPI_SendData(SPI_RegDef_t *pSPIx, uint8_t *pTxBuffer, uint32_t Len);
void SPI_ReceiveData(SPI_RegDef_t *pSPIx, uint8_t *pRxBuffer, uint32_t Len);

/*
 * Kesme
 */
void SPI_IRQInterruptConfig(uint8_t IRQNumber, uint8_t EnorDi);
void SPI_IRQPriorityConfig(uint8_t IRQNumber, uint32_t IRQPriority);
void SPI_IRQHandling(SPI_Handle_t *pHandle);

/*
 * Diger
 */
uint8_t SPI_GetFlagStatus(SPI_RegDef_t *pSPIx, uint32_t FlagName);
void    SPI_PeripheralControl(SPI_RegDef_t *pSPIx, uint8_t EnorDi);   // SPE
void    SPI_SSIConfig(SPI_RegDef_t *pSPIx, uint8_t EnorDi);           // SSI
void    SPI_SSOEConfig(SPI_RegDef_t *pSPIx, uint8_t EnorDi);          // SSOE

#endif /* DRIVERS_INC_STM32G431RBXX_SPI_DRIVER_H_ */
