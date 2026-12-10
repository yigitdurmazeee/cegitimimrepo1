/*
 * stm32g431rbxx.h
 *
 *  Created on: 26 Kas 2026
 *      Author: Yiğit Durmaz
 */
#include <stdint.h>
#ifndef DRIVERS_INC_STM32G431RBXX_H_
#define DRIVERS_INC_STM32G431RBXX_H_

#define FLASH_BASEADDR							0x08000000U
#define SRAM1_BASEADDR							0x20000000U
#define SRAM									SRAM1_BASEADDR
#define SRAM2_BASEADDR							0x20004000U
#define ROM_BASEADDR							0x1FFF0000U
#define ROM 									ROM_BASEADDR

#define PERIPH_BASEADDR    						0x40000000U
#define APB1_BASEADDR      						PERIPH_BASEADDR
#define APB1									APB1_BASEADDR
#define APB2_BASEADDR							0x40010000U
#define APB2									APB2_BASEADDR
#define AHB1_BASEADDR							0x40020000U
#define AHB1									AHB1_BASEADDR
#define AHB2_BASEADDR							0x48000000U
#define AHB2									AHB2_BASEADDR

#define GPIOA_BASEADDR   						(AHB2_BASEADDR + 0x0000)
#define GPIOB_BASEADDR  						(AHB2_BASEADDR + 0x0400)
#define GPIOC_BASEADDR						    (AHB2_BASEADDR + 0x0800)
#define GPIOD_BASEADDR   						(AHB2_BASEADDR + 0x0C00)
#define GPIOE_BASEADDR   						(AHB2_BASEADDR + 0x1000)
#define GPIOF_BASEADDR   						(AHB2_BASEADDR + 0x1400)
#define GPIOG_BASEADDR   						(AHB2_BASEADDR + 0x1800)

/*
 * AHB1 peripherals
 */
#define DMA1_BASEADDR   					    (AHB1_BASEADDR + 0x0000)
#define DMA2_BASEADDR       					(AHB1_BASEADDR + 0x0400)
#define DMAMUX_BASEADDR   						(AHB1_BASEADDR + 0x0800)
#define CORDIC_BASEADDR    						(AHB1_BASEADDR + 0x0C00)
#define RCC_BASEADDR        					(AHB1_BASEADDR + 0x1000)
#define FMAC_BASEADDR       					(AHB1_BASEADDR + 0x1400)
#define FLASH_R_BASEADDR    					(AHB1_BASEADDR + 0x2000)   // Flash interface register'ları
#define CRC_BASEADDR        					(AHB1_BASEADDR + 0x3000)

/*
 * APB1 peripherals
 */
#define TIM2_BASEADDR       					(APB1_BASEADDR + 0x0000)
#define TIM3_BASEADDR       					(APB1_BASEADDR + 0x0400)
#define TIM4_BASEADDR       					(APB1_BASEADDR + 0x0800)
#define TIM6_BASEADDR       					(APB1_BASEADDR + 0x1000)
#define TIM7_BASEADDR       					(APB1_BASEADDR + 0x1400)
#define RTC_BASEADDR        					(APB1_BASEADDR + 0x2800)
#define WWDG_BASEADDR       					(APB1_BASEADDR + 0x2C00)
#define IWDG_BASEADDR       					(APB1_BASEADDR + 0x3000)
#define SPI2_BASEADDR       					(APB1_BASEADDR + 0x3800)
#define SPI3_BASEADDR       					(APB1_BASEADDR + 0x3C00)
#define USART2_BASEADDR     					(APB1_BASEADDR + 0x4400)
#define USART3_BASEADDR     					(APB1_BASEADDR + 0x4800)
#define UART4_BASEADDR      					(APB1_BASEADDR + 0x4C00)
#define I2C1_BASEADDR       					(APB1_BASEADDR + 0x5400)
#define I2C2_BASEADDR       					(APB1_BASEADDR + 0x5800)
#define FDCAN1_BASEADDR     					(APB1_BASEADDR + 0x6400)
#define PWR_BASEADDR        					(APB1_BASEADDR + 0x7000)
#define I2C3_BASEADDR       					(APB1_BASEADDR + 0x7800)
#define LPUART1_BASEADDR    					(APB1_BASEADDR + 0x8000)

