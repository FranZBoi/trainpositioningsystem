/*
 * trilateration.h
 *
 *  Created on: Mar 7, 2025
 *      Author: tomandrivet
 */

#ifndef TRILATERATION_H_
#define TRILATERATION_H_

#include <stdio.h>
#include <math.h>
#include <stdlib.h>

// Structure to represent a point
typedef struct {
    double x;
    double y;
} Point;

double distance(Point *p1, Point *p2);
double objective(Point *point, Point *S1, Point *S2, Point *S3, double r1, double r2, double r3);
Point find_intersection(Point *S1, Point *S2, Point *S3, double r1, double r2, double r3);

#endif /* TRILATERATION_H_ */
