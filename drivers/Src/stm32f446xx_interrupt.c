/*
 * stm32f446xx_interrupt.c
 *
 *  Created on: 5 Dec 2026
 *      Author: ehsan
 */
#include <stdint.h>
#include "stm32f446xx_interrupt.h"
#include "stm32f446xx.h"


void IRQ_Config(NVIC_Config_t nvic_config , uint8_t line)
{
	SYSCFGE_ClOCK_ENABLE;

	uint32_t mask = 0;
	mask = nvic_config.EXTI_Def.EXTI_IMR << line;
	nvic_config.pNVIC->EXTI_IMR |= mask;
	mask = 0;

	mask = nvic_config.EXTI_Def.EXTI_FTSR << line;
	nvic_config.pNVIC->EXTI_FTSR |= mask;
	mask = 0;

	mask = nvic_config.EXTI_Def.EXTI_RTSR << line;
	nvic_config.pNVIC->EXTI_RTSR |= mask;
	mask = 0;

	mask = nvic_config.EXTI_Def.EXTI_SWIER << line;
	nvic_config.pNVIC->EXTI_SWIER |= mask;
}

void EXTI3_IRQHandler()
{

}


