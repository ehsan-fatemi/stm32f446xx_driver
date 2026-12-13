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

#define __vo			volatile


#define Disable			0
#define Enable			1
#define Reset			Disable
#define Set				Enable
#define GPIO_PIN_SET	Set
#define GPIO_PIN_RESET	Reset

// Enable SYSCFGE Clock


#define SYSCFGE_ClOCK_ENABLE		(RCC_BASE_REG->RCC_APB2ENR |= (1 << 14))


//************************
// SPI Bit Position Macros
//************************
#define SPI_CR1_CPHA				0
#define SPI_CR1_CPOL				1
#define SPI_CR1_MSTR				2
#define SPI_CR1_BR					3
#define SPI_CR1_SPE					6
#define SPI_CR1_LSBFIRST			7
#define SPI_CR1_SSI					8
#define SPI_CR1_SSM					9
#define SPI_CR1_RXONLY				10
#define SPI_CR1_DFF					11
#define SPI_CR1_CRCNEXT				12
#define SPI_CR1_CRCEN				13
#define SPI_CR1_BIDIOE				14
#define SPI_CR1_BIDIMODE			15

#define SPI_CR2_RXDMAEN				0
#define SPI_CR2_TXDMAEN				1
#define SPI_CR2_SSOE				2
#define SPI_CR2_RES					3
#define SPI_CR2_FRF					4
#define SPI_CR2_ERRIE				5
#define SPI_CR2_RXNEIE				6
#define SPI_CR2_TXEIE				7

#define SPI_SR_RXNE					0
#define SPI_SR_TXE					1
#define SPI_SR_CHSIDE				2
#define SPI_SR_UDR					3
#define SPI_SR_CRCERR				4
#define SPI_SR_MODF					5
#define SPI_SR_OVR					6
#define SPI_SR_BSY					7
#define SPI_SR_FRE					8

/*
 * SPI Flag Status
 */
#define SPI_FLAG_RXNE				(Enable << SPI_SR_RXNE)
#define SPI_FLAG_TXE				(Enable << SPI_SR_TXE)
#define SPI_FLAG_CHSIDE				(Enable << SPI_SR_CHSIDE)
#define SPI_FLAG_UDR				(Enable << SPI_SR_UDR)
#define SPI_FLAG_CRCERR				(Enable << SPI_SR_CRCERR)
#define SPI_FLAG_MODF				(Enable << SPI_SR_MODF)
#define SPI_FLAG_OVR				(Enable << SPI_SR_OVR)
#define SPI_FLAG_BSY				(Enable << SPI_SR_BSY)
#define SPI_FLAG_FRE				(Enable << SPI_SR_FRE)



/*
 * FLAG STATUS
 */
#define FLAG_RESET					0
#define FLAG_SET					1




#endif /* INC_STM32F446XX_H_ */
