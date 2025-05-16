#ifdef __USE_CMSIS
#include "LPC17xx.h"
#endif
#include <cr_section_macros.h>
#include <stdio.h>
#include <stdbool.h>
#include <math.h>
#include <stdlib.h>  // Pour qsort
#include <string.h> // memset , memcpy
#include "trilateration.h"
#include "time.h"
#include "RCWL.h"

// Définitions pour le buffer circulaire FIFO
#define FIFO_SIZE 10

#define VAL_MAX 40000

#define SPEED_OF_SOUND 343.0 // en m/s

typedef struct {
    float values[FIFO_SIZE];
    int head;  // Position d'insertion (dernier élément)
    int count; // Nombre d'éléments dans la FIFO
    bool is_full; // Indique si la FIFO est pleine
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
    // Ajoute la nouvelle valeur à la position actuelle de la tête
    buffer->values[buffer->head] = value;

    // Avance la tête de la FIFO de façon circulaire
    buffer->head = (buffer->head + 1) % FIFO_SIZE;

    // Incrémente le compteur s'il n'a pas atteint la taille maximale
    if (buffer->count < FIFO_SIZE) {
        buffer->count++;
    }

    // Vérifie si la FIFO est pleine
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
    Point S1 = {18, 6};
    Point S2 = {7, 16};
    Point S3 = {3, 3.5};
    bool getted = false;

    // Buffers FIFO pour les deltas
    FifoBuffer fifo_delta1;
    FifoBuffer fifo_delta2;
    FifoBuffer fifo_delta3;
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
        float val_sat1 = sat1->echo_duration / UNIT_TICKS_SYSTEM;
        float val_sat2 = sat2->echo_duration / UNIT_TICKS_SYSTEM;
        float val_sat3 = sat3->echo_duration / UNIT_TICKS_SYSTEM;

        // Calcul des deltas
        float min = val_sat1;
        if (val_sat2 < min) min = val_sat2;
        if (val_sat3 < min) min = val_sat3;
        float delta1 = val_sat1 - min;
        float delta2 = val_sat2 - min;
        float delta3 = val_sat3 - min;

        // Vérification que les valeurs sont dans la plage normale
        if (val_sat1 < VAL_MAX && val_sat2 < VAL_MAX && val_sat3 < VAL_MAX) {
            getted = true;
            measurement_count++;

            // Ajout des deltas aux FIFOs
            fifo_add(&fifo_delta1, delta1);
            fifo_add(&fifo_delta2, delta2);
            fifo_add(&fifo_delta3, delta3);

    		float time1 = sat1->echo_duration / UNIT_TICKS_SYSTEM / 1e6; // en secondes
    		float time2 = sat2->echo_duration / UNIT_TICKS_SYSTEM / 1e6;
    		float time3 = sat3->echo_duration / UNIT_TICKS_SYSTEM / 1e6;

    		float dist1 = time1 * SPEED_OF_SOUND * 100;
    		float dist2 = time2 * SPEED_OF_SOUND * 100;
    		float dist3 = time3 * SPEED_OF_SOUND * 100;

            // Afficher les médianes uniquement si les FIFOs sont pleines
            if (fifo_delta1.is_full) {
                float median_delta1 = fifo_median(&fifo_delta1);
                float median_delta2 = fifo_median(&fifo_delta2);
                float median_delta3 = fifo_median(&fifo_delta3);

                float dist1 = time1 * SPEED_OF_SOUND * 100;
                float dist2 = time2 * SPEED_OF_SOUND * 100;
                float dist3 = time3 * SPEED_OF_SOUND * 100;

                printf("====== MÉDIANES (mesure %d) ======\n", measurement_count);
                //printf("RAW   :: SAT1: %u | SAT2: %u | SAT3: %u\n", sat1->echo_duration, sat2->echo_duration, sat3->echo_duration);
                printf("TIME  :: SAT1: %0.2f | SAT2: %0.2f | SAT3: %0.2f\n", val_sat1, val_sat2, val_sat3);
                //printf("Delta :: SAT1: %0.2f | SAT2: %0.2f | SAT3: %0.2f\n", delta1, delta2, delta3);
                printf("MEDIAN:: SAT1: %0.2f | SAT2: %0.2f | SAT3: %0.2f\n", median_delta1, median_delta2, median_delta3);

                // Calcul de la position avec les médianes
                Point T = find_intersection(&S1, &S2, &S3, dist1, dist2, dist3);
                printf("Position: %.2f %.2f\n", T.x, T.y);

                printf("DISTANCES :: SAT1: %.2f cm | SAT2: %.2f cm | SAT3: %.2f cm\n", dist1, dist2, dist3);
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
