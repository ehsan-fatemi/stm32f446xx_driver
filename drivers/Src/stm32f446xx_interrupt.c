/*
 * stm32f446xx_interrupt.c
 *
 *  Created on: 5 Dec 2026
 *      Author: ehsan
 */
#include <stdint.h>
#include "../drivers/Inc/stm32f446xx_interrupt.h"
#include "../drivers/Inc/stm32f446xx.h"


/*
* Configuring the Interrupt
*/
/****************************************
* @fn			- IRQ_Config
*
* @brif			- This function Configures the Interrupt
*
* @param[in]	- The IRQ number
* @param[in]	- Enable / Disable
* @param[in]	-
*
* @return		- None
*
* @note			- None
*
*/
void IRQ_Config(uint8_t IRQNumber, uint8_t EnDis)
{
	if(EnDis == Enable)
	{
		if(IRQNumber <= 31)
		{
			*NVIC_ISER_0 |= (Enable << IRQNumber);
		}
		else if (IRQNumber >=32 && IRQNumber <=63)
		{
			*NVIC_ISER_1 |= (Enable << (IRQNumber % 32));
		}
		else if (IRQNumber >=64 && IRQNumber <= 95)
		{
			*NVIC_ISER_2 |= (Enable << (IRQNumber % 64));
		}
	}
	else
	{
		if(IRQNumber <= 31)
		{
			*NVIC_ICER_0 |= (Enable << IRQNumber);
		}
		else if (IRQNumber >=32 && IRQNumber <=63)
		{
			*NVIC_ICER_1 |= (Enable << (IRQNumber % 32));
		}
		else if (IRQNumber >=64 && IRQNumber <= 95)
		{
			*NVIC_ICER_2 |= (Enable << (IRQNumber % 64));
		}

	}

}

/*
* Setting the Interrupt Priority
*/
/****************************************
* @fn			- IRQ_Priority
*
* @brif			- This function Sets the Interrupt Priority
*
* @param[in]	- The IRQ number
* @param[in]	- The priority value
* @param[in]	-
*
* @return		- None
*
* @note			- None
*
*/
void IRQ_Priority(uint8_t IRQNumber, uint32_t IRQPriority )
{
	uint8_t arr, coll;
	coll = (IRQNumber % 4 ) * 8 ;
	arr  =  (IRQNumber / 4);

	uint8_t shift_amout = (coll) + (8 - NO_PR_BITS_IMPLEMENTED);

	*(NVIC_IPR + (arr) ) |= (IRQPriority << shift_amout);
}

/*
* Handling the Interrupt
*/
/****************************************
* @fn			- IRQ_Handling
*
* @brif			- This function Sets the Handles the Interrupt
*
* @param[in]	- The pin number
* @param[in]	-
* @param[in]	-
*
* @return		- None
*
* @note			- None
*
*/
void IRQ_Handling(uint8_t pin_number)
{
	if(EXTI->EXTI_PR & (1 << pin_number))
	{
		EXTI->EXTI_PR |= (1 << pin_number);

	}
}



