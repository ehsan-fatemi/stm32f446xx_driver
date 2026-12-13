/*
 * stm32f446xx_gpio_driver.c
 *
 *  Created on: Nov 30, 2026
 *      Author: efatemi
 */

#include "../Inc/stm32f446xx_gpio_driver.h"

/*
 * Enabling/Disabling Peripheral Clock
 */
/****************************************
 * @fn			- RCC_peripheral_EnDis
 *
 * @brif		- This function enables or disables the peripheral clock for the given GPIO port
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

/*
 * GPIO init/de-init
 */
/*
 * Initialise the GPIO Pin
 */
/****************************************
 * @fn			- GPIO_Init
 *
 * @brif		- This function initialises the GPIO Pin
 *
 * @param[in]	- The base address of the GPIO peripheral
 * @param[in]	-
 * @param[in]	-
 *
 * @return		- None
 *
 * @note		- None
 *
 */
void GPIO_Init(GPIO_HANLDLE_t *gpio_handler , uint8_t pin_number)
{

	RCC_peripheral_EnDis(gpio_handler->pGPIO , Enable);

	uint32_t mask = 0;

	if(gpio_handler->PIN_DEF_REG.GPIO_MODE <= GPIOx_MODER_ANALOG)
	{
		mask = gpio_handler->PIN_DEF_REG.GPIO_MODE << (2* pin_number);
		gpio_handler->pGPIO->GPIOx_MODER &= ~(3 << (2* pin_number));
		gpio_handler->pGPIO->GPIOx_MODER |= mask;
		mask = 0;
	}

	else		// interrupt mode
	{


		SYSCFGE_ClOCK_ENABLE;

			uint8_t arr = pin_number / 4;
			uint8_t row = (pin_number % 4) * 4;

			SYSCFGE->SYSCFG_EXTICR[arr] = (EXTI_PORT(gpio_handler->pGPIO) << row);

			EXTI->EXTI_IMR |= (1 << pin_number);

			if(gpio_handler->PIN_DEF_REG.GPIO_MODE == GPIOx_MODER_IT_RT)
			{
				EXTI->EXTI_RTSR |= EXTI_RTSR_EN << pin_number;
				EXTI->EXTI_FTSR &= (EXTI_FTSR_DIS << pin_number);
			}
			else if(gpio_handler->PIN_DEF_REG.GPIO_MODE == GPIOx_MODER_IT_FT)
			{
				EXTI->EXTI_FTSR |= EXTI_FTSR_EN << pin_number;
				EXTI->EXTI_RTSR &= (EXTI_RTSR_DIS << pin_number);
			}
			else if(gpio_handler->PIN_DEF_REG.GPIO_MODE == GPIOx_MODER_IT_RFT)
			{
				EXTI->EXTI_FTSR |= EXTI_FTSR_EN << pin_number;
				EXTI->EXTI_RTSR |= EXTI_RTSR_EN << pin_number;
			}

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

/*
 * De-init the GPIO Port, (Reset the GPIO Port Clock)
 */
/****************************************
 * @fn			- GPIO_DeInit
 *
 * @brif		- This function Reset the GPIO Port Clock
 *
 * @param[in]	- The base address of the GPIO peripheral
 * @param[in]	-
 * @param[in]	-
 *
 * @return		- None
 *
 * @note		- None
 *
 */
void GPIO_DeInit(GPIO_HANLDLE_t *gpio_handler)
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

/*
 * GPIO Read/Write/Toggle Control
 */

/*
 * Set/Reset the Pin Output
 */
/****************************************
 * @fn			- GPIO_WriteToOutputPin
 *
 * @brif		- This function Set/Reset the GPIO Pin Output
 *
 * @param[in]	- The base address of the GPIO peripheral
 * @param[in]	- The given Pine
 * @param[in]	- The Set/Reset value
 *
 * @return		- None
 *
 * @note		- None
 *
 */
void GPIO_WriteToOutputPin(GPIO_REG_t * pGPIO , uint8_t pin_number , uint8_t SetReset)
{
	uint8_t temp = (GPIO_PIN_SET << pin_number);

	if(SetReset == GPIO_PIN_SET)

	{
		pGPIO->GPIOx_ODR |= temp;
	}
	else
	{
		pGPIO->GPIOx_ODR &= ~(temp);
	}

}

/*
 * Set/Reset the Port Output
 */
/****************************************
 * @fn			- GPIO_WriteToOutputPort
 *
 * @brif		- This function Set/Reset the GPIO Port Output
 *
 * @param[in]	- The base address of the GPIO peripheral
 * @param[in]	- The Set/Reset value
 * @param[in]	-
 *
 * @return		- None
 *
 * @note		- None
 *
 */
void GPIO_WriteToOutputPort(GPIO_REG_t *gpio_hendler, uint16_t SetReset)
{
	gpio_hendler->GPIOx_ODR = SetReset;
}


/*
 * Toggle the Pin Output
 */
/****************************************
 * @fn			- GPIO_ToggleOutput
 *
 * @brif		- This function Toggles the GPIO Pin Output
 *
 * @param[in]	- The base address of the GPIO peripheral
 * @param[in]	- The Pin number
 * @param[in]	-
 *
 * @return		- None
 *
 * @note		- None
 *
 */
void GPIO_ToggleOutput(GPIO_REG_t * pGPIO , uint8_t pin_number)
{
	pGPIO->GPIOx_ODR ^= (1 << pin_number);

}

/*
 * Read From Pin
 */
/****************************************
 * @fn			- GPIO_ReadFromInputPin
 *
 * @brif		- This function reads the state of the given GPIO pin
 *
 * @param[in]	- The base address of the GPIO peripheral
 * @param[in]	- Number of the pin
 * @param[in]	-
 *
 * @return		- 0 or 1
 *
 * @note		- None
 *
 */
uint8_t GPIO_ReadFromInputPin(GPIO_REG_t * pGPIO, uint8_t pin_number)
{
//	uint16_t mask = (1 << pin_number);
//	uint8_t read_value = (pGPIO->GPIOx_IDR & mask) >> pin_number;
	uint8_t read_value = (uint8_t)((pGPIO->GPIOx_IDR >> pin_number) & 0x01);
	return read_value;
}

/*
* Read From Port
*/
/****************************************
* @fn			- GPIO_ReadFromInputPort
*
* @brif			- This function reads the state of the given GPIO Port
*
* @param[in]	- The base address of the GPIO peripheral
* @param[in]	-
* @param[in]	-
*
* @return		- 16 status of 0 or 1
*
* @note			- None
*
*/
uint16_t GPIO_ReadFromInputPort(GPIO_REG_t * pGPIO)
{
	uint16_t read_value = pGPIO->GPIOx_IDR;
	return read_value;
}



