#include "trilateration.h"

int trilateration_2d(Point P1, Point P2, Point P3, double d1, double d2, double d3, Point* result) {
    double a1 = 2 * (P2.x - P1.x);
    double b1 = 2 * (P2.y - P1.y);
    double c1 = d1*d1 - d2*d2 - P1.x*P1.x + P2.x*P2.x - P1.y*P1.y + P2.y*P2.y;

    double a2 = 2 * (P3.x - P1.x);
    double b2 = 2 * (P3.y - P1.y);
    double c2 = d1*d1 - d3*d3 - P1.x*P1.x + P3.x*P3.x - P1.y*P1.y + P3.y*P3.y;

    double det = a1 * b2 - a2 * b1;
    if (fabs(det) < 1e-10) {
        printf("Erreur : les points sont probablement colinéaires.\n");
        return 0;
    }

    result->x = (c1 * b2 - c2 * b1) / det;
    result->y = (a1 * c2 - a2 * c1) / det;
    return 1;
}
