#ifdef __USE_CMSIS
#include "LPC17xx.h"
#endif

#include <cr_section_macros.h>

#include <stdio.h>
#include <stdbool.h>
#include <math.h>
#include "trilateration.h"
#include "time.h"
#include "RCWL.h"

int main(void) {

	time_init();

	rcwl_instance *sat1 = rcwl_init(3, 2);
	rcwl_instance *sat2 = rcwl_init(22, 21);
	rcwl_instance *sat3 = rcwl_init(28, 27);
	rcwl_instance *satTerm = rcwl_init(9, 8);

    Point S1 = {4, 3};
    Point S2 = {19, 6.4};
    Point S3 = {7.2, 16};

    bool getted = false;

	while(1)
	{
		getted = false;

		rcwl_trigger_on(sat1);
		rcwl_trigger_on(sat2);
		rcwl_trigger_on(sat3);

		delay_us(10);

		rcwl_trigger_off(sat1);
		rcwl_trigger_off(sat2);
		rcwl_trigger_off(sat3);

		rcwl_trigger_on(satTerm);
		delay_us(10);
		rcwl_trigger_off(satTerm);

		// Wait for echo mesure
		rcwl_wait(sat1);
		rcwl_wait(sat2);
		rcwl_wait(sat3);


		sat1->echo_duration = (sat1->echo_end - sat1->echo_start);
		sat2->echo_duration = (sat2->echo_end - sat2->echo_start);
		sat3->echo_duration = (sat3->echo_end - sat3->echo_start);

		float val_sat1 = sat1->echo_duration / UNIT_TICKS;
		float val_sat2 = sat2->echo_duration / UNIT_TICKS;
		float val_sat3 = sat3->echo_duration / UNIT_TICKS;

		printf("----\n");
		printf("RAW   :: SAT1: %u | SAT2: %u | SAT3: %u\n", sat1->echo_duration, sat2->echo_duration, sat3->echo_duration);

	    float min = val_sat1;
	    if (val_sat2 < min) min = val_sat2;
	    if (val_sat3 < min) min = val_sat3;

	    float delta1 = val_sat1 - min;
	    float delta2 = val_sat2 - min;
	    float delta3 = val_sat3 - min;

		if (val_sat1 < 40000 && val_sat2 < 40000 && val_sat3 < 40000) {

			getted = true;

			printf("TIME  :: SAT1: %0.2f | SAT2: %0.2f | SAT3: %0.2f\n", val_sat1, val_sat2, val_sat3);

			printf("Delta :: SAT1: %0.2f | SAT2: %0.2f | SAT3: %0.2f\n", delta1, delta2, delta3);

			Point T = find_intersection(&S1, &S2, &S3, delta1, delta2, delta3);

			//printf("Inter: %.2f %.2f\n", T.x, T.y);

			double d1 = distance(&T, &S1);
			double d2 = distance(&T, &S2);
			double d3 = distance(&T, &S3);

			//printf("Dist:: SAT1: %.4f | SAT2: %.4f | SAT3: %.4f\n", d1, d2, d3);
		}

		if (getted) {
			delay_ms(500);
		} else {
			delay_ms(100);
		}
	}

    return 0;
}

