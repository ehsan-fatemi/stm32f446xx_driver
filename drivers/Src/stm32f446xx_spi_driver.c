/*
 * stm32f446xx_spi_driver.c
 *
 *  Created on: Dec 11, 2026
 *      Author: efatemi
 */
#include "../Inc/stm32f446xx_spi_driver.h"
#include "../Inc/stm32f446xx_gpio_driver.h"
#include "../Inc/stm32f446xx.h"



/*
 * Enabling/Disabling Peripheral Clock
 */
/****************************************
 * @fn			- SPI_PClckControl
 *
 * @brif		- This function enables or disables the peripheral clock for the given SPI
 *
 * @param[in]	- The base address of the GPIO peripheral
 * @param[in]	- Enable or disable macro
 * @param[in]	-
 *
 * @return		- None
 *
 * @note		- None
 *
 */
void SPI_PClckControl(SPI_DefReg_t * pSPIx , uint8_t EnDis)
{
	if(pSPIx == SPI1)
	{
		(EnDis) ? (SPI1_PCLCK_ENABLE()) : (SPI1_PCLCK_DISABLE());
	}
	else if(pSPIx == SPI2)
	{
		(EnDis) ? (SPI2_PCLCK_ENABLE()) : ((SPI2_PCLCK_DISABLE()));
	}
	else if(pSPIx == SPI3)
	{
		(EnDis) ? (SPI3_PCLCK_ENABLE()) : ((SPI3_PCLCK_DISABLE()));
	}
	else if(pSPIx == SPI4)
	{
		(EnDis) ? (SPI4_PCLCK_ENABLE()) : ((SPI4_PCLCK_DISABLE()));
	}
}


/*
 * Initialising or De-initializing the SPI
 */
/****************************************
 * @fn			- SPI_Init
 *
 * @brif		- This function initialises the SPI Peripheral
 *
 * @param[in]	- The base address of the SPI peripheral
 * @param[in]	-
 * @param[in]	-
 *
 * @return		- None
 *
 * @note		-
 *
 */
void SPI_Init(SPI_Handle_t * pSPIHandle)
{
	SPI_PClckControl(pSPIHandle->pSPIx , Enable);

	uint32_t tempReg = 0;

	tempReg |= (pSPIHandle->SPIConfig.SPI_CPHA << SPI_CR1_CPHA);			// CPHA
	tempReg |= (pSPIHandle->SPIConfig.SPI_CPOL << SPI_CR1_CPOL);			// CPOL
	tempReg |= (pSPIHandle->SPIConfig.SPI_DeviceMode << SPI_CR1_MSTR);		// Master / Slave Config
	tempReg |= (pSPIHandle->SPIConfig.SPI_SclkSpeed << SPI_CR1_BR);		//	Baud rate
//	tempReg |= (Enable << SPI_CR1_SPE);									// Enable
//	tempReg |= (pSPIHandle->SPIConfig.SPI_SSM << SPI_CR1_SSM);				//	SSM Enable/Disable
	tempReg |= (pSPIHandle->SPIConfig.SPI_DFF << SPI_CR1_DFF);			//	Data Frame 8 or 16 bits
	tempReg |= (pSPIHandle->SPIConfig.SPI_SSM << SPI_CR1_SSM);
	tempReg |= (pSPIHandle->SPIConfig.SPI_SSM << SPI_CR1_SSI);

	if(pSPIHandle->SPIConfig.SPI_BusConfig == SPI_BUS_CONFIG_FD)
	{
		tempReg &= ~(Enable<< SPI_CR1_BIDIMODE);
	}
	else if(pSPIHandle->SPIConfig.SPI_BusConfig == SPI_BUS_CONFIG_HD)
	{
		tempReg |= (Enable << SPI_CR1_BIDIMODE);			//	1: 1-line bidirectional data mode selected
	}
	else if(pSPIHandle->SPIConfig.SPI_BusConfig == SPI_BUS_CONFIG_SIMPLEX_RX)
	{
		tempReg &= ~(Enable << SPI_CR1_BIDIMODE);

		tempReg |= (Enable << SPI_CR1_RXONLY);				// 1: Output disabled (Receive-only mode) / 0: full-duplex (Transmit and receive)
	}

	pSPIHandle->pSPIx->SPI_CR1 = tempReg;
}

/*
 * Initialising or De-initializing the SPI
 */
