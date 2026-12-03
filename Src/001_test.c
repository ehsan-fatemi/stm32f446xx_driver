/*
 * 001_test.c
 *
 *  Created on: Nov 30, 2026
 *      Author: efatemi
 */

#include "stm32f446xx_gpio_driver.h"

int main()
{
	GPIO_HANLDLE_t gpio;
	gpio.pGPIO 						 = GPIOA;
	gpio.PIN_DEF_REG.GPIO_PIN_NUMBER = GPIO_PIN_5;
	gpio.PIN_DEF_REG.GPIO_MODE       = GPIOx_MODER_OUTPUT;
	gpio.PIN_DEF_REG.GPIO_SPEED      = GPIOx_OSPEEDR_HIGH;
	gpio.PIN_DEF_REG.GPIO_OTYPE		 = GPIOx_OTYPER_PP;

	RCC_peripheral_EnDis(gpio.pGPIO ,Enable);
	GPIO_Deinit(&gpio);

	GPIO_init(&gpio , gpio.PIN_DEF_REG.GPIO_PIN_NUMBER);

	GPIO_WriteToOutputPin(&gpio, GPIO_PIN_SET);

	GPIO_WriteToOutputPin(&gpio, GPIO_PIN_RESET);

	gpio.PIN_DEF_REG.GPIO_MODE       = GPIOx_MODER_ALTFUNC;
	gpio.PIN_DEF_REG.GPIO_AFR		 = GPIOx_AFR_AF4;

	GPIO_init(&gpio , gpio.PIN_DEF_REG.GPIO_PIN_NUMBER);

	RCC_peripheral_EnDis(gpio.pGPIO ,Disable);

	for(;;);
}

