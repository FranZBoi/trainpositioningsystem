/*
 * Example_RCWL-1601.c
 *
 *  Created on: Feb 22, 2025
 *      Author: Tom Andrivet
 */
#ifdef __USE_CMSIS
#include "LPC17xx.h"
#endif
#include <stdio.h>

#define TICKS_IN_MS (SystemCoreClock/1000/4)
#define TICKS_IN_US (SystemCoreClock/1000000/4)

#define UNIT_TICKS TICKS_IN_US


void delayUS(uint32_t wait) {
    uint32_t target = LPC_TIM0->TC + wait * UNIT_TICKS;

    while ((int32_t)(LPC_TIM0->TC - target) < 0) { ; }
}

void delayMS(uint32_t wait) {
	delayUS(wait * 1000);
}

int main_rcwl(void) {

	// Enable Timer0
	LPC_TIM0->TC = 0;
	LPC_TIM0->TCR = 1;

	const uint32_t ECHO = (1 << 3);
	const uint32_t TRIGGER = (1 << 2);

	// Set P0.2(ECHO) as input
	LPC_GPIO0->FIODIR &= ~ECHO;

	// Set P0.3(TRIG) as output
	LPC_GPIO0->FIODIR |= TRIGGER;

	// Set P0.3 LOW initially
	LPC_GPIO0->FIOCLR |= TRIGGER;

	while(1)
	{
		// Output 10us HIGH on TRIG pin
		LPC_GPIO0->FIOPIN |= TRIGGER;
		delayUS(10);
		LPC_GPIO0->FIOCLR |= TRIGGER;

		// Wait for a HIGH on ECHO pin
		while(!(LPC_GPIO0->FIOPIN & ECHO)) { ; };

		// Start counting
		uint32_t base_count = LPC_TIM0->TC;

		// Wait for a LOW on ECHO pin
		while(LPC_GPIO0->FIOPIN & ECHO) { ; };

		uint32_t echoTime = LPC_TIM0->TC - base_count;

		// Find the distance
		// 0.0343 cm/us = Speed of the sound in air
		float distance = (0.0343 * echoTime / UNIT_TICKS) / 2;

		printf("Distance = %0.2fcm\n", distance);

		delayMS(1000);
	}

    return 0;
}
