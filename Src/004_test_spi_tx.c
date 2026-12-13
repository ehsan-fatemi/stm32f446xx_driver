/*
 * 004_test_gpio_spi.c
 *
 *  Created on: Dec 11, 2026
 *      Author: efatemi
 */

 /*
  * For SPI Communication we need to take the following steps:
  * 1- Enable the RCC ( corresponding clock register)
  * 2- Set the hardware NSS or software NSS handling
  * 3- Set the data frame format (CPOL , CHPH , )
  * 4- Configure the prescaler
  * 5  Select 8-bit or 16-bit transmit frame
  * 6- Select the synchronous type (half/Full/Simplex)
  * 7-
  *
  *
  * SPI 1:
  * NSS 	-> PA15
  * SCK 	-> PB3
  * MISO 	-> PB4
  * MOSI 	-> PB5
  */

#include "../drivers/Inc/stm32f446xx_gpio_driver.h"
#include "../drivers/Inc/stm32f446xx_spi_driver.h"

#include <string.h>


void SPI1_GPIOInits(void)
{

	GPIO_HANLDLE_t SPIPins;

//	memset(&SPIPins , 0 , sizeof(SPIPins));

	SPIPins.pGPIO				  			= GPIOB;
	SPIPins.PIN_DEF_REG.GPIO_AFR  			= GPIOx_AFR_AF5;
	SPIPins.PIN_DEF_REG.GPIO_MODE 			= GPIOx_MODER_ALTFUNC;



	// SCLK
	SPIPins.PIN_DEF_REG.GPIO_PIN_NUMBER 	= GPIO_PIN_3;
	GPIO_Init(&SPIPins , GPIO_PIN_3);

	// MOSI
	SPIPins.PIN_DEF_REG.GPIO_PIN_NUMBER 	= GPIO_PIN_5;
	GPIO_Init(&SPIPins , GPIO_PIN_5);

//	// MISO
//	SPIPins.PIN_DEF_REG.GPIO_PIN_NUMBER 	= GPIO_PIN_4;
//	GPIO_Init(&SPIPins , GPIO_PIN_4);

//	// NSS
//	SPIPins.pGPIO				  			= GPIOB;
//	SPIPins.PIN_DEF_REG.GPIO_PIN_NUMBER 	= GPIO_PIN_15;
//	GPIO_Init(&SPIPins , GPIO_PIN_15);
}
void SPI1_Init()
{
	SPI_Handle_t SPI1Handle;

	SPI1Handle.pSPIx						= SPI1;
	SPI1Handle.SPIConfig.SPI_BusConfig		= SPI_BUS_CONFIG_FD;
	SPI1Handle.SPIConfig.SPI_CPOL 			= SPI_CPOL_LOW;
	SPI1Handle.SPIConfig.SPI_CPHA			= SPI_CPHA_LOW;
	SPI1Handle.SPIConfig.SPI_DeviceMode		= SPI_DEVICE_MODE_MASTER;
	SPI1Handle.SPIConfig.SPI_DFF			= SPI_DFF_8_BIT;
	SPI1Handle.SPIConfig.SPI_SclkSpeed		= SPI_SCLK_SPEED_DIV2;
	SPI1Handle.SPIConfig.SPI_SSM			= SPI_SSM_ENABLE;

	SPI_Init(&SPI1Handle);
}

void SPI2_GPIOInits(void)
{
/*
	  * SPI 2:
	  * NSS 	-> PB9
	  * SCK 	-> PB10
	  * MISO 	-> PB14
	  * MOSI 	-> PB15
*/

	GPIO_HANLDLE_t SPIPins;

//	memset(&SPIPins , 0 , sizeof(SPIPins));

	SPIPins.pGPIO				  			= GPIOB;
	SPIPins.PIN_DEF_REG.GPIO_MODE 			= GPIOx_MODER_ALTFUNC;
	SPIPins.PIN_DEF_REG.GPIO_AFR  			= GPIOx_AFR_AF5;
	SPIPins.PIN_DEF_REG.GPIO_OTYPE 			= GPIOx_OTYPER_PP;
	SPIPins.PIN_DEF_REG.GPIO_PUPD			= GPIOx_PUPDR_NO_PUPD;
	SPIPins.PIN_DEF_REG.GPIO_SPEED			= GPIOx_OSPEEDR_HIGH;

	// SCLK
	SPIPins.PIN_DEF_REG.GPIO_PIN_NUMBER 	= GPIO_PIN_13;
	GPIO_Init(&SPIPins , GPIO_PIN_13);

	// MOSI
	SPIPins.PIN_DEF_REG.GPIO_PIN_NUMBER 	= GPIO_PIN_15;
	GPIO_Init(&SPIPins , GPIO_PIN_15);

//	// MISO
//	SPIPins.PIN_DEF_REG.GPIO_PIN_NUMBER 	= GPIO_PIN_4;
//	GPIO_Init(&SPIPins , GPIO_PIN_4);

//	// NSS
//	SPIPins.pGPIO				  			= GPIOB;
//	SPIPins.PIN_DEF_REG.GPIO_PIN_NUMBER 	= GPIO_PIN_15;
//	GPIO_Init(&SPIPins , GPIO_PIN_15);
}

void SPI2_Init()
{
	SPI_Handle_t SPI2Handle;

	SPI2Handle.pSPIx						= SPI2;
	SPI2Handle.SPIConfig.SPI_BusConfig		= SPI_BUS_CONFIG_FD;
	SPI2Handle.SPIConfig.SPI_CPOL 			= SPI_CPOL_HIGH;
	SPI2Handle.SPIConfig.SPI_CPHA			= SPI_CPHA_HIGH;
	SPI2Handle.SPIConfig.SPI_DeviceMode		= SPI_DEVICE_MODE_MASTER;
	SPI2Handle.SPIConfig.SPI_DFF			= SPI_DFF_8_BIT;
	SPI2Handle.SPIConfig.SPI_SclkSpeed		= SPI_SCLK_SPEED_DIV2;
	SPI2Handle.SPIConfig.SPI_SSM			= SPI_SSM_ENABLE;

	SPI_Init(&SPI2Handle);
}
int main()
{
	// Initialising the GPIO Pins for SPI 1
//	SPI1_GPIOInits();
	SPI2_GPIOInits();

	// Initialising the SPI1 Peripheral
//	SPI1_Init();
	SPI2_Init();

	// Enabling the SPI1
//	SPI_PeripheralControl(SPI1 , Enable);
	SPI_PeripheralControl(SPI2 , Enable);

	char TxBuffer[] = "0x512";

//	SPI_TransmitData(SPI1 , (uint8_t *) TxBuffer , strlen(TxBuffer));
	SPI_TransmitData(SPI2 , (uint8_t *) TxBuffer , strlen(TxBuffer));



	while(1)
	{
		SPI_TransmitData(SPI2 , (uint8_t *) TxBuffer , strlen(TxBuffer));

		for(int i=0; i<500000;i++)
		{

		}

	}
	return 0;

}


