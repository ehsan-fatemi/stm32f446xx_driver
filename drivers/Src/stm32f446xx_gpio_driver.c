/*
 * stm32f446xx_gpio_driver.c
 *
 *  Created on: Nov 30, 2026
 *      Author: efatemi
 */

#include "stm32f446xx_gpio_driver.h"

void RCC_peripheral_EnDis(GPIO_REG_t * pGPIO, uint8_t EnDis)
{
	if(EnDis == Enable)
	{
		if(pGPIO == GPIOA)
		{
			RCC_GPIOA_ENABLE();
		}
		else if(pGPIO == GPIOB)
		{
			RCC_GPIOB_ENABLE();
		}
		else if(pGPIO == GPIOC)
		{
			RCC_GPIOC_ENABLE();
		}
		else if(pGPIO == GPIOD)
		{
			RCC_GPIOD_ENABLE();
		}
	}
	else
	{
		if(pGPIO == GPIOA)
		{
			RCC_GPIOA_DISABLE();
		}
		else if(pGPIO == GPIOB)
		{
			RCC_GPIOB_DISABLE();
		}
		else if(pGPIO == GPIOC)
		{
			RCC_GPIOC_DISABLE();
		}
		else if(pGPIO == GPIOD)
		{
			RCC_GPIOD_DISABLE();
		}
	}
}

void GPIO_init(GPIO_HANLDLE_t *gpio_handler , uint8_t pin_number)
{
	uint32_t mask = 0;

	if(gpio_handler->PIN_DEF_REG.GPIO_MODE <= GPIOx_MODER_ANALOG)
	{
		mask = gpio_handler->PIN_DEF_REG.GPIO_MODE << (2* pin_number);
		gpio_handler->pGPIO->GPIOx_MODER &= ~(3 << (2* pin_number));
		gpio_handler->pGPIO->GPIOx_MODER |= mask;
		mask = 0;
	}

	mask = gpio_handler->PIN_DEF_REG.GPIO_OTYPE << gpio_handler->PIN_DEF_REG.GPIO_PIN_NUMBER;
	gpio_handler->pGPIO->GPIOx_OTYPER &= ~(1 << gpio_handler->PIN_DEF_REG.GPIO_PIN_NUMBER);
	gpio_handler->pGPIO->GPIOx_OTYPER |= mask;
	mask = 0;

	mask = gpio_handler->PIN_DEF_REG.GPIO_SPEED << (2* gpio_handler->PIN_DEF_REG.GPIO_PIN_NUMBER);
	gpio_handler->pGPIO->GPIOx_OSPEEDR &= ~(3 << (2* gpio_handler->PIN_DEF_REG.GPIO_PIN_NUMBER));
	gpio_handler->pGPIO->GPIOx_OSPEEDR |= mask;
	mask = 0;

	mask = gpio_handler->PIN_DEF_REG.GPIO_PUPD << (2* gpio_handler->PIN_DEF_REG.GPIO_PIN_NUMBER);
	gpio_handler->pGPIO->GPIOx_PUPDR	&= ~(3 << (2* gpio_handler->PIN_DEF_REG.GPIO_PIN_NUMBER));
	gpio_handler->pGPIO->GPIOx_PUPDR	|= mask;
	mask = 0;

	mask = 0xFFF << (4* (gpio_handler->PIN_DEF_REG.GPIO_PIN_NUMBER % 8));
	(gpio_handler->PIN_DEF_REG.GPIO_PIN_NUMBER  <= 7)?\
															(gpio_handler->pGPIO->GPIOx_AFRL &= ~(mask)):\
															(gpio_handler->pGPIO->GPIOx_AFRH &= ~(mask));

	mask = gpio_handler->PIN_DEF_REG.GPIO_AFR << (4* (gpio_handler->PIN_DEF_REG.GPIO_PIN_NUMBER % 8));
	(gpio_handler->PIN_DEF_REG.GPIO_PIN_NUMBER  <= 7)?\
														(gpio_handler->pGPIO->GPIOx_AFRL |= mask):\
														(gpio_handler->pGPIO->GPIOx_AFRH |= mask);

}

void GPIO_Deinit(GPIO_HANLDLE_t *gpio_handler)
{
	if(gpio_handler->pGPIO == GPIOA)
	{
		RCC_GPIOA_RST();
	}
	else if(gpio_handler->pGPIO  == GPIOB)
	{
		RCC_GPIOB_RST();
	}
	else if(gpio_handler->pGPIO  == GPIOC)
	{
		RCC_GPIOC_RST();
	}
	else if(gpio_handler->pGPIO  == GPIOD)
	{
		RCC_GPIOD_RST();
	}
}
void GPIO_WriteToOutputPin(GPIO_HANLDLE_t *gpio_handler, uint8_t SetReset)
{
	uint8_t temp = (GPIO_PIN_SET << gpio_handler->PIN_DEF_REG.GPIO_PIN_NUMBER);

	if(SetReset == GPIO_PIN_SET)

	{
		gpio_handler->pGPIO->GPIOx_ODR |= temp;
	}
	else
	{
		gpio_handler->pGPIO->GPIOx_ODR &= ~(temp);
	}

}
