/*
 * 003_test_gpio_interrupt.c
 *
 *  Created on: 5 Dec 2026
 *      Author: ehsan
 */


//#include "stm32f446xx_gpio_driver.h"
#include "../drivers/Inc/stm32f446xx_gpio_driver.h"
//../drivers/Inc/stm32f446xx_interrupt.h
#include "../drivers/Inc/stm32f446xx_interrupt.h"

#include <string.h>

void software_delay()
{
	for(uint32_t i=0; i<500000; i++);
}
int main()
{
	// Initialisation
	GPIO_HANLDLE_t GPIOLed, GPIOBtn;

	memset(&GPIOLed , 0 , sizeof(GPIOLed));
	memset(&GPIOBtn , 0 , sizeof(GPIOBtn));

	// Initialising the LED
	GPIOLed.pGPIO 						 = GPIOA;
	GPIOLed.PIN_DEF_REG.GPIO_PIN_NUMBER = GPIO_PIN_5;
	GPIOLed.PIN_DEF_REG.GPIO_MODE       = GPIOx_MODER_OUTPUT;
	GPIOLed.PIN_DEF_REG.GPIO_SPEED      = GPIOx_OSPEEDR_HIGH;
	GPIOLed.PIN_DEF_REG.GPIO_OTYPE		 = GPIOx_OTYPER_PP;

	RCC_peripheral_EnDis(GPIOLed.pGPIO ,Enable);

	GPIO_Init(&GPIOLed , GPIOLed.PIN_DEF_REG.GPIO_PIN_NUMBER);


	// Initialising the Button
	GPIOBtn.pGPIO 						 = GPIOC;
	GPIOBtn.PIN_DEF_REG.GPIO_PIN_NUMBER = GPIO_PIN_13;
	GPIOBtn.PIN_DEF_REG.GPIO_MODE       = GPIOx_MODER_IT_FT;
	GPIOBtn.PIN_DEF_REG.GPIO_SPEED      = GPIOx_OSPEEDR_HIGH;
	GPIOBtn.PIN_DEF_REG.GPIO_PUPD       = GPIOx_PUPDR_PD;

	RCC_peripheral_EnDis(GPIOBtn.pGPIO ,Enable);

	GPIO_Init(&GPIOBtn , GPIOBtn.PIN_DEF_REG.GPIO_PIN_NUMBER);

	IRQ_Config(EXTI_Line10_15_interrupt, Enable);

	IRQ_Priority(EXTI_Line10_15_interrupt , NVIC_PR15 );

	// To generate an interrupt:
//	1- line should be configured and enabled (EXTI_IMR )
//	2- falling / rising  (EXTI_RTSR and EXTI_FTSR)
//	3- enabling the mask register
//	4- set the pending reg and reset


	for(;;)
	{

//		if(!(GPIO_ReadFromInputPin(GPIOC , GPIO_PIN_13)))
//		{
//			GPIO_ToggleOutput(GPIOA , GPIO_PIN_5);
//
//			software_delay();
//
//
//		}

	}
}

void EXTI15_10_IRQHandler()
{
	IRQ_Handling(GPIO_PIN_13);
	GPIO_ToggleOutput(GPIOA , GPIO_PIN_5);
}






