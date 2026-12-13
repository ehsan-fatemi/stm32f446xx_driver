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

typedef struct
{
	uint8_t SPI_DeviceMode;
	uint8_t SPI_BusConfig;
	uint8_t SPI_SclkSpeed;
	uint8_t SPI_DFF;
	uint8_t SPI_CPOL;
	uint8_t SPI_CPHA;
	uint8_t SPI_SSM;

}SPI_Config_t;

typedef struct
{
	SPI_DefReg_t *  pSPIx;
	SPI_Config_t 	SPIConfig;

}SPI_Handle_t;

#define SPI1_BASE_REG		0x040013000			// APB2
#define SPI2_BASE_REG		0x040003800			// APB1
#define SPI3_BASE_REG		0x040003C00			// APB1
#define SPI4_BASE_REG		0x040013400			// APB2

#define SPI1		((SPI_DefReg_t*) (SPI1_BASE_REG))
#define SPI2		((SPI_DefReg_t*) (SPI2_BASE_REG))
#define SPI3		((SPI_DefReg_t*) (SPI3_BASE_REG))
#define SPI4		((SPI_DefReg_t*) (SPI4_BASE_REG))

/*
 * @SPI_DeviceMode
 */
#define SPI_DEVICE_MODE_SLAVE			0
#define SPI_DEVICE_MODE_MASTER			1

/*
 * @SPI_BusConfig
 */
#define SPI_BUS_CONFIG_FD				1
#define SPI_BUS_CONFIG_HD				2
//#define SPI_BUS_CONFIG_SIMPLEX_TX		3
#define SPI_BUS_CONFIG_SIMPLEX_RX		3

/*
 * @SPI_SclkSpeed
 */
#define SPI_SCLK_SPEED_DIV2			      0 // 000: fPCLK/2
#define SPI_SCLK_SPEED_DIV4			      1 // 001: fPCLK/4
#define SPI_SCLK_SPEED_DIV8			      1 //010: fPCLK/8
#define SPI_SCLK_SPEED_DIV16		      1 //011: fPCLK/16
#define SPI_SCLK_SPEED_DIV32		      1 //100: fPCLK/32
#define SPI_SCLK_SPEED_DIV64		      1 //101: fPCLK/64
#define SPI_SCLK_SPEED_DIV128		      1 //110: fPCLK/128
#define SPI_SCLK_SPEED_DIV256		      1 //111: fPCLK/256

/*
 * @SPI_DFF
 */
#define SPI_DFF_8_BIT				0
#define SPI_DFF_16_BIT				1

/*
 * @SPI_CPOL
 */
#define SPI_CPOL_LOW				0
#define SPI_CPOL_HIGH				1

/*
 * @SPI_CPHA
 */
#define SPI_CPHA_LOW				0
#define SPI_CPHA_HIGH				1

/*
 * @SPI_CPHA
 */
#define SPI_CPHA_LOW				0
#define SPI_CPHA_HIGH				1

/*
 * @SPI_SSM
 */
#define SPI_SSM_DISABLE				0
#define SPI_SSM_ENABLE				1

#define FRAME_MSB_TR_FIRST			0
#define FRAME_LSB_TR_FIRST			1

#define SPI_DISABLE					0
#define SPI_ENABLE					1





// Macros for RCC

#define SPI1_PCLCK_ENABLE() 		(RCC_BASE_REG->RCC_APB2ENR |= (1 << 12))
#define SPI1_PCLCK_DISABLE()		(RCC_BASE_REG->RCC_APB2ENR &= ~(1 << 12))
#define SPI2_PCLCK_ENABLE() 		(RCC_BASE_REG->RCC_APB1ENR |= (1 << 14))
#define SPI2_PCLCK_DISABLE() 		(RCC_BASE_REG->RCC_APB1ENR &= ~(1 << 14))
#define SPI3_PCLCK_ENABLE() 		(RCC_BASE_REG->RCC_APB1ENR |= (1 << 15))
#define SPI3_PCLCK_DISABLE() 		(RCC_BASE_REG->RCC_APB1ENR &= ~(1 << 15))
#define SPI4_PCLCK_ENABLE() 		(RCC_BASE_REG->RCC_APB2ENR |= (1 << 13))
#define SPI4_PCLCK_DISABLE() 		(RCC_BASE_REG->RCC_APB2ENR &= ~(1 << 13))

/**************************************
 * 		APIs supported by this driver
 **************************************
*/

/*
 * Enabling/Disabling Peripheral Clock
 */
void SPI_PClckControl(SPI_DefReg_t * pSPIx , uint8_t EnDis);

/*
 * Initialising or De-initializing the SPI
 */
void SPI_Init(SPI_Handle_t * pSPIHandle);
void SPI_DeInit(SPI_Handle_t * pSPIHandle);


/*
 * Data Send and Receive
 */
void SPI_TransmitData(SPI_DefReg_t * pSPIx , uint8_t *pTxBuffer , uint32_t Len);
void SPI_ReceiveData(SPI_Handle_t * pSPIHandle , uint8_t *pRxBuffer , uint32_t Len);

/*
 * SPI Interupt Control; IRQ config and ISR handling
 */
void SPI_IRQInterruptConfig(uint8_t IRQNumber , uint8_t EnDis);
void SPI_IRQPriorityConfig(uint8_t IRQNumber , uint32_t IRQPriority);
void GPIO_IRQHandling(SPI_Handle_t * pSPIHandle);

/*
 * SPI Status Flag Return
 */
uint8_t SPI_GetFlagStatus(SPI_DefReg_t * pSPIx , uint32_t flagName);

/*
 * Other Peripheral Control APIs
 */
void SPI_PeripheralControl(SPI_DefReg_t *pSPIx , uint8_t EnDis);


#endif /* INC_STM32F446XX_SPI_DRIVER_H_ */