/****************************************
 * @fn			- SPI_DeInit
 *
 * @brif		- This function De-initialises the SPI Peripheral
 *
 * @param[in]	- The base address of the SPI peripheral
 * @param[in]	-
 * @param[in]	-
 *
 * @return		- None
 *
 * @note		-
 *
 */
void SPI_DeInit(SPI_Handle_t * pSPIHandle);


/*
 * Transmiting Data of SPI
 */
/****************************************
 * @fn			- SPI_TransmitData
 *
 * @brif		- This function Transmits the data
 *
 * @param[in]	- The base address of the SPI peripheral
 * @param[in]	- Transmitting Buffer
 * @param[in]	- Length of the data 8/16 bits
 *
 * @return		- None
 *
 * @note		- This is blocking call
 *
 */
void SPI_TransmitData(SPI_DefReg_t * pSPIx , uint8_t *pTxBuffer , uint32_t Len)
{
	while(Len > 0)
	{
//		while((pSPIx->SPI_SR & (1 >> SPI_SR_TXE)) != SPI_TX_BUFFER_EMPTY)
//		{
//			// Waiting
//		}

		while(!(SPI_GetFlagStatus(pSPIx , SPI_FLAG_TXE)))
		{
			// Waiting
		}

//		if((pSPIx->SPI_CR1 & (Enable << SPI_CR1_DFF)))
//		{
//			pSPIx->SPI_DR = *((uint16_t*)pTxBuffer);
//			Len--;
//			Len--;
//			(uint16_t*)(pTxBuffer)++;
//		}
//		else if(!(pSPIx->SPI_CR1 & (Enable << SPI_CR1_DFF)))
//		{
//			pSPIx->SPI_DR = *pTxBuffer;
//			Len--;
//			pTxBuffer++;
//		}
		if ((pSPIx->SPI_CR1 & (1U << SPI_CR1_DFF)) == 0)  // 8-bit frame
		{
		    *((volatile uint8_t *)&pSPIx->SPI_DR) = *pTxBuffer++;
		    Len--;
		}
		else  // 16-bit frame
		{
		    if (Len < 2)
		        return; // Or report an error: a complete 16-bit frame needs 2 bytes

		    // Pack the bytes in the order your protocol expects.
		    uint16_t data = (uint16_t)pTxBuffer[0]
		                  | ((uint16_t)pTxBuffer[1] << 8);

		    *((volatile uint16_t *)&pSPIx->SPI_DR) = data;
		    pTxBuffer += 2;
		    Len -= 2;
		}

	}

}
void SPI_ReceiveData(SPI_Handle_t * pSPIHandle , uint8_t *pRxBuffer , uint32_t Len);

/*
 * The Status Flags of SPI
 */
/****************************************
 * @fn			- SPI_GetFlagStatus
 *
 * @brif		- This function returns the status flag of the SPI
 *
 * @param[in]	- The base address of the SPI peripheral
 * @param[in]	- The Element we want to know if it is set or reset
 * @param[in]	-
 *
 * @return		- FLAG_RESET / FLAG_SET
 *
 * @note		-
 *
 */
uint8_t SPI_GetFlagStatus(SPI_DefReg_t * pSPIx , uint32_t flagName)
{
	if(pSPIx->SPI_SR & flagName)
	{
		return FLAG_SET;
	}
	return FLAG_RESET;
}

/*
 * SPI Interupt Control; IRQ config and ISR handling
 */
void SPI_IRQInterruptConfig(uint8_t IRQNumber , uint8_t EnDis);
void SPI_IRQPriorityConfig(uint8_t IRQNumber , uint32_t IRQPriority);
void GPIO_IRQHandling(SPI_Handle_t * pSPIHandle);


/*
 * The Enabling/Disabling the SPI
 */
/****************************************
 * @fn			- SPI_PeripheralControl
 *
 * @brif		- This function returns the status flag of the SPI
 *
 * @param[in]	- The base address of the SPI peripheral
 * @param[in]	- The Enable/Disable Command
 * @param[in]	-
 *
 * @return		-
 *
 * @note		-
 *
 */
void SPI_PeripheralControl(SPI_DefReg_t *pSPIx , uint8_t EnDis)
{
	if(EnDis)
	{
		pSPIx->SPI_CR1 |= (Enable << SPI_CR1_SPE);
	}
	else
	{
		pSPIx->SPI_CR1 &= ~(Enable << SPI_CR1_SPE);
	}
}
