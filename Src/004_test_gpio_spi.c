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

int main()
{
	RCC_peripheral_EnDis(GPIOA , Enable);
	RCC_peripheral_EnDis(GPIOB , Enable);



	GPIO_HANLDLE_t gpio;
	memset(&gpio , 0 , sizeof(gpio));

	gpio.PIN_DEF_REG.GPIO_PIN_NUMBER 	= GPIO_PIN_15;
	gpio.PIN_DEF_REG.GPIO_MODE 			= GPIOx_MODER_ALTFUNC;
	gpio.PIN_DEF_REG.GPIO_AFR  			= GPIOx_AFR_AF5;
	gpio.pGPIO				  			= GPIOA;
	GPIO_Init(&gpio , GPIO_PIN_15);

	gpio.pGPIO				   			= GPIOB;
	gpio.PIN_DEF_REG.GPIO_PIN_NUMBER 	= GPIO_PIN_3;
	GPIO_Init(&gpio , GPIO_PIN_3);
	gpio.PIN_DEF_REG.GPIO_PIN_NUMBER 	= GPIO_PIN_4;
	GPIO_Init(&gpio , GPIO_PIN_4);
	gpio.PIN_DEF_REG.GPIO_PIN_NUMBER 	= GPIO_PIN_5;
	GPIO_Init(&gpio , GPIO_PIN_5);




}


