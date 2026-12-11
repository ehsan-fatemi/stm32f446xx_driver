/*
 * stm32f446xx_gpio_driver.h
 *
 *  Created on: Nov 30, 2026
 *      Author: efatemi
 */

#ifndef INC_STM32F446XX_GPIO_DRIVER_H_
#define INC_STM32F446XX_GPIO_DRIVER_H_
#include <stdint.h>
#include "stm32f446xx.h"

typedef struct
{
	uint32_t RCC_CR;
	uint32_t RCC_PLLCFGR;
	uint32_t RCC_CFGR;
	uint32_t RCC_CIR;
	uint32_t RCC_AHB1RSTR;
	uint32_t RCC_AHB2RSTR;
	uint32_t RCC_AHB3RSTR;
	uint32_t RESERVED_1;
	uint32_t RCC_APB1RSTR;
	uint32_t RCC_APB2RSTR;
	uint32_t RESERVED_2;
	uint32_t RESERVED_3;
	uint32_t RCC_AHB1ENR;
	uint32_t RCC_AHB2ENR;
	uint32_t RCC_AHB3ENR;
	uint32_t RESERVED_4;
	uint32_t RCC_APB1ENR;
	uint32_t RCC_APB2ENR;
	uint32_t RESERVED_5;
	uint32_t RESERVED_6;
	uint32_t RCC_AHB1LPENR;
	uint32_t RCC_AHB2LPENR;
	uint32_t RCC_AHB3LPENR;
	uint32_t RESERVED_7;
	uint32_t RCC_APB1LPENR;
	uint32_t RCC_APB2LPENR;
	uint32_t RESERVED_8;
	uint32_t RESERVED_9;
	uint32_t RCC_BDCR;
	uint32_t RCC_CSR;
	uint32_t RESERVED_10;
	uint32_t RESERVED_11;
	uint32_t RCC_SSCGR;
	uint32_t RCC_PLLI2SCFGR;
	uint32_t RCC_PLLSAICFGR;
	uint32_t RCC_DCKCFGR;
	uint32_t CKGATENR;
	uint32_t DCKCFGR2;

}RCC_REG_t;

typedef struct
{
	uint8_t GPIO_PIN_NUMBER;
	uint8_t	GPIO_MODE;
	uint8_t GPIO_OTYPE;
	uint8_t GPIO_SPEED;
	uint8_t GPIO_PUPD;
	uint8_t GPIO_IDR;
//	uint8_t GPIO_ODR;
	uint16_t GPIO_AFR;

}GPIO_Def_t;


typedef struct
{
	uint32_t GPIOx_MODER;
	uint32_t GPIOx_OTYPER;
	uint32_t GPIOx_OSPEEDR;
	uint32_t GPIOx_PUPDR;
	uint32_t GPIOx_IDR;
	uint32_t GPIOx_ODR;
	uint32_t GPIOx_BSRR;
	uint32_t GPIOx_LCKR;
	uint32_t GPIOx_AFRL;
	uint32_t GPIOx_AFRH;

}GPIO_REG_t;

typedef struct
{
	GPIO_REG_t * pGPIO;
	GPIO_Def_t PIN_DEF_REG;

}GPIO_HANLDLE_t;

// GPIO Registers Base Address
#define GPIOA				((GPIO_REG_t*)(0x40020000U))
#define GPIOB				((GPIO_REG_t*)(0x40020400U))
#define GPIOC				((GPIO_REG_t*)(0x40020800U))
#define GPIOD				((GPIO_REG_t*)(0x40020C00U))

// Peripheral Clock Register Base Address
#define RCC_BASE_REG		((RCC_REG_t*)(0x40023800U))


// To Enable the Clock Peripherals
#define	RCC_GPIOA_ENABLE()			(RCC_BASE_REG->RCC_AHB1ENR |= (1 << 0))
#define RCC_GPIOA_DISABLE()			(RCC_BASE_REG->RCC_AHB1ENR &= ~(1 << 0))

#define	RCC_GPIOB_ENABLE()			(RCC_BASE_REG->RCC_AHB1ENR |= (1 << 1))
#define RCC_GPIOB_DISABLE()			(RCC_BASE_REG->RCC_AHB1ENR &= ~(1 << 1))

#define	RCC_GPIOC_ENABLE()			(RCC_BASE_REG->RCC_AHB1ENR |= (1 << 2))
#define RCC_GPIOC_DISABLE()			(RCC_BASE_REG->RCC_AHB1ENR &= ~(1 << 2))

#define	RCC_GPIOD_ENABLE()			(RCC_BASE_REG->RCC_AHB1ENR |= (1 << 3))
#define RCC_GPIOD_DISABLE()			(RCC_BASE_REG->RCC_AHB1ENR &= ~(1 << 3))