/*
 * APB2 peripherals
 */
#define SYSCFG_BASEADDR     					(APB2_BASEADDR + 0x0000)
#define EXTI_BASEADDR       					(APB2_BASEADDR + 0x0400)
#define TIM1_BASEADDR       					(APB2_BASEADDR + 0x2C00)
#define SPI1_BASEADDR       					(APB2_BASEADDR + 0x3000)
#define TIM8_BASEADDR       					(APB2_BASEADDR + 0x3400)
#define USART1_BASEADDR     					(APB2_BASEADDR + 0x3800)
#define TIM15_BASEADDR      					(APB2_BASEADDR + 0x4000)
#define TIM16_BASEADDR      					(APB2_BASEADDR + 0x4400)
#define TIM17_BASEADDR      					(APB2_BASEADDR + 0x4800)

#define __vo volatile


typedef struct
{
    __vo uint32_t MODER;    // 0x00  Mode
    __vo uint32_t OTYPER;   // 0x04  Output type
    __vo uint32_t OSPEEDR;  // 0x08  Output speed
    __vo uint32_t PUPDR;    // 0x0C  Pull-up/pull-down
    __vo uint32_t IDR;      // 0x10  Input data
    __vo uint32_t ODR;      // 0x14  Output data
    __vo uint32_t BSRR;     // 0x18  Bit set/reset
    __vo uint32_t LCKR;     // 0x1C  Lock
    __vo uint32_t AFR[2];   // 0x20  AFR[0] = AFRL, 0x24 AFR[1] = AFRH
    __vo uint32_t BRR;      // 0x28  Bit reset
} GPIO_RegDef_t;

#define GPIOA   ((GPIO_RegDef_t*)GPIOA_BASEADDR)
#define GPIOB   ((GPIO_RegDef_t*)GPIOB_BASEADDR)
#define GPIOC   ((GPIO_RegDef_t*)GPIOC_BASEADDR)
#define GPIOD   ((GPIO_RegDef_t*)GPIOD_BASEADDR)
#define GPIOE   ((GPIO_RegDef_t*)GPIOE_BASEADDR)
#define GPIOF   ((GPIO_RegDef_t*)GPIOF_BASEADDR)
#define GPIOG   ((GPIO_RegDef_t*)GPIOG_BASEADDR)
#define RCC 	((RCC_RegDef_t*)RCC_BASEADDR)
#define EXTI	((EXTI_RegDef_t*)EXTI_BASEADDR)
#define SYSCFG	((SYSCFG_RegDef_t*)SYSCFG_BASEADDR)
typedef struct
{
    __vo uint32_t CR;           // 0x00  Clock control
    __vo uint32_t ICSCR;        // 0x04  Internal clock sources calibration
    __vo uint32_t CFGR;         // 0x08  Clock configuration
    __vo uint32_t PLLCFGR;      // 0x0C  PLL configuration
         uint32_t RESERVED0;    // 0x10
         uint32_t RESERVED1;    // 0x14
    __vo uint32_t CIER;         // 0x18  Clock interrupt enable
    __vo uint32_t CIFR;         // 0x1C  Clock interrupt flag
    __vo uint32_t CICR;         // 0x20  Clock interrupt clear
         uint32_t RESERVED2;    // 0x24
    __vo uint32_t AHB1RSTR;     // 0x28  AHB1 reset
    __vo uint32_t AHB2RSTR;     // 0x2C  AHB2 reset
    __vo uint32_t AHB3RSTR;     // 0x30  AHB3 reset
         uint32_t RESERVED3;    // 0x34
    __vo uint32_t APB1RSTR1;    // 0x38  APB1 reset 1
    __vo uint32_t APB1RSTR2;    // 0x3C  APB1 reset 2
    __vo uint32_t APB2RSTR;     // 0x40  APB2 reset
         uint32_t RESERVED4;    // 0x44
    __vo uint32_t AHB1ENR;      // 0x48  AHB1 clock enable
    __vo uint32_t AHB2ENR;      // 0x4C  AHB2 clock enable (GPIO)
    __vo uint32_t AHB3ENR;      // 0x50  AHB3 clock enable
         uint32_t RESERVED5;    // 0x54
    __vo uint32_t APB1ENR1;     // 0x58  APB1 clock enable 1
    __vo uint32_t APB1ENR2;     // 0x5C  APB1 clock enable 2
    __vo uint32_t APB2ENR;      // 0x60  APB2 clock enable
         uint32_t RESERVED6;    // 0x64
    __vo uint32_t AHB1SMENR;    // 0x68  AHB1 sleep mode clock enable
    __vo uint32_t AHB2SMENR;    // 0x6C  AHB2 sleep mode clock enable
    __vo uint32_t AHB3SMENR;    // 0x70  AHB3 sleep mode clock enable
         uint32_t RESERVED7;    // 0x74
    __vo uint32_t APB1SMENR1;   // 0x78  APB1 sleep mode clock enable 1
    __vo uint32_t APB1SMENR2;   // 0x7C  APB1 sleep mode clock enable 2
    __vo uint32_t APB2SMENR;    // 0x80  APB2 sleep mode clock enable
         uint32_t RESERVED8;    // 0x84
    __vo uint32_t CCIPR;        // 0x88  Peripherals independent clock config
         uint32_t RESERVED9;    // 0x8C
    __vo uint32_t BDCR;         // 0x90  Backup domain control (LSE, RTC)
    __vo uint32_t CSR;          // 0x94  Control/status (LSI, reset flags)
    __vo uint32_t CRRCR;        // 0x98  Clock recovery RC (HSI48)
    __vo uint32_t CCIPR2;       // 0x9C  Peripherals independent clock config 2
} RCC_RegDef_t;


