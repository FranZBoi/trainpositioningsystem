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

// Vitesse du son en m/s (pour les capteurs ultrasoniques)
#define SPEED_OF_SOUND 343.0

// Conversion de microsecondes en distances (transmission unidirectionnelle)
#define MICROSEC_TO_CM(time_us) ((time_us) * SPEED_OF_SOUND / 10000.0) // Diviser par 100 (m->cm)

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
    Point S1 =  {10, 15.5};   // Position du satellite 1 (cm)
    Point S2 = {15, 4.5};   // Position du satellite 2 (cm)
    Point S3 = {3, 4};  // Position du satellite 3 (cm)
    bool getted = false;

    // Buffers FIFO pour les temps et les deltas
    FifoBuffer fifo_time1;
    FifoBuffer fifo_time2;
    FifoBuffer fifo_time3;
    FifoBuffer fifo_delta1;
    FifoBuffer fifo_delta2;
    FifoBuffer fifo_delta3;

    fifo_init(&fifo_time1);
    fifo_init(&fifo_time2);
    fifo_init(&fifo_time3);
    fifo_init(&fifo_delta1);
    fifo_init(&fifo_delta2);
    fifo_init(&fifo_delta3);

    // Compteur de mesures
    int measurement_count = 0;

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

        // Conversion en microsecondes
        float time1_us = sat1->echo_duration / UNIT_TICKS_SYSTEM;
        float time2_us = sat2->echo_duration / UNIT_TICKS_SYSTEM;
        float time3_us = sat3->echo_duration / UNIT_TICKS_SYSTEM;

        // Vérification que les valeurs sont dans la plage normale
        if (time1_us < VAL_MAX && time2_us < VAL_MAX && time3_us < VAL_MAX) {
            getted = true;
            measurement_count++;

            // Ajout des temps aux FIFOs
            fifo_add(&fifo_time1, time1_us);
            fifo_add(&fifo_time2, time2_us);
            fifo_add(&fifo_time3, time3_us);

            // Calcul des deltas de temps (différence par rapport au minimum)
            float min_time = time1_us;
            if (time2_us < min_time) min_time = time2_us;
            if (time3_us < min_time) min_time = time3_us;

            float delta1 = time1_us - min_time;
            float delta2 = time2_us - min_time;
            float delta3 = time3_us - min_time;

            // Ajout des deltas aux FIFOs
            fifo_add(&fifo_delta1, delta1);
            fifo_add(&fifo_delta2, delta2);
            fifo_add(&fifo_delta3, delta3);

            // Afficher les médianes uniquement si les FIFOs sont pleines
            if (fifo_delta1.is_full) {
                float median_time1 = fifo_median(&fifo_time1);
                float median_time2 = fifo_median(&fifo_time2);
                float median_time3 = fifo_median(&fifo_time3);

                float median_delta1 = fifo_median(&fifo_delta1);
                float median_delta2 = fifo_median(&fifo_delta2);
                float median_delta3 = fifo_median(&fifo_delta3);

                // Conversion des médianes de deltas en distances (cm)
                float median_delta_dist1 = MICROSEC_TO_CM(median_delta1);
                float median_delta_dist2 = MICROSEC_TO_CM(median_delta2);
                float median_delta_dist3 = MICROSEC_TO_CM(median_delta3);

                printf("====== MÉDIANES (mesure %d) ======\n", measurement_count);
                printf("RAW   :: SAT1: %u | SAT2: %u | SAT3: %u\n", sat1->echo_duration, sat2->echo_duration, sat3->echo_duration);
                printf("TIME  :: SAT1: %0.2f | SAT2: %0.2f | SAT3: %0.2f μs\n", median_time1, median_time2, median_time3);
                printf("Delta :: SAT1: %0.2f | SAT2: %0.2f | SAT3: %0.2f μs\n", median_delta1, median_delta2, median_delta3);
                printf("Delta Dist :: SAT1: %0.2f | SAT2: %0.2f | SAT3: %0.2f cm\n",
                       median_delta_dist1, median_delta_dist2, median_delta_dist3);

                // Calcul de la position avec la multilatération TDOA
                Point T = find_intersection_tdoa(&S1, &S2, &S3,
                                             median_delta_dist1,
                                             median_delta_dist2,
                                             median_delta_dist3);

                printf("Position TDOA: (%.2f, %.2f) cm\n", T.x, T.y);
                printf("================================\n");
            } else {
                printf("Remplissage FIFO: %d/%d mesures\n", fifo_delta1.count, FIFO_SIZE);
            }
        }

        if (getted) {
            delay_ms(500);
        } else {
            delay_ms(100);
        }
    }
    return 0;
}
