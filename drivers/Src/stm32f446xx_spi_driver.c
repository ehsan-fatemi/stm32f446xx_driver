/*
 * stm32f446xx_spi_driver.c
 *
 *  Created on: Dec 11, 2026
 *      Author: efatemi
 */
#include "../Inc/stm32f446xx_spi_driver.h"
#include "../Inc/stm32f446xx_gpio_driver.h"


void spi_Init()
{


	RCC_APB1_SPI1_ENABLE;
//	if( GPIO.mode >= GPIO.mode.alternative_function)
//	{
//		if(spi == SPI1)
//		{
//
//		}
//		else if(spi == SPI4)
//		{
//			RCC.APB2 |= (1 << 13);
//		}
//	}
}
void spi_Config();
