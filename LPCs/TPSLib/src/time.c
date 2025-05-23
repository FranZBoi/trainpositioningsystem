
/*
 * time.c
 *
 *  Created on: Feb 28, 2025
 *      Author: tomandrivet
 */
#include "LPC17xx.h"
#include <time.h>

static volatile uint32_t systick_counter = 0;

void SysTick_Handler() {
	systick_counter += RESOLUTION;
}

uint32_t time_current() {
	return systick_counter;
}

uint32_t timer0_current() {
	return LPC_TIM0->TC;
}

void timer0_reset() {
	LPC_TIM0->TC = 0;
}

void time_init(void) {
	/*
	 * UNIT_TICKS is for timers like timer0, it's divided by 4 by default
	 * So we multiply by 4 to restore initial timing
	 */
	SysTick_Config(RESOLUTION * UNIT_TICKS * 4);
/*
	LPC_TIM0->TC = 0;
	LPC_TIM0->TCR = 1;
	*/
}

void delay_us(uint32_t wait) {
    uint32_t target = systick_counter + wait;

    while ((int32_t)(systick_counter - target) < 0) { __WFI(); }
}

void delay_ms(uint32_t wait) {
    delay_us(wait * 1000);
}
