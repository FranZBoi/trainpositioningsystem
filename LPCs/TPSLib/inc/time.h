/*
 * time.h
 *
 *  Created on: Feb 28, 2025
 *      Author: tomandrivet
 */

#ifndef TIME_H_
#define TIME_H_

#include "LPC17xx.h"
#include <stdint.h>

// Number of ticks in one millisecond
#define TICKS_IN_MS (SystemCoreClock/1000/4)

// Number of ticks in one microsecond
#define TICKS_IN_US (SystemCoreClock/1000000/4)

#define UNIT_TICKS TICKS_IN_US

// Initialize SysTick and Timer0
void time_init(void);

// Retrieve current time in us
uint32_t time_current();

// Delay execution for specified us
void delay_us(uint32_t wait);

// Delay execution for specified ms
void delay_ms(uint32_t wait);

// Get current value of Timer in ticks
uint32_t timer_current(LPC_TIM_TypeDef *time);

// Reset Timer to zero
void timer_reset(LPC_TIM_TypeDef *time);

void timer_init_mr0(LPC_TIM_TypeDef *time, float hz);

void timer_set_mr0(LPC_TIM_TypeDef *time, float hz);

#endif /* TIME_H_ */
