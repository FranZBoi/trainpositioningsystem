/*
 * fifo.c
 *
 *  Created on: Jun 11, 2025
 *      Author: tomandrivet
 */
#include <string.h>
#include <stdlib.h>
#include <fifo.h>

// Initialisation du buffer FIFO
void fifo_init(FifoBuffer* buffer) {
    buffer->head = 0;
    buffer->count = 0;
    buffer->is_full = false;
    memset(buffer->points, 0.0f, sizeof(buffer->points));
}

// Ajout d'une valeur dans le buffer FIFO
void fifo_add(FifoBuffer* buffer, Point point) {
    buffer->points[buffer->head] = point;
    buffer->head = (buffer->head + 1) % FIFO_SIZE;

    if (buffer->count < FIFO_SIZE) {
        buffer->count++;
    }

    if (buffer->count == FIFO_SIZE) {
        buffer->is_full = true;
    }
}

// Fonction de comparaison pour qsort
int compare_points(const void* a, const void* b) {
    Point fa = *(const Point *)a;
    Point fb = *(const Point *)b;
    return (fa.x > fb.x) - (fa.x < fb.x) + (fa.y > fb.y) - (fa.y < fb.y);
}

// Calcul de la médiane des valeurs dans le buffer FIFO
Point fifo_median(FifoBuffer* buffer) {
	Point p = {.x = 0, .y = 0};
    if (buffer->count == 0) return p;

    // Copie du buffer pour le tri
    Point sorted[FIFO_SIZE];
    memcpy(sorted, buffer->points, buffer->count * sizeof(Point));

    // Tri du tableau copié
    qsort(sorted, buffer->count, sizeof(Point), compare_points);

    // Calcul de la médiane
    if (buffer->count % 2 == 0) {
        // Nombre pair d'éléments
    	Point a = sorted[buffer->count/2 - 1];
    	Point b = sorted[buffer->count/2];
    	float x = (a.x + b.x) / 2.0f;
    	float y = (a.y + b.y) / 2.0f;
    	p.x = x;
    	p.y = y;
        return p;
    } else {
        // Nombre impair d'éléments
        return sorted[buffer->count/2];
    }
}

