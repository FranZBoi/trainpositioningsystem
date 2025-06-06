#ifdef __USE_CMSIS
#include "LPC17xx.h"
#endif

#include <cr_section_macros.h>
#include <stdio.h>
#include <time.h>
#include <RCWL.h>

int main(void) {

	time_init();

	rcwl_instance *sat1 = rcwl_init(27, 28);


	LPC_GPIO0->FIODIR &= ~(1 << 22);
	LPC_GPIOINT->IO0IntEnR |= 1 << 22;

	while (1) {
		while(!getflag());
		setflag(0);

		rcwl_trigger_on(sat1);

		delay_us(10);

		rcwl_trigger_off(sat1);

		uint32_t old = time_current();

        rcwl_wait(sat1);

        sat1->echo_duration = (sat1->echo_end - sat1->echo_start);

		float dist1 = sat1->echo_duration * 0.0343;

		printf("SAT1: %0.2fcm\n", dist1);
/*
		uint32_t derive = (time_current() - old) / 1000;

		delay_ms(100 - derive);*/
	}

    return 0;
}
