/*
 * fifo.h
 *
 *  Created on: Jun 11, 2025
 *      Author: tomandrivet
 */

#ifndef FIFO_H_
#define FIFO_H_

#include <stdbool.h>
#include <point.h>

// Définitions pour le buffer circulaire FIFO
#define FIFO_SIZE 5

typedef struct {
    Point points[FIFO_SIZE];
    int head;
    int count;
    bool is_full;
} FifoBuffer;

void fifo_init(FifoBuffer* buffer);
void fifo_add(FifoBuffer* buffer, Point point);

Point fifo_median(FifoBuffer* buffer);

#endif /* FIFO_H_ */
