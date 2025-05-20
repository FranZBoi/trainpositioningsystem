#include <stdio.h>
#include <stdbool.h>
#include <math.h>
#include <stdlib.h>
#include <string.h>
#include "trilateration.h"
#include "time.h"
#include "RCWL.h"

// Définitions pour le buffer circulaire FIFO
#define FIFO_SIZE 10

#define VAL_MAX 40000

#define SPEED_OF_SOUND 0.0343 // en cm/us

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
    rcwl_instance *sat1 = rcwl_init(3, 2);
    rcwl_instance *sat2 = rcwl_init(22, 21);
    rcwl_instance *sat3 = rcwl_init(28, 27);

    rcwl_instance *satTerm = rcwl_init(9, 8);

    Point S1 = {10, 16.5};
    Point S2 = {15, 5.2};
    Point S3 = {4.5, 5};

    while(1)
    {
        rcwl_reset(sat1);
        rcwl_reset(sat2);
        rcwl_reset(sat3);
        rcwl_reset(satTerm);

        rcwl_trigger_on(sat1);
        rcwl_trigger_on(sat2);
        rcwl_trigger_on(sat3);
        rcwl_trigger_on(satTerm);

        delay_us(10);

        rcwl_trigger_off(satTerm);
        rcwl_trigger_off(sat1);
        rcwl_trigger_off(sat2);
        rcwl_trigger_off(sat3);

        // Wait for echo mesure
        bool sat1_status = rcwl_wait(sat1);
        bool sat2_status = rcwl_wait(sat2);
        bool sat3_status = rcwl_wait(sat3);

        if (sat1_status || sat2_status || sat3_status) {
        	printf("Error: Sat waits timeout (SAT1: %d | SAT2: %d | SAT3: %d)\n", sat1_status, sat2_status, sat3_status);
        	delay_ms(1000);
        	continue;
        }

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

			printf("====== Valeurs ======\n");
			printf("RAW   :: SAT1: %u | SAT2: %u | SAT3: %u\n", sat1->echo_duration, sat2->echo_duration, sat3->echo_duration);
			printf("TIME  :: SAT1: %0.2f | SAT2: %0.2f | SAT3: %0.2f\n", val_sat1, val_sat2, val_sat3);
			//printf("Delta :: SAT1: %0.2f | SAT2: %0.2f | SAT3: %0.2f\n", delta1, delta2, delta3);

			Point T = find_intersection_tdoa(&S1, &S2, &S3, dist1, dist2, dist3);

			printf("Position TDOA: (%.2f, %.2f) cm\n", T.x, T.y);
			printf("================================\n");
        }

        delay_ms(500);
    }
    return 0;
}
