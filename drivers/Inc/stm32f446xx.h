/*
 * stm32f446xx.h
 *
 *  Created on: Nov 30, 2026
 *      Author: efatemi
 */

#ifndef INC_STM32F446XX_H_
#define INC_STM32F446XX_H_

#include "stm32f446xx_interrupt.h"
#include "stm32f446xx_gpio_driver.h"

#define Disable			0
#define Enable			1
#define Reset			Disable
#define Set				Enable
#define GPIO_PIN_SET	Set
#define GPIO_PIN_RESET	Reset

#define __v			volatile

typedef struct
{
	__v uint32_t SYSCFG_MEMRMP;
	__v uint32_t SYSCFG_PMC;
	__v uint32_t SYSCFG_EXTICR1;
	__v uint32_t SYSCFG_EXTICR2;
	__v uint32_t SYSCFG_EXTICR3;
	__v uint32_t SYSCFG_EXTICR4;
	__v uint32_t SYSCFG_CMPCR;
	__v uint32_t SYSCFG_CFGR;

}SYSCFGE_DefReg_t;

// Enable SYSCFGE Clock
#define SYSCFGE_BASE_ADDR            0x40013800

#define SYSCFGE_ClOCK_ENABLE		(RCC_BASE_REG->RCC_APB2ENR |= (1 << 14))

#endif /* INC_STM32F446XX_H_ */
