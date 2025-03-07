/*
 * Example_RCWL-1601-v2.c
 *
 *  Created on: Feb 28, 2025
 *      Author: Tom Andrivet
 */
#ifdef __USE_CMSIS
#include "LPC17xx.h"
#endif
#include <stdio.h>
#include "time.h"
#include "RCWL.h"

int main_rcwl_v2(void) {

	timer0_init();

	rcwl_instance *sat1 = rcwl_init(3, 2);
	rcwl_instance *sat2 = rcwl_init(21, 22);
	rcwl_instance *sat3 = rcwl_init(27, 28);

	while(1)
	{
		rcwl_trigger(sat1);
		rcwl_trigger(sat2);
		rcwl_trigger(sat3);

		// Wait for echo mesure
		rcwl_wait(sat1);
		rcwl_wait(sat2);
		rcwl_wait(sat3);

		// Find the distance
		// 0.0343 cm/us = Speed of the sound in air
		float distance_sat1 = (0.0343 * sat1->echo_duration / UNIT_TICKS) / 2;
		float distance_sat2 = (0.0343 * sat2->echo_duration / UNIT_TICKS) / 2;
		float distance_sat3 = (0.0343 * sat2->echo_duration / UNIT_TICKS) / 2;

		printf("SAT1: %0.2fcm | SAT2: %0.2fcm | SAT3: %0.2fcm\n", distance_sat1, distance_sat2, distance_sat3);

		delay_ms(1000);
	}

    return 0;
}
