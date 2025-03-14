/*
 * trilateration.c
 *
 *  Created on: Mar 7, 2025
 *      Author: tomandrivet
 */
#include "trilateration.h"

// Function to calculate the distance between two points
double distance(Point *p1, Point *p2) {
    return sqrt((p1->x - p2->x) * (p1->x - p2->x) + (p1->y - p2->y) * (p1->y - p2->y));
}

// Objective function to find the intersection
double objective(Point *point, Point *satellites) {
    double x = point->x;
    double y = point->y;

    Point S1 = satellites[0];
    Point S2 = satellites[1];
    Point S3 = satellites[2];

    double r1 = satellites[3].x;
    double r2 = satellites[3].y;
    double r3 = satellites[3].y;

    Point p = (Point){x, y};

    double d1 = distance(&p, S1);
    double d2 = distance(&p, S2);
    double d3 = distance(&p, S3);

    return (d1 - r1) * (d1 - r1) + (d2 - r2) * (d2 - r2) + (d3 - r3) * (d3 - r3);
}

// Function to find the intersection
Point find_intersection(Point *S1, Point *S2, Point *S3, double r1, double r2, double r3) {
    Point initial_guess = {(S1->x + S2->x + S3->x) / 3, (S1->y + S2->y + S3->y) / 3};

    double step = 0.01;
    Point T = initial_guess;

    Point rs = (Point){r1, r2, r3};

    Point satellites[4];
    satellites[0] = *S1;
    satellites[1] = *S2;
    satellites[2] = *S3;
    satellites[3] = rs;

    double min_error = objective(&T, satellites);

    for (double dx = -1; dx <= 1; dx += step) {
        for (double dy = -1; dy <= 1; dy += step) {
            Point new_point = {T.x + dx, T.y + dy};
            double error = objective(&T, satellites);
            if (error < min_error) {
                min_error = error;
                T = new_point;
            }
        }
    }

    return T;
}
