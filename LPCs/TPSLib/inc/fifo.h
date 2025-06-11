/*
 * fifo.h
 *
 *  Created on: Jun 11, 2025
 *      Author: tomandrivet
 */

#ifndef FIFO_H_
#define FIFO_H_

#include <stdbool.h>

// Définitions pour le buffer circulaire FIFO
#define FIFO_SIZE 10

typedef struct {
    float values[FIFO_SIZE];
    int head;
    int count;
    bool is_full;
} FifoBuffer;

void fifo_init(FifoBuffer* buffer);
void fifo_add(FifoBuffer* buffer, float value);

int compare_floats(const void* a, const void* b);

float fifo_median(FifoBuffer* buffer);

#endif /* FIFO_H_ */
