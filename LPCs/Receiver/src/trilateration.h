/*
 * trilateration.h
 *
 *  Created on: Mar 7, 2025
 *      Author: tomandrivet
 */

#ifndef TRILATERATION_H_
#define TRILATERATION_H_

typedef struct {
    double x;
    double y;
} Point;

// Fonction qui calcule la distance entre deux points
double distance(Point *p1, Point *p2);

// Fonction originale utilisant les distances absolues
Point find_intersection(Point *S1, Point *S2, Point *S3, double r1, double r2, double r3);

// Nouvelle fonction pour la multilatération TDOA (Time Difference of Arrival)
// delta_r1, delta_r2, delta_r3 sont les différences de distance par rapport au capteur le plus proche
Point find_intersection_tdoa(Point *S1, Point *S2, Point *S3, double delta_r1, double delta_r2, double delta_r3);

#endif /* TRILATERATION_H_ */