// GPIO Pin Numbers
#define GPIO_PIN_0			0
#define GPIO_PIN_1			1
#define GPIO_PIN_2			2
#define GPIO_PIN_3			3
#define GPIO_PIN_4			4
#define GPIO_PIN_5			5
#define GPIO_PIN_6			6
#define GPIO_PIN_7			7
#define GPIO_PIN_8			8
#define GPIO_PIN_9			9
#define GPIO_PIN_10			10
#define GPIO_PIN_11			11
#define GPIO_PIN_12			12
#define GPIO_PIN_13			13
#define GPIO_PIN_14			14
#define GPIO_PIN_15			15


// GPIO Mode types
#define GPIOx_MODER_INPUT			0 // 00: Input (reset state)
#define GPIOx_MODER_OUTPUT			1 // 01: General purpose output mode
#define GPIOx_MODER_ALTFUNC			2 // 10: Alternate function mode
#define GPIOx_MODER_ANALOG			3 // 11: Analog mode
#define GPIOx_MODER_IT_RT			4 // : Rising trigger Interrupt
#define GPIOx_MODER_IT_FT			5 // : Falling trigger Interrupt
#define GPIOx_MODER_IT_RFT			6 //   Rising/Falling trigger Interrupt

// GPIO Output Types
#define GPIOx_OTYPER_PP				0 // 0: Output push-pull (reset state)
#define GPIOx_OTYPER_OD				1 // 1: Output open-drain

// GPIO Output Speed
#define GPIOx_OSPEEDR_LOW			0 // 0: Low speed
#define GPIOx_OSPEEDR_MED			1 // 01: Medium speed
#define GPIOx_OSPEEDR_HIGH			2 // 10: Fast speed
#define GPIOx_OSPEEDR_V_HIGH		3 // 11: High speed

// GPIO pull-up/pull-down
#define GPIOx_PUPDR_NO_PUPD			0 // 00: No pull-up, pull-down
#define GPIOx_PUPDR_PU				1 // 01: Pull-up
#define GPIOx_PUPDR_PD				2 // 10: Pull-down


// GPIO Alternative Function
#define GPIOx_AFR_AF0					0 //0000: AF0
#define GPIOx_AFR_AF1					1 //0001: AF1
#define GPIOx_AFR_AF2					2 //0010: AF2
#define GPIOx_AFR_AF3					3 //0011: AF3
#define GPIOx_AFR_AF4					4 //0100: AF4
#define GPIOx_AFR_AF5					4 //0101: AF5
//0110: AF6
//0111: AF7
//1000: AF8
//1001: AF9
//1010: AF10
//1011: AF11
//1100: AF12
//1101: AF13
//1110: AF14
//1111: AF15

// Reset The peripheral
#define RCC_GPIOA_RST() 					do{(RCC_BASE_REG->RCC_AHB1RSTR |= (1 << 0)); (RCC_BASE_REG->RCC_AHB1RSTR &= ~(1 << 0));} while(0)
#define RCC_GPIOB_RST() 					(RCC_BASE_REG->RCC_AHB1RSTR |= (1 << 1))
#define RCC_GPIOC_RST() 					(RCC_BASE_REG->RCC_AHB1RSTR |= (1 << 2))
#define RCC_GPIOD_RST()      				(RCC_BASE_REG->RCC_AHB1RSTR |= (1 << 3))

/**************************************
 * 		APIs supported by this driver
 **************************************
*/

/*
 * Enabling/Disabling Peripheral Clock
 */
void RCC_peripheral_EnDis(GPIO_REG_t * pGPIO , uint8_t EnDis);

/*
 * GPIO init/de-init
 */
void GPIO_Init(GPIO_HANLDLE_t *gpio_handler , uint8_t pin_number);
void GPIO_DeInit(GPIO_HANLDLE_t *gpio_handler);

/*
 * GPIO Read/Write/Toggle Control
 */
void GPIO_WriteToOutputPin(GPIO_REG_t * pGPIO , uint8_t pin_number , uint8_t SetReset);
void GPIO_WriteToOutputPort(GPIO_REG_t * pGPIO , uint16_t SetReset);
void GPIO_ToggleOutput(GPIO_REG_t * pGPIO , uint8_t pin_number);

uint8_t GPIO_ReadFromInputPin(GPIO_REG_t * pGPIO , uint8_t pin_number);
uint16_t GPIO_ReadFromInputPort(GPIO_REG_t * pGPIO);

/*
 * GPIO Interupt Control; IRQ config and ISR handling
 */
void GPIO_IRQConfig();
void GPIO_IRQHandling();

#endif /* INC_STM32F446XX_GPIO_DRIVER_H_ */
