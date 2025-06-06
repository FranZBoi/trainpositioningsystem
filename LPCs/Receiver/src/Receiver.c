#include <stdio.h>
#include <stdbool.h>
#include <math.h>
#include <stdlib.h>
#include <string.h>
#include "trilateration.h"
#include "time.h"
#include "RCWL.h"
#include "canopen.h"

#define SAT_QUANTITY 3 // Nombre de satellites dans la constellation

// Définitions pour le buffer circulaire FIFO
#define FIFO_SIZE 10

#define VAL_MAX 40000

#define SPEED_OF_SOUND 0.0343 // en cm/us

#define NODE_ID 0x42

typedef struct {
	int16_t x;
	int16_t y;
} point_can_t;

typedef struct {
    float values[FIFO_SIZE];
    int head;
    int count;
    bool is_full;
} FifoBuffer;

// Initialisation du buffer FIFO
void fifo_init(FifoBuffer* buffer) {
    buffer->head = 0;
    buffer->count = 0;
    buffer->is_full = false;
    memset(buffer->values, 0.0f, sizeof(buffer->values));
}

// Ajout d'une valeur dans le buffer FIFO
void fifo_add(FifoBuffer* buffer, float value) {
    buffer->values[buffer->head] = value;
    buffer->head = (buffer->head + 1) % FIFO_SIZE;

    if (buffer->count < FIFO_SIZE) {
        buffer->count++;
    }

    if (buffer->count == FIFO_SIZE) {
        buffer->is_full = true;
    }
}

// Fonction de comparaison pour qsort
int compare_floats(const void* a, const void* b) {
    float fa = *(const float*)a;
    float fb = *(const float*)b;
    return (fa > fb) - (fa < fb);
}

// Calcul de la médiane des valeurs dans le buffer FIFO
float fifo_median(FifoBuffer* buffer) {
    if (buffer->count == 0) return 0.0f;

    // Copie du buffer pour le tri
    float sorted[FIFO_SIZE];
    memcpy(sorted, buffer->values, buffer->count * sizeof(float));

    // Tri du tableau copié
    qsort(sorted, buffer->count, sizeof(float), compare_floats);

    // Calcul de la médiane
    if (buffer->count % 2 == 0) {
        // Nombre pair d'éléments
        return (sorted[buffer->count/2 - 1] + sorted[buffer->count/2]) / 2.0f;
    } else {
        // Nombre impair d'éléments
        return sorted[buffer->count/2];
    }
}

