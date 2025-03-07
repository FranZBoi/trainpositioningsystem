/*
 * time.c
 *
 *  Created on: Feb 28, 2025
 *      Author: tomandrivet
 */
#include "LPC17xx.h"
#include "time.h"

uint32_t timer0_current() {
	return LPC_TIM0->TC;
}

void timer0_reset() {
	LPC_TIM0->TC = 0;
}

void timer0_init(void) {
	LPC_TIM0->TC = 0;
	LPC_TIM0->TCR = 1;
}

void delay_us(uint32_t wait) {
    uint32_t target = timer0_current() + wait;

    while ((int32_t)(timer0_current() - target) < 0) { ; }
}

void delay_ms(uint32_t wait) {
    delay_us(wait * 1000);
}
