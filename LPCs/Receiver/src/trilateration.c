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
double objective(Point *point, Point *S1, Point *S2, Point *S3, double r1, double r2, double r3) {

    double d1 = distance(point, S1);
    double d2 = distance(point, S2);
    double d3 = distance(point, S3);

    return (d1 - r1) * (d1 - r1) + (d2 - r2) * (d2 - r2) + (d3 - r3) * (d3 - r3);
}

// Function to find the intersection
Point find_intersection(Point *S1, Point *S2, Point *S3, double r1, double r2, double r3) {
    // Initial guess (center of the triangle)
    Point T = {(S1->x + S2->x + S3->x) / 3, (S1->y + S2->y + S3->y) / 3};

    // Perform gradient descent
    double learning_rate = 0.01;
    int max_iterations = 100;
    double tolerance = 1e-6;

    for (int i = 0; i < max_iterations; i++) {
        // Calculate error
        double d1 = distance(&T, S1);
        double d2 = distance(&T, S2);
        double d3 = distance(&T, S3);

        double error = (d1 - r1) * (d1 - r1) + (d2 - r2) * (d2 - r2) + (d3 - r3) * (d3 - r3);
        if (error < tolerance)
            break;

        // Calculate gradients
        double dx = 0, dy = 0;

        // Only calculate if distance is not zero to avoid division by zero
        if (d1 > 1e-10) {
            dx += 2 * (d1 - r1) * (T.x - S1->x) / d1;
            dy += 2 * (d1 - r1) * (T.y - S1->y) / d1;
        }

        if (d2 > 1e-10) {
            dx += 2 * (d2 - r2) * (T.x - S2->x) / d2;
            dy += 2 * (d2 - r2) * (T.y - S2->y) / d2;
        }

        if (d3 > 1e-10) {
            dx += 2 * (d3 - r3) * (T.x - S3->x) / d3;
            dy += 2 * (d3 - r3) * (T.y - S3->y) / d3;
        }

        // Update position
        T.x -= learning_rate * dx;
        T.y -= learning_rate * dy;
    }

    return T;
}

