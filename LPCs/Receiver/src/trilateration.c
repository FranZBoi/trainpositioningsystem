#include "trilateration.h"
#include <math.h>

// Function to calculate the distance between two points
double distance(Point *p1, Point *p2) {
    return sqrt((p1->x - p2->x) * (p1->x - p2->x) + (p1->y - p2->y) * (p1->y - p2->y));
}

// Cette fonction est utilisée pour la multilatération basée sur les différences de temps d'arrivée (TDOA)
// r1, r2, r3 sont maintenant des différences de distances relatives au capteur le plus proche
Point find_intersection_tdoa(Point *S1, Point *S2, Point *S3, double delta_r1, double delta_r2, double delta_r3) {
    // Initial guess (center of the triangle)
    Point T = {(S1->x + S2->x + S3->x) / 3, (S1->y + S2->y + S3->y) / 3};

    // Perform gradient descent
    double learning_rate = 0.01;
    int max_iterations = 1000; // Augmenté pour une meilleure convergence
    double tolerance = 1e-8;   // Tolérance plus stricte

    for (int i = 0; i < max_iterations; i++) {
        // Calculate distances from current estimate to each satellite
        double d1 = distance(&T, S1);
        double d2 = distance(&T, S2);
        double d3 = distance(&T, S3);

        // Trouver la distance minimale (au capteur le plus proche)
        double min_d = d1;
        if (d2 < min_d) min_d = d2;
        if (d3 < min_d) min_d = d3;

        // Calculer les différences de distance réelles
        double calc_delta1 = d1 - min_d;
        double calc_delta2 = d2 - min_d;
        double calc_delta3 = d3 - min_d;

        // Calculer l'erreur - différence entre les deltas calculés et mesurés
        double error = pow(calc_delta1 - delta_r1, 2) +
                       pow(calc_delta2 - delta_r2, 2) +
                       pow(calc_delta3 - delta_r3, 2);

        if (error < tolerance)
            break;

        // Calculer les gradients (dérivées partielles de l'erreur)
        double dx = 0, dy = 0;

        // Pour chaque satellite, ajuster le gradient en fonction de sa contribution à l'erreur
        // On calcule la contribution à l'erreur si ce satellite est le plus proche
        // ou s'il contribue aux différences de distance
        if (d1 == min_d) {
            // Si S1 est le plus proche
            if (d2 > min_d) {
                dx += 2 * (calc_delta2 - delta_r2) * ((S2->x - T.x)/d2 - (S1->x - T.x)/d1);
                dy += 2 * (calc_delta2 - delta_r2) * ((S2->y - T.y)/d2 - (S1->y - T.y)/d1);
            }
            if (d3 > min_d) {
                dx += 2 * (calc_delta3 - delta_r3) * ((S3->x - T.x)/d3 - (S1->x - T.x)/d1);
                dy += 2 * (calc_delta3 - delta_r3) * ((S3->y - T.y)/d3 - (S1->y - T.y)/d1);
            }
        } else if (d2 == min_d) {
            // Si S2 est le plus proche
            if (d1 > min_d) {
                dx += 2 * (calc_delta1 - delta_r1) * ((S1->x - T.x)/d1 - (S2->x - T.x)/d2);
                dy += 2 * (calc_delta1 - delta_r1) * ((S1->y - T.y)/d1 - (S2->y - T.y)/d2);
            }
            if (d3 > min_d) {
                dx += 2 * (calc_delta3 - delta_r3) * ((S3->x - T.x)/d3 - (S2->x - T.x)/d2);
                dy += 2 * (calc_delta3 - delta_r3) * ((S3->y - T.y)/d3 - (S2->y - T.y)/d2);
            }
        } else if (d3 == min_d) {
            // Si S3 est le plus proche
            if (d1 > min_d) {
                dx += 2 * (calc_delta1 - delta_r1) * ((S1->x - T.x)/d1 - (S3->x - T.x)/d3);
                dy += 2 * (calc_delta1 - delta_r1) * ((S1->y - T.y)/d1 - (S3->y - T.y)/d3);
            }
            if (d2 > min_d) {
                dx += 2 * (calc_delta2 - delta_r2) * ((S2->x - T.x)/d2 - (S3->x - T.x)/d3);
                dy += 2 * (calc_delta2 - delta_r2) * ((S2->y - T.y)/d2 - (S3->y - T.y)/d3);
            }
        }

        // Update position
        T.x -= learning_rate * dx;
        T.y -= learning_rate * dy;
    }

    return T;
}

// Version originale pour la multilatération standard (pour référence)
// Cette fonction utilise des distances absolues
Point find_intersection(Point *S1, Point *S2, Point *S3, double r1, double r2, double r3) {
    // Initial guess (center of the triangle)
    Point T = {(S1->x + S2->x + S3->x) / 3, (S1->y + S2->y + S3->y) / 3};

    // Perform gradient descent
    double learning_rate = 0.01;
    int max_iterations = 1000; // Augmenté pour une meilleure convergence
    double tolerance = 1e-8;   // Tolérance plus stricte

    for (int i = 0; i < max_iterations; i++) {
        // Calculate error
        double d1 = distance(&T, S1);
        double d2 = distance(&T, S2);
        double d3 = distance(&T, S3);

        double error = pow(d1 - r1, 2) + pow(d2 - r2, 2) + pow(d3 - r3, 2);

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
