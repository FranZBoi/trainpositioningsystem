#ifdef __USE_CMSIS
#include "LPC17xx.h"
#endif

#include <cr_section_macros.h>

#include <stdio.h>
#include <math.h>
#include "trilateration.h"
#include "time.h"
#include "RCWL.h"

int main(void) {
/*
    double table_length = 100, table_width = 100;	// Taille de la table
    double center_x = table_length / 2, center_y = table_width / 2;

    double side = 40; // Distance entre les satellites

    // Positions des satellites (S1, S2, S3)
    Point S1 = {center_x - side / 2, center_y - (sqrt(3) / 6) * side};
    Point S2 = {center_x + side / 2, center_y - (sqrt(3) / 6) * side};
    double height = (sqrt(3) / 2) * side;
    Point S3 = {center_x, center_y + height - (sqrt(3) / 6) * side};

    // Distances des satellites
    double r1 = 23;
    double r2 = 20;
	double r3 = 25;

    // Trouver l'intersection
    Point T = find_intersection(&S1, &S2, &S3, r1, r2, r3);

    // Calcul des distances entre T et chaque satellite
    double d1 = distance(&T, &S1);
    double d2 = distance(&T, &S2);
    double d3 = distance(&T, &S3);

    // Affichage des résultats
    printf("Intersection: (%.2f, %.2f)\n", T.x, T.y);
    printf("Distance T-S1: %.4f (rayon: %.2f)\n", d1, r1);
    printf("Distance T-S2: %.4f (rayon: %.2f)\n", d2, r2);
    printf("Distance T-S3: %.4f (rayon: %.2f)\n", d3, r3);

    while (1) { ; }
*/
	time_init();

	rcwl_instance *sat1 = rcwl_init(3, 2);
	rcwl_instance *sat2 = rcwl_init(21, 22);
	rcwl_instance *sat3 = rcwl_init(27, 28);

    double table_length = 100, table_width = 100;	// Taille de la table
    double center_x = table_length / 2, center_y = table_width / 2;

    double side = 18.5; // Distance entre les satellites

    // Positions des satellites (S1, S2, S3)
    Point S1 = {center_x - side / 2, center_y - (sqrt(3) / 6) * side};
    Point S2 = {center_x + side / 2, center_y - (sqrt(3) / 6) * side};
    double height = (sqrt(3) / 2) * side;
    Point S3 = {center_x, center_y + height - (sqrt(3) / 6) * side};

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

		printf("----\n");
		printf("RAW :: SAT1: %0.2fcm | SAT2: %0.2fcm | SAT3: %0.2fcm\n", distance_sat1, distance_sat2, distance_sat3);

		if (distance_sat1 < 400 && distance_sat2 < 400 && distance_sat3 < 400) {

		    double r1 = distance_sat1;
		    double r2 = distance_sat2;
			double r3 = distance_sat3;

			Point T = find_intersection(&S1, &S2, &S3, r1, r2, r3);

			double d1 = distance(&T, &S1);
			double d2 = distance(&T, &S2);
			double d3 = distance(&T, &S3);

			printf("Dist:: SAT1: %.4f (%.2f) | SAT2: %.4f (%.2f) | SAT3: %.4f (%.2f)\n", d1, r1, d2, r2, d3, r3);
			printf("Inter: %.2f %.2f\n", T.x, T.y);
		}
		delay_ms(100);
	}

    return 0;
}

