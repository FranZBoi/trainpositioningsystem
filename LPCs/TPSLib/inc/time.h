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

#define UNIT_TICKS_SYSTEM (TICKS_IN_US*4)

// Initialize SysTick and Timer0
void time_init(void);

// Retrieve current time in us
uint32_t time_current();

// Delay execution for specified us
void delay_us(uint32_t wait);

// Delay execution for specified ms
void delay_ms(uint32_t wait);

// Get current value of Timer0 in ticks
uint32_t timer0_current();

// Reset Timer0 to zero
void timer0_reset();

#endif /* TIME_H_ */
