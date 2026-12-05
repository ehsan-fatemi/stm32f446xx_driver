/*
 * 003_test_gpio_interrupt.c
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

	// To generate an interrupt:
//	1- line should be configured and enabled (EXTI_IMR )
//	2- falling / rising  (EXTI_RTSR and EXTI_FTSR)
//	3- enabling the mask register
//	4- set the pending reg and reset

	NVIC_Config_t gpio_NVIC;
	gpio_NVIC.pNVIC 				= EXTI_REG;
	gpio_NVIC.EXTI_Def.EXTI_IMR 	= EXTI_IMR_MASKED;
	gpio_NVIC.EXTI_Def.EXTI_FTSR    = EXTI_FTSR_EN;
	gpio_NVIC.EXTI_Def.EXTI_RTSR    = EXTI_RTSR_EN;
	gpio_NVIC.EXTI_Def.EXTI_SWIER	= EXTI_SWIER_EN;
//	gpio_NVIC.EXTI_Def.EXTI_PR		= EXTI_PR_EN;

	IRQ_Config(gpio_NVIC , EXTI_LINE_13);

	for(;;)
	{

		if(!(GPIO_ReadFromInputPin(GPIOC , GPIO_PIN_13)))
		{
			GPIO_ToggleOutput(GPIOA , GPIO_PIN_5);

			software_delay();


		}

	}
}







