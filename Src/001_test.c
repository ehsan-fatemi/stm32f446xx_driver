/*
 * 001_test.c
 *
 *  Created on: Nov 30, 2026
 *      Author: efatemi
 */

#include "stm32f446xx_gpio_driver.h"

int main()
{
	// Initialisation
	GPIO_HANLDLE_t gpio;
	gpio.pGPIO 						 = GPIOA;
	gpio.PIN_DEF_REG.GPIO_PIN_NUMBER = GPIO_PIN_5;
	gpio.PIN_DEF_REG.GPIO_MODE       = GPIOx_MODER_OUTPUT;
	gpio.PIN_DEF_REG.GPIO_SPEED      = GPIOx_OSPEEDR_HIGH;
	gpio.PIN_DEF_REG.GPIO_OTYPE		 = GPIOx_OTYPER_PP;

	// To check the @RCC_peripheral_EnDis
	RCC_peripheral_EnDis(gpio.pGPIO ,Enable);
	// To check the @GPIO_DeInit
	GPIO_DeInit(&gpio);
	// To check the @GPIO_Init
	GPIO_Init(&gpio , gpio.PIN_DEF_REG.GPIO_PIN_NUMBER);
	// To check the @GPIO_WriteToOutputPin
	GPIO_WriteToOutputPin(gpio.pGPIO , gpio.PIN_DEF_REG.GPIO_PIN_NUMBER ,GPIO_PIN_SET);
	// To check the @GPIO_WriteToOutputPin
	GPIO_WriteToOutputPin(gpio.pGPIO,gpio.PIN_DEF_REG.GPIO_PIN_NUMBER,  GPIO_PIN_RESET);
	// To check the @ GPIO_WriteToOutputPort
	GPIO_WriteToOutputPort(gpio.pGPIO , 0xFFFF);
	GPIO_WriteToOutputPort(gpio.pGPIO , 0b1010101010101010);
	GPIO_WriteToOutputPort(gpio.pGPIO  , (uint16_t)GPIO_PIN_SET);		// 0x0001
	GPIO_WriteToOutputPort(gpio.pGPIO , (uint16_t)GPIO_PIN_RESET); 		// 0x0000
	// To check the @GPIO_ToggleOutput
	GPIO_ToggleOutput(gpio.pGPIO , gpio.PIN_DEF_REG.GPIO_PIN_NUMBER);
	GPIO_ToggleOutput(gpio.pGPIO , gpio.PIN_DEF_REG.GPIO_PIN_NUMBER);
	GPIO_ToggleOutput(gpio.pGPIO , gpio.PIN_DEF_REG.GPIO_PIN_NUMBER);
	GPIO_ToggleOutput(gpio.pGPIO , gpio.PIN_DEF_REG.GPIO_PIN_NUMBER);

	uint16_t input_port;
	uint8_t input_pin;
	for(;;)
	{
		// To check the @GPIO_ReadFromInputPin
		input_pin 	= GPIO_ReadFromInputPin(gpio.pGPIO , gpio.PIN_DEF_REG.GPIO_PIN_NUMBER);
		// To check the @GPIO_ReadFromInputPort
		input_port 	= GPIO_ReadFromInputPort(gpio.pGPIO);

		// To test if button toggles the led

	}
}