/*
 * EXTI (G4'te iki grup: 1 = hat 0-31, 2 = hat 32-43)
 * GPIO kesmeleri (EXTI0-15) hep 1. grupta
 */
typedef struct
{
    __vo uint32_t IMR1;         // 0x00  Interrupt mask
    __vo uint32_t EMR1;         // 0x04  Event mask
    __vo uint32_t RTSR1;        // 0x08  Rising trigger
    __vo uint32_t FTSR1;        // 0x0C  Falling trigger
    __vo uint32_t SWIER1;       // 0x10  Software interrupt
    __vo uint32_t PR1;          // 0x14  Pending (1 yazarak temizlenir)
         uint32_t RESERVED[2];  // 0x18, 0x1C
    __vo uint32_t IMR2;         // 0x20
    __vo uint32_t EMR2;         // 0x24
    __vo uint32_t RTSR2;        // 0x28
    __vo uint32_t FTSR2;        // 0x2C
    __vo uint32_t SWIER2;       // 0x30
    __vo uint32_t PR2;          // 0x34
} EXTI_RegDef_t;

/*
 * SYSCFG
 */
typedef struct
{
    __vo uint32_t MEMRMP;       // 0x00
    __vo uint32_t CFGR1;        // 0x04
    __vo uint32_t EXTICR[4];    // 0x08-0x14  EXTI hattını porta bağlar
    __vo uint32_t SCSR;         // 0x18
    __vo uint32_t CFGR2;        // 0x1C
    __vo uint32_t SWPR;         // 0x20
    __vo uint32_t SKR;          // 0x24
} SYSCFG_RegDef_t;

/*
 * GPIO adresi -> port kodu (SYSCFG_EXTICR için)
 */
#define GPIO_BASEADDR_TO_CODE(x)   ( ((x) == GPIOA) ? 0 : \
                                     ((x) == GPIOB) ? 1 : \
                                     ((x) == GPIOC) ? 2 : \
                                     ((x) == GPIOD) ? 3 : \
                                     ((x) == GPIOE) ? 4 : \
                                     ((x) == GPIOF) ? 5 : \
                                     ((x) == GPIOG) ? 6 : 0 )

