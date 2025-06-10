#include <stdio.h>
#include <stdbool.h>
#include <math.h>
#include <stdlib.h>
#include <string.h>
#include "trilateration.h"
#include "time.h"
#include "RCWL.h"
#include "canopen.h"
#include "callback.h"

#define SAT_QUANTITY 6 // Nombre de satellites dans la constellation

// Définitions pour le buffer circulaire FIFO
#define FIFO_SIZE 10

#define SPEED_OF_SOUND 0.0343 // en cm/us

#define REFRESH_HZ 2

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

rcwl_instance *satellites[SAT_QUANTITY];
Point sat_positions[SAT_QUANTITY];

void timer_callback(uint32_t flag, void *data, uint32_t data_len) {
	for (int i = 0; i < SAT_QUANTITY; i++) {
		rcwl_reset(satellites[i]);
	}

	rcwl_trigger_on(satellites[0]); // sat1
	delay_us(10);
	rcwl_trigger_off(satellites[0]);

	bool status[SAT_QUANTITY] = {0};
	bool any_timeout = false;
	// Compter le nombre de valeurs valides
	int valid_count = 0;

	for (int i = 0; i < SAT_QUANTITY; i++) {
		status[i] = rcwl_wait(satellites[i]);
		if (status[i]) {
			valid_count++;
		} else {
			any_timeout = true;
		}
	}
/*
	if (any_timeout) {
		printf("Warn: Sat waits timeout");
		for (int i = 0; i < SAT_QUANTITY; i++) {
			printf(" | SAT%d: %d (%d)", i + 1, status[i], satellites[i]->echo_duration);
		}
		printf("\n");
	}
*/
	if (valid_count >= 3) {

		float distances[SAT_QUANTITY];

		// Calcul des distances pour les valeurs valides
		for (int i = 0; i < SAT_QUANTITY; i++) {
			if (status[i]) {
				float time_us = satellites[i]->echo_duration; // en us
				distances[i] = time_us * SPEED_OF_SOUND;
			} else {
				distances[i] = -1; // Marquer comme invalide
			}
		}

		// Trouver les 3 premiers satellites avec des valeurs valides
		int valid_indices[3];
		int found = 0;
		for (int i = 0; i < SAT_QUANTITY && found < 3; i++) {
			if (status[i]) {
				valid_indices[found] = i;
				found++;
			}
		}

		Point T;

		trilateration_2d(sat_positions[valid_indices[0]],
					   sat_positions[valid_indices[1]],
					   sat_positions[valid_indices[2]],
					   distances[valid_indices[0]],
					   distances[valid_indices[1]],
					   distances[valid_indices[2]], &T);

		point_can_t can_point;
		can_point.x = (int16_t)T.x * 100;
		can_point.y = (int16_t)T.y * 100;

		printf("====== Valeurs ======\n");
		printf("RAW   ::");
		for (int i = 0; i < SAT_QUANTITY; i++) {
			if (status[i]) {
				printf(" SAT%d: %d |", i + 1, satellites[i]->echo_duration);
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

		printf("Satellites used: SAT%d, SAT%d, SAT%d\n",
			   valid_indices[0] + 1, valid_indices[1] + 1, valid_indices[2] + 1);

		printf("Position TDOA: (%.2f, %.2f) cm\n", can_point.x / 100.0f, can_point.y / 100.0f);
		printf("================================\n");

		//canopen_send_pdo(NODE_ID, sizeof(point_can_t), (uint8_t *)&can_point);
	} else {
		printf("Error: Not enough sats\n");
	}

	callback_ack(TIMER0_MR0_CALLBACK);
}

int main(void) {

    time_init();

    //can_config(LPC_CAN2, 250000);
	//canopen_init(LPC_CAN2);

    satellites[0] = rcwl_init(27, 28);
    sat_positions[0] = (Point){40, 13.5};

    satellites[1] = rcwl_init(21, 0);
    sat_positions[1] = (Point){7, 75};

    satellites[2] = rcwl_init(22, 0);
    sat_positions[2] = (Point){76, 70};

    satellites[3] = rcwl_init(3, 0);
    sat_positions[3] = (Point){110, 134};

    satellites[4] = rcwl_init(26, 0);
    sat_positions[4] = (Point){141, 75};

    satellites[5] = rcwl_init(2, 0);
    sat_positions[5] = (Point){113, 12};

    callback_register(TIMER0_MR0_CALLBACK, timer_callback);

    timer_reset(LPC_TIM0);
    timer_init_mr0(LPC_TIM0, REFRESH_HZ);
    NVIC_EnableIRQ(TIMER0_IRQn);

    while(1) {
    	callback_manage();
    }
    return 0;
}
