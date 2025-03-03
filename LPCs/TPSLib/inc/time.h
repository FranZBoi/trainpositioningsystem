/*
 * time.h
 *
 *  Created on: Feb 28, 2025
 *      Author: tomandrivet
 */

#ifndef TIME_H_
#define TIME_H_

#define TICKS_IN_MS (SystemCoreClock/1000/4)
#define TICKS_IN_US (SystemCoreClock/1000000/4)

#define UNIT_TICKS TICKS_IN_US

void time_init(void);

uint32_t time_current();

void delay_us(uint32_t wait);

void delay_ms(uint32_t wait);

uint32_t timer0_current();
void timer0_reset();

#endif /* TIME_H_ */
