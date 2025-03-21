#ifdef __USE_CMSIS
#include "LPC17xx.h"
#endif

#include <cr_section_macros.h>
#include <stdio.h>
#include <time.h>
#include <RCWL.h>

int main(void) {

	time_init();

	rcwl_instance *sat1 = rcwl_init(3, 2);

	while (1) {
		rcwl_trigger(sat1);

		rcwl_wait(sat1);

		float distance_sat1 = (0.0343 * sat1->echo_duration / UNIT_TICKS) / 2;

		printf("SAT1: %0.2fcm\n", distance_sat1);

		delay_ms(1000);
	}

    return 0;
}