int main(void) {

    time_init();

    can_config(LPC_CAN2, 250000);
	canopen_init(LPC_CAN2);

//    rcwl_instance *sat1 = rcwl_init(27, 28);
//    rcwl_instance *sat2 = rcwl_init(21, 0);
//    rcwl_instance *sat3 = rcwl_init(22, 0);

//    Point S1 = {54.5, 6};
//    Point S2 = {2, 23};
//    Point S3 = {57, 50};

	rcwl_instance *satellites[SAT_QUANTITY];
	Point sat_positions[SAT_QUANTITY];

    satellites[0] = rcwl_init(27, 28);
    sat_positions[0] = (Point){54.5, 6};

    satellites[1] = rcwl_init(21, 0);
    sat_positions[1] = (Point){2, 23};

    satellites[2] = rcwl_init(22, 0);
    sat_positions[2] = (Point){57, 50};

    while(1)
    {
    	for (int i; i < SAT_QUANTITY; i++) {
    		rcwl_reset(satellites[i]);
    	}
//        rcwl_reset(sat1);
//        rcwl_reset(sat2);
//        rcwl_reset(sat3);

        rcwl_trigger_on(satellites[0]); // sat1
        delay_us(10);
        rcwl_trigger_off(satellites[0]);

        // Wait for echo mesure
//        bool sat1_status = rcwl_wait(sat1);
//        bool sat2_status = rcwl_wait(sat2);
//        bool sat3_status = rcwl_wait(sat3);

//        if (sat1_status || sat2_status || sat3_status) {
//        	printf("Error: Sat waits timeout (SAT1: %d | SAT2: %d | SAT3: %d)\n", sat1_status, sat2_status, sat3_status);
//        	delay_ms(1000);
//        	continue;
//        }

        bool status[SAT_QUANTITY];
		bool any_timeout = false;

		for (int i = 0; i < SAT_QUANTITY; i++) {
			status[i] = rcwl_wait(satellites[i]);
			if (status[i]) {
				any_timeout = true;
			}
		}

		if (any_timeout) {
			printf("Error: Sat waits timeout");
			for (int i = 0; i < SAT_QUANTITY; i++) {
				printf(" | SAT%d: %d", i + 1, status[i]);
			}
			printf("\n");
			delay_ms(1000);
			continue;
		}

//        sat1->echo_duration = (sat1->echo_end - sat1->echo_start);
//        sat2->echo_duration = (sat2->echo_end - sat2->echo_start);
//        sat3->echo_duration = (sat3->echo_end - sat3->echo_start);
//
//        float val_sat1 = sat1->echo_duration;
//        float val_sat2 = sat2->echo_duration;
//        float val_sat3 = sat3->echo_duration;

        float echo_durations[SAT_QUANTITY];
        float distances[SAT_QUANTITY];

        for (int i = 0; i < SAT_QUANTITY; i++) {
            satellites[i]->echo_duration = (satellites[i]->echo_end - satellites[i]->echo_start);
            echo_durations[i] = satellites[i]->echo_duration;
        }

        // Compter le nombre de valeurs valides
        int valid_count = 0;
        for (int i = 0; i < SAT_QUANTITY; i++) {
            if (echo_durations[i] < VAL_MAX) {
                valid_count++;
            }
        }


        if (valid_count >= 3) {

//    		float time1 = sat1->echo_duration; // en us
//    		float time2 = sat2->echo_duration;
//    		float time3 = sat3->echo_duration;
//
//			float dist1 = time1 * SPEED_OF_SOUND;
//			float dist2 = time2 * SPEED_OF_SOUND;
//			float dist3 = time3 * SPEED_OF_SOUND;

        	// Calcul des distances pour les valeurs valides
			for (int i = 0; i < SAT_QUANTITY; i++) {
				if (echo_durations[i] < VAL_MAX) {
					float time_us = echo_durations[i]; // en us
					distances[i] = time_us * SPEED_OF_SOUND;
				} else {
					distances[i] = -1; // Marquer comme invalide
				}
			}

			// Trouver les 3 premiers satellites avec des valeurs valides
			int valid_indices[3];
			int found = 0;
			for (int i = 0; i < SAT_QUANTITY && found < 3; i++) {
				if (echo_durations[i] < VAL_MAX) {
					valid_indices[found] = i;
					found++;
				}
			}

			Point T;
//			trilateration_2d(S1, S2, S3, dist1, dist2, dist3, &T);

            trilateration_2d(sat_positions[valid_indices[0]],
                           sat_positions[valid_indices[1]],
                           sat_positions[valid_indices[2]],
                           distances[valid_indices[0]],
                           distances[valid_indices[1]],
                           distances[valid_indices[2]], &T);

			point_can_t can_point;
			can_point.x = (int16_t)T.x * 100;
			can_point.y = (int16_t)T.y * 100;

//			printf("====== Valeurs ======\n");
//			printf("RAW   :: SAT1: %0.2f | SAT2: %0.2f | SAT3: %0.2f\n", val_sat1, val_sat2, val_sat3);
//			printf("Dist  :: SAT1: %0.2f | SAT2: %0.2f | SAT3: %0.2f\n", dist1, dist2, dist3);
//			//printf("Delta :: SAT1: %0.2f | SAT2: %0.2f | SAT3: %0.2f\n", delta1, delta2, delta3);
//			printf("Position TDOA: (%.2f, %.2f) cm\n", can_point.x/100.0f, can_point.y/100.0f);
//			printf("================================\n");

			printf("====== Valeurs ======\n");
			printf("RAW   ::");
			for (int i = 0; i < SAT_QUANTITY; i++) {
				if (echo_durations[i] < VAL_MAX) {
					printf(" SAT%d: %0.2f |", i + 1, echo_durations[i]);
				} else {
					printf(" SAT%d: TIMEOUT |", i + 1);
				}
			}
			printf("\n");

			printf("Dist  ::");
			for (int i = 0; i < SAT_QUANTITY; i++) {
				if (distances[i] >= 0) {
					printf(" SAT%d: %0.2f |", i + 1, distances[i]);
				} else {
					printf(" SAT%d: --- |", i + 1);
				}
			}
			printf("\n");

			printf("Satellites utilisés: SAT%d, SAT%d, SAT%d\n",
				   valid_indices[0] + 1, valid_indices[1] + 1, valid_indices[2] + 1);

			printf("Position TDOA: (%.2f, %.2f) cm\n", can_point.x/100.0f, can_point.y/100.0f);
			printf("================================\n");

			canopen_send_pdo(NODE_ID, sizeof(point_can_t), (uint8_t *)&can_point);
        }

        delay_ms(500);
    }
    return 0;
}
