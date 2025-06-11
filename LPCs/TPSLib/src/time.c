
/*
 * time.c
 *
 *  Created on: Feb 28, 2025
 *      Author: tomandrivet
 */
#include "LPC17xx.h"
#include <time.h>
#include <callback.h>

static volatile uint32_t systick_counter = 0;

void SysTick_Handler() {
	systick_counter += 10;
}

uint32_t time_current() {
	return systick_counter;
}

void check_timer_irq(LPC_TIM_TypeDef *time, uint32_t mr, callback_type type) {
	uint32_t ir = time->IR;

	uint32_t mr_val = (ir >> mr) & 1;
	if (mr_val) {
		// Clear interrupt. Page 493, Section 21.6.1
		time->IR = 0x1;

		callback_trigger(type, 1, 0, 0);
	}
}

void TIMER0_IRQHandler(void) {
	check_timer_irq(LPC_TIM0, 0, TIMER0_MR0_CALLBACK);
}

void TIMER1_IRQHandler(void) {
	check_timer_irq(LPC_TIM1, 0, TIMER1_MR0_CALLBACK);
}

uint32_t timer_current(LPC_TIM_TypeDef *time) {
	return time->TC;
}

void timer_reset(LPC_TIM_TypeDef *time) {
	time->TC = 0;
}

void timer_init_mr0(LPC_TIM_TypeDef *time, float hz) {
	LPC_SC->PCLKSEL0 &= ~(0x00 << 2);
	time->TC = 0;
	time->TCR = 1;
	time->MCR = 0b11;
	timer_set_mr0(time, hz);
}

void timer_set_mr0(LPC_TIM_TypeDef *time, float hz) {
	time->MR0 = (uint32_t)(SystemCoreClock / 4.0f / hz) - 1;
}

void time_init(void) {
	/*
	 * UNIT_TICKS is for timers like timer0, it's divided by 4 by default
	 * So we multiply by 4 to restore initial timing
	 */
	SysTick_Config(10 * UNIT_TICKS * 4);
}

void delay_us(uint32_t wait) {
    uint32_t target = systick_counter + wait;

    while ((int32_t)(systick_counter - target) < 0) { /*__WFI()*/; }
}

void delay_ms(uint32_t wait) {
    delay_us(wait * 1000);
}