/*
 * NVIC (Cortex-M4, adresler F4 ile aynı)
 */
#define NVIC_ISER_BASEADDR     ((__vo uint32_t*)0xE000E100)   // ISER0..ISER7
#define NVIC_ICER_BASEADDR     ((__vo uint32_t*)0xE000E180)   // ICER0..ICER7
#define NVIC_IPR_BASEADDR      ((__vo uint8_t*) 0xE000E400)   // her IRQ 1 bayt
#define NO_PR_BITS_IMPLEMENTED 4                              // STM32'de üst 4 bit kullanılır

/*
 * NVIC ISERx (Interrupt Set-Enable) → kesmeyi aç
 */
#define NVIC_ISER0          ((__vo uint32_t*)0xE000E100)   // IRQ 0–31
#define NVIC_ISER1          ((__vo uint32_t*)0xE000E104)   // IRQ 32–63
#define NVIC_ISER2          ((__vo uint32_t*)0xE000E108)   // IRQ 64–95
#define NVIC_ISER3          ((__vo uint32_t*)0xE000E10C)   // IRQ 96–127

/*
 * NVIC ICERx (Interrupt Clear-Enable) → kesmeyi kapat
 */
#define NVIC_ICER0          ((__vo uint32_t*)0xE000E180)
#define NVIC_ICER1          ((__vo uint32_t*)0xE000E184)
#define NVIC_ICER2          ((__vo uint32_t*)0xE000E188)
#define NVIC_ICER3          ((__vo uint32_t*)0xE000E18C)

/*
 * NVIC öncelik register'ı başlangıcı
 */
#define NVIC_PR_BASE_ADDR   ((__vo uint32_t*)0xE000E400)


/*
 * IRQ numaraları (RM0440 vector table)
 */
#define IRQ_NO_EXTI0        6
#define IRQ_NO_EXTI1        7
#define IRQ_NO_EXTI2        8
#define IRQ_NO_EXTI3        9
#define IRQ_NO_EXTI4        10
#define IRQ_NO_EXTI9_5      23
#define IRQ_NO_EXTI15_10    40

#define NVIC_IRQ_PRI0       0
#define NVIC_IRQ_PRI15      15

/* GPIO clock enable (AHB2ENR) */
#define GPIOA_PCLK_EN()   (RCC->AHB2ENR |= (1 << 0))
#define GPIOB_PCLK_EN()   (RCC->AHB2ENR |= (1 << 1))
#define GPIOC_PCLK_EN()   (RCC->AHB2ENR |= (1 << 2))
#define GPIOD_PCLK_EN()   (RCC->AHB2ENR |= (1 << 3))
#define GPIOE_PCLK_EN()   (RCC->AHB2ENR |= (1 << 4))
#define GPIOF_PCLK_EN()   (RCC->AHB2ENR |= (1 << 5))
#define GPIOG_PCLK_EN()   (RCC->AHB2ENR |= (1 << 6))

/* I2C (APB1ENR1) */
#define I2C1_PCLK_EN()      (RCC->APB1ENR1 |= (1 << 21))
#define I2C2_PCLK_EN()      (RCC->APB1ENR1 |= (1 << 22))
#define I2C3_PCLK_EN()      (RCC->APB1ENR1 |= (1 << 30))

/* SPI */
#define SPI1_PCLK_EN()      (RCC->APB2ENR  |= (1 << 12))
#define SPI2_PCLK_EN()      (RCC->APB1ENR1 |= (1 << 14))
#define SPI3_PCLK_EN()      (RCC->APB1ENR1 |= (1 << 15))

/* USART / UART */
#define USART1_PCLK_EN()    (RCC->APB2ENR  |= (1 << 14))
#define USART2_PCLK_EN()    (RCC->APB1ENR1 |= (1 << 17))
#define USART3_PCLK_EN()    (RCC->APB1ENR1 |= (1 << 18))
#define UART4_PCLK_EN()     (RCC->APB1ENR1 |= (1 << 19))
#define LPUART1_PCLK_EN()   (RCC->APB1ENR2 |= (1 << 0))

