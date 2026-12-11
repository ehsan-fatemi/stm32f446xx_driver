/*
 * stm32f446xx_spi_driver.h
 *
 *  Created on: Dec 11, 2026
 *      Author: efatemi
 */

#ifndef INC_STM32F446XX_SPI_DRIVER_H_
#define INC_STM32F446XX_SPI_DRIVER_H_

#include "stm32f446xx_gpio_driver.h"

typedef struct
{
	uint32_t SPI_CR1;
	uint32_t SPI_CR2;
	uint32_t SPI_SR;
	uint32_t SPI_DR;
	uint32_t SPI_CRCPR;
	uint32_t SPI_RXCRCR;
	uint32_t SPI_TXCRCR;
	uint32_t SPI_I2SCFGR;
	uint32_t SPI_I2SPR;

}SPI_DefReg_t;

#define SPI1_BASE_REG		040013000			// APB2
#define SPI2_BASE_REG		040003800			// APB1
#define SPI3_BASE_REG		040003C00			// APB1
#define SPI4_BASE_REG		040013400			// APB2

#define SPI1_REG		((SPI_DefReg_t*) (SPI1_BASE_REG))
#define SPI2_REG		((SPI_DefReg_t*) (SPI2_BASE_REG))
#define SPI3_REG		((SPI_DefReg_t*) (SPI3_BASE_REG))
#define SPI4_REG		((SPI_DefReg_t*) (SPI4_BASE_REG))

// Macros for the SPI_CR1
#define FRAME_8_BIT_DATA			0
#define FRAME_16_BIT_DATA			1

#define NSS_SOFTWARE_DISABLE		0
#define NSS_SOFTWARE_ENABLE			1

#define FRAME_MSB_TR_FIRST			0
#define FRAME_LSB_TR_FIRST			1

#define SPI_DISABLE					0
#define SPI_ENABLE					1

#define SPI_SLAVE_CONFIG			0
#define SPI_MASTER_CONFIG			1

#define SPI_CPOL_CLCK_0				0
#define SPI_CPOL_CLCK_1				1

#define SPI_CPHA_FIRST_CLCK_FIRST_TR 				0
#define SPI_CPHA_FIRST_CLCK_SECOND_TR 				1

// Macros for RCC

#define RCC_APB1_SPI1_ENABLE 		(RCC_BASE_REG->RCC_APB2ENR |= (1 << 12))

// APIs
void spi_Init();
void spi_Config();





#endif /* INC_STM32F446XX_SPI_DRIVER_H_ */
