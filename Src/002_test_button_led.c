/*
 * 002_test_button_led.c
 *
 *  Created on: 5 Dec 2026
 *      Author: ehsan
 */

#include "stm32f446xx_gpio_driver.h"

void software_delay()
{
	for(uint32_t i=0; i<500000; i++);
}
int main()
{
	// Initialisation
	GPIO_HANLDLE_t gpio;

	// Initialising the LED
	gpio.pGPIO 						 = GPIOA;
	gpio.PIN_DEF_REG.GPIO_PIN_NUMBER = GPIO_PIN_5;
	gpio.PIN_DEF_REG.GPIO_MODE       = GPIOx_MODER_OUTPUT;
	gpio.PIN_DEF_REG.GPIO_SPEED      = GPIOx_OSPEEDR_HIGH;
	gpio.PIN_DEF_REG.GPIO_OTYPE		 = GPIOx_OTYPER_PP;
	// To check the @RCC_peripheral_EnDis
	RCC_peripheral_EnDis(gpio.pGPIO ,Enable);
	// To check the @GPIO_Init
	GPIO_Init(&gpio , gpio.PIN_DEF_REG.GPIO_PIN_NUMBER);


	// Initialising the Button
	gpio.pGPIO 						 = GPIOC;
	gpio.PIN_DEF_REG.GPIO_PIN_NUMBER = GPIO_PIN_13;
	gpio.PIN_DEF_REG.GPIO_MODE       = GPIOx_MODER_INPUT;
	gpio.PIN_DEF_REG.GPIO_SPEED      = GPIOx_OSPEEDR_HIGH;
//	gpio.PIN_DEF_REG.GPIO_PUPD       = GPIOx_PUPDR_PU;
	gpio.PIN_DEF_REG.GPIO_PUPD       = GPIOx_PUPDR_PD;
	// To check the @RCC_peripheral_EnDis
	RCC_peripheral_EnDis(gpio.pGPIO ,Enable);
	// To check the @GPIO_Init
	GPIO_Init(&gpio , gpio.PIN_DEF_REG.GPIO_PIN_NUMBER);


	uint16_t input_port;
	uint8_t input_pin;
	for(;;)
	{
		// To check the @GPIO_ReadFromInputPin
		input_pin 	= GPIO_ReadFromInputPin(gpio.pGPIO , gpio.PIN_DEF_REG.GPIO_PIN_NUMBER);
		// To check the @GPIO_ReadFromInputPort
		input_port 	= GPIO_ReadFromInputPort(gpio.pGPIO);

		if(!(GPIO_ReadFromInputPin(GPIOC , GPIO_PIN_13)))
		{
			GPIO_ToggleOutput(GPIOA , GPIO_PIN_5);

			software_delay();


		}

	}
}