/* SYSCFG (EXTI için gerekli) */
/* GPIO */
#define GPIOA_PCLK_DI()     (RCC->AHB2ENR  &= ~(1 << 0))
#define GPIOB_PCLK_DI()     (RCC->AHB2ENR  &= ~(1 << 1))
#define GPIOC_PCLK_DI()     (RCC->AHB2ENR  &= ~(1 << 2))
#define GPIOD_PCLK_DI()     (RCC->AHB2ENR  &= ~(1 << 3))
#define GPIOE_PCLK_DI()     (RCC->AHB2ENR  &= ~(1 << 4))
#define GPIOF_PCLK_DI()     (RCC->AHB2ENR  &= ~(1 << 5))
#define GPIOG_PCLK_DI()     (RCC->AHB2ENR  &= ~(1 << 6))

/* I2C */
#define I2C1_PCLK_DI()      (RCC->APB1ENR1 &= ~(1 << 21))
#define I2C2_PCLK_DI()      (RCC->APB1ENR1 &= ~(1 << 22))
#define I2C3_PCLK_DI()      (RCC->APB1ENR1 &= ~(1 << 30))

/* SPI */
#define SPI1_PCLK_DI()      (RCC->APB2ENR  &= ~(1 << 12))
#define SPI2_PCLK_DI()      (RCC->APB1ENR1 &= ~(1 << 14))
#define SPI3_PCLK_DI()      (RCC->APB1ENR1 &= ~(1 << 15))

/* USART / UART */
#define USART1_PCLK_DI()    (RCC->APB2ENR  &= ~(1 << 14))
#define USART2_PCLK_DI()    (RCC->APB1ENR1 &= ~(1 << 17))
#define USART3_PCLK_DI()    (RCC->APB1ENR1 &= ~(1 << 18))
#define UART4_PCLK_DI()     (RCC->APB1ENR1 &= ~(1 << 19))
#define LPUART1_PCLK_DI()   (RCC->APB1ENR2 &= ~(1 << 0))

/* SYSCFG */
#define SYSCFG_PCLK_DI()    (RCC->APB2ENR  &= ~(1 << 0))
#define SYSCFG_PCLK_EN()    (RCC->APB2ENR  |= (1 << 0))

/*
 * GPIO reset makroları (AHB2RSTR)
 */
#define GPIOA_REG_RESET()   do{ (RCC->AHB2RSTR |= (1 << 0)); (RCC->AHB2RSTR &= ~(1 << 0)); }while(0)
#define GPIOB_REG_RESET()   do{ (RCC->AHB2RSTR |= (1 << 1)); (RCC->AHB2RSTR &= ~(1 << 1)); }while(0)
#define GPIOC_REG_RESET()   do{ (RCC->AHB2RSTR |= (1 << 2)); (RCC->AHB2RSTR &= ~(1 << 2)); }while(0)
#define GPIOD_REG_RESET()   do{ (RCC->AHB2RSTR |= (1 << 3)); (RCC->AHB2RSTR &= ~(1 << 3)); }while(0)
#define GPIOE_REG_RESET()   do{ (RCC->AHB2RSTR |= (1 << 4)); (RCC->AHB2RSTR &= ~(1 << 4)); }while(0)
#define GPIOF_REG_RESET()   do{ (RCC->AHB2RSTR |= (1 << 5)); (RCC->AHB2RSTR &= ~(1 << 5)); }while(0)
#define GPIOG_REG_RESET()   do{ (RCC->AHB2RSTR |= (1 << 6)); (RCC->AHB2RSTR &= ~(1 << 6)); }while(0)

#define ENABLE 1
#define DISABLE 0
#define SET ENABLE
#define RESET DISABLE
#define GPIO_PIN_SET    SET
#define GPIO_PIN_RESET  RESET


#endif /* DRIVERS_INC_STM32G431RBXX_H_ */
