/*
 * stm32f446xx_interrupt.h
 *
 *  Created on: 5 Dec 2026
 *      Author: ehsan
 */

#ifndef INC_STM32F446XX_INTERRUPT_H_
#define INC_STM32F446XX_INTERRUPT_H_
#include <stdint.h>

#define APB2_0x40013800


typedef struct
{
	uint32_t EXTI_IMR;
	uint32_t EXTI_EMR;
	uint32_t EXTI_RTSR;
	uint32_t EXTI_FTSR;
	uint32_t EXTI_SWIER;
	uint32_t EXTI_PR;

}EXTI_Reg_t;


typedef struct
{
	uint8_t EXTI_IMR;
	uint8_t EXTI_EMR;
	uint8_t EXTI_RTSR;
	uint8_t EXTI_FTSR;
	uint8_t EXTI_SWIER;
	uint8_t EXTI_PR;
}EXTI_Def_t;

typedef struct
{
	EXTI_Reg_t* pNVIC;
	EXTI_Def_t  EXTI_Def;

}NVIC_Config_t;



#define EXTI_REG		((EXTI_Reg_t*) (0x40013C00))
//#define NVIC_EXTI1_REG			0x0000005C // TODO

#define EXTI_IMR_MASKED			1 //	0: Interrupt request from line x is masked
#define EXTI_IMR_NOT_MASKED		0 //	1: Interrupt request from line x is not masked

#define EXTI_RTSR_DIS			0 //	0: Rising trigger disabled (for Event and Interrupt) for input line
#define EXTI_RTSR_EN			1 //	1: Rising trigger enabled (for Event and Interrupt) for input line

#define EXTI_FTSR_DIS			0 //	0: Falling trigger disabled (for Event and Interrupt) for input line
#define EXTI_FTSR_EN			1 //	1: Falling trigger enabled (for Event and Interrupt) for input line.

#define EXTI_SWIER_DIS			0 //	Software interrupt event register
#define EXTI_SWIER_EN			1 //

#define EXTI_PR_DIS				0 //	0: No trigger request occurred
#define EXTI_PR_EN				1 //	1: selected trigger request occurred

#define EXTI_LINE_0				0
#define EXTI_LINE_1				1
#define EXTI_LINE_2				2

#define EXTI_LINE_13			13

//#define EXTI_PR_EN(X)				do{((*(X->EXTI_PR)) = 0); ((*(X->EXTI_PR)) = 1);} while(0) //	1: selected trigger request occurred
//#define EXTI_PR_EN(X)				do{(*(NVIC_EXTI_Reg_t*)X->EXTI_PR) = 0} while(0) //	1: selected trigger request occurred

//#define RCC_GPIOA_RST() 					do{(RCC_BASE_REG->RCC_AHB1RSTR |= (1 << 0)); (RCC_BASE_REG->RCC_AHB1RSTR &= ~(1 << 0));} while(0)

// ARM M4 Configure
#define NVIC_ICTC_REG			0xE000E004		// Interrupt Controller Type Register
#define NVIC_ISE_REG			0xE000E100		// Interrupt Set Enable Register
#define NVIC_ICE_REG			0xE000E180		// Interrupt Clear Enable Register
#define NVIC_ISP_REG			0xE000E200		// Interrupt Set Pending Register
#define NVIC_ICP_REG			0xE000E280		// Interrupt Clear Pending Register
#define NVIC_IAB_REG			0xE000E300		// Interrupt Active Bit Register
#define NVIC_IP_REG				0xE000E400		// Interrupt Priority Register

#define NVIC_ICSR_REG			0xE000ED04     	// Interrupt Control and State Register
#define NVIC_VTOR_REG			0xE000ED08		// Vector Table Offset Register
#define NVIC_AIRCR_REG			0xE000ED0C		// Application Interrupt and Reset Control Register
#define NVIC_SCR_REG			0xE000ED10		// System Control Register
#define NVIC_CCR_REG			0xE000ED14		// Configuration and Control Register.

void IRQ_Config(NVIC_Config_t nvic_config , uint8_t line);

#endif /* INC_STM32F446XX_INTERRUPT_H_ */
