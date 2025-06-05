#include <stdio.h>
#include <stdbool.h>
#include <math.h>
#include <stdlib.h>
#include <string.h>
#include "trilateration.h"
#include "time.h"
#include "RCWL.h"
#include "canopen.h"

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

    rcwl_instance *sat1 = rcwl_init(21, 28);
    rcwl_instance *sat2 = rcwl_init(22, 0);
    rcwl_instance *sat3 = rcwl_init(27, 0);

    Point S1 = {56, 25};
	Point S2 = {94, 76};
	Point S3 = {37, 79};

	uint8_t found = 0;
	uint8_t not_found_count = 0;

	LPC_GPIO0->FIODIR |= 1 << 3;

    while(1)
    {
        rcwl_reset(sat1);
        rcwl_reset(sat2);
        rcwl_reset(sat3);

    	LPC_GPIO0->FIOSET = 1 << 3;
        rcwl_trigger_on(sat1);

        delay_us(10);

        rcwl_trigger_off(sat1);

        uint32_t old = time_current();

        // Wait for echo mesure
        bool sat1_status = rcwl_wait(sat1);
        bool sat2_status = rcwl_wait(sat2);
        bool sat3_status = rcwl_wait(sat3);

        if (not_found_count >= 10) {
        	not_found_count = 0;
        	found = 0;
        }

        if (sat1_status || sat2_status || sat3_status) {
        	printf("Error: Sat waits timeout (SAT1: %d | SAT2: %d | SAT3: %d)\n", sat1_status, sat2_status, sat3_status);
        	not_found_count++;
        	delay_ms(1000);
        	continue;
        }

        found = 1;

        sat1->echo_duration = (sat1->echo_end - sat1->echo_start);
        sat2->echo_duration = (sat2->echo_end - sat2->echo_start);
        sat3->echo_duration = (sat3->echo_end - sat3->echo_start);

        float val_sat1 = sat1->echo_duration;
        float val_sat2 = sat2->echo_duration;
        float val_sat3 = sat3->echo_duration;

        if (val_sat1 < VAL_MAX && val_sat2 < VAL_MAX && val_sat3 < VAL_MAX) {

    		float time1 = sat1->echo_duration; // en us
    		float time2 = sat2->echo_duration;
    		float time3 = sat3->echo_duration;

			float dist1 = time1 * SPEED_OF_SOUND;
			float dist2 = time2 * SPEED_OF_SOUND;
			float dist3 = time3 * SPEED_OF_SOUND;

			Point T;
			trilateration_2d(S1, S2, S3, dist1, dist2, dist3, &T);

			point_can_t can_point;
			can_point.x = (int16_t)T.x * 100;
			can_point.y = (int16_t)T.y * 100;

			printf("====== Valeurs ======\n");
			printf("RAW   :: SAT1: %0.2f | SAT2: %0.2f | SAT3: %0.2f\n", val_sat1, val_sat2, val_sat3);
			printf("Dist  :: SAT1: %0.2f | SAT2: %0.2f | SAT3: %0.2f\n", dist1, dist2, dist3);
			//printf("Delta :: SAT1: %0.2f | SAT2: %0.2f | SAT3: %0.2f\n", delta1, delta2, delta3);
			printf("Position TDOA: (%.2f, %.2f) cm\n", can_point.x/100.0f, can_point.y/100.0f);
			printf("================================\n");

			//canopen_send_pdo(NODE_ID, sizeof(point_can_t), (uint8_t *)&can_point);
        }

        uint32_t derive = (time_current() - old) / 1000;

        /*if (!found)
        	delay_ms(100);
        else*/

    	delay_ms(200);
    	LPC_GPIO0->FIOCLR = 1 << 3;
		delay_ms(300);
    }
    return 0;
}
