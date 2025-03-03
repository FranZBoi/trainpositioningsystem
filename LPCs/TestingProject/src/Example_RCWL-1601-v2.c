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

	time_init();

	rcwl_instance *sat1 = rcwl_init(3, 2);
	//rcwl_instance *sat2 = rcwl_init(4, 5);

	while(1)
	{
		rcwl_trigger(sat1);
		//rcwl_trigger(sat2);

		// Wait for echo mesure
		rcwl_wait(sat1);
		//rcwl_wait(sat2);

		// Find the distance
		// 0.0343 cm/us = Speed of the sound in air
		float distance_sat1 = (0.0343 * sat1->echo_duration / UNIT_TICKS) / 2;
		//float distance_sat2 = (0.0343 * sat1->echo_duration / UNIT_TICKS) / 2;

		printf("Distance SAT1 = %0.2fcm\n", distance_sat1);
		//printf("Distance SAT2 = %0.2fcm\n", distance_sat2);

		delay_ms(1000);
	}

    return 0;
}
