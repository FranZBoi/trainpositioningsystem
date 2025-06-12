/*
 * trilateration.h
 *
 *  Created on: Mar 7, 2025
 *      Author: tomandrivet
 */

#ifndef TRILATERATION_H_
#define TRILATERATION_H_

#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <point.h>

int trilateration_2d(Point P1, Point P2, Point P3, double d1, double d2, double d3, Point* result);

#endif /* TRILATERATION_H_ */
