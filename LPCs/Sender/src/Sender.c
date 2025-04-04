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
		uint32_t current = LPC_TIM0->PC;

		rcwl_trigger(sat1);

		rcwl_wait(sat1);

		float distance_sat1 = (0.0343 * sat1->echo_duration / UNIT_TICKS) / 2;

		printf("SAT1: %0.2fcm\n", distance_sat1);

		uint32_t el = LPC_TIM0->PC - current;

		delay_ms(500 - el);
	}

    return 0;
}
