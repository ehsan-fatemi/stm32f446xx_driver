/*
 * stm32f446xx_interrupt.h
 *
 *  Created on: 5 Dec 2026
 *      Author: ehsan
 */

#ifndef INC_STM32F446XX_INTERRUPT_H_
#define INC_STM32F446XX_INTERRUPT_H_
#include <stdint.h>
#include "../drivers/Inc/stm32f446xx.h"


#define __v			volatile

//#define APB2_0x40013800


typedef struct
{
	uint32_t EXTI_IMR;
	uint32_t EXTI_EMR;
	uint32_t EXTI_RTSR;
	uint32_t EXTI_FTSR;
	uint32_t EXTI_SWIER;
	uint32_t EXTI_PR;

}EXTI_DefReg_t;


typedef struct
{
	__v uint32_t SYSCFG_MEMRMP;
	__v uint32_t SYSCFG_PMC;
	__v uint32_t SYSCFG_EXTICR[4];
	__v uint32_t SYSCFG_CMPCR;
	__v uint32_t SYSCFG_CFGR;

}SYSCFGE_DefReg_t;

#define SYSCFGE_BASE_REG             (0x40013800)
#define SYSCFGE		           		 ((SYSCFGE_DefReg_t*)(SYSCFGE_BASE_REG))


#define EXTI_BASE_REG			(0x40013C00)
#define EXTI					((EXTI_DefReg_t*) (EXTI_BASE_REG))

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


#define EXTI_PORT_A				0 // 0000: PA[x] pin
#define EXTI_PORT_B				1 // 0001: PB[x] pin
#define EXTI_PORT_C				2 // 0010: PC[x] pin
#define EXTI_PORT_D				3 // 0011: PD[x] pin
#define EXTI_PORT_E				4 // 0100: PE[x] pin
#define EXTI_PORT_F				5 // 0101: PF[x] pin
#define EXTI_PORT_G				6 // 0110: PG[x] pin
#define EXTI_PORT_H				7 // 0111: PH[x] pin
#define EXTI_PORT_I				8 // 1000: PI[x] pin


#define EXTI_PORT(x)		   ((x == GPIOA) ? EXTI_PORT_A :\
								(x == GPIOB) ? EXTI_PORT_B :\
								(x == GPIOC) ? EXTI_PORT_C :\
								(x == GPIOD) ? EXTI_PORT_D :0)
//								(x == GPIOA) ? EXTI_PORT_A :/
//								(x == GPIOA) ? EXTI_PORT_A :/
//								(x == GPIOA) ? EXTI_PORT_A :/

// Vector Table Config
#define EXTI_Line0_interrupt		6
#define EXTI_Line1_interrupt		7
#define EXTI_Line2_interrupt		8
#define EXTI_Line3_interrupt		9
#define EXTI_Line4_interrupt		10
#define EXTI_Line9_5_interrupt		23
#define EXTI_Line10_15_interrupt	40



// ARM M4 Configure
#define NVIC_ICTC_REG			0xE000E004		// Interrupt Controller Type Register

// NVIC Interrupt Set Enable Register
#define NVIC_ISER_0				((__vo uint32_t*)(0xE000E100))		// Interrupt Set Enable Register
#define NVIC_ISER_1				((__vo uint32_t*)(0xE000E104))		// Interrupt Set Enable Register
#define NVIC_ISER_2				((__vo uint32_t*)(0xE000E108))		// Interrupt Set Enable Register
#define NVIC_ISER_3				((__vo uint32_t*)(0xE000E100))		// Interrupt Set Enable Register

// NVIC Interrupt Clear Enable Register
#define NVIC_ICER_0				((__vo uint32_t*)(0xE000E180))		//
#define NVIC_ICER_1				((__vo uint32_t*)(0xE000E184))		//
#define NVIC_ICER_2				((__vo uint32_t*)(0xE000E188))		//
#define NVIC_ICER_3				((__vo uint32_t*)(0xE000E18C))		//

// NVIC Interrupt Priority Register
#define NVIC_IPR				((__vo uint32_t*)(0xE000E400))

// ARM Cortex Mx Processor number of priority bits implemented in Proirity Register
#define NO_PR_BITS_IMPLEMENTED			4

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

#define NVIC_PR0				0
#define NVIC_PR15				15

/**************************************
 * 		APIs supported For Interrupt
 **************************************
*/

/*
 * Configuring the Interrupt
 */
void IRQ_Config(uint8_t IRQNumber , uint8_t EnDis);

/*
 * Setting the Interrupt Priority
 */
void IRQ_Priority(uint8_t IRQNumber, uint32_t IRQPriority );

/*
 * Interrupt Handling
 */
void IRQ_Handling(uint8_t pin_number);

#endif /* INC_STM32F446XX_INTERRUPT_H_ */
