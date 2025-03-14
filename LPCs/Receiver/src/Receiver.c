#ifdef __USE_CMSIS
#include "LPC17xx.h"
#endif

#include <cr_section_macros.h>

#include <stdio.h>
#include <math.h>
#include "trilateration.h"

int main(void) {

    double table_length = 100, table_width = 100;	// Taille de la table
    double center_x = table_length / 2, center_y = table_width / 2;

    double side = 40; // Distance entre les satellites

    // Positions des satellites (S1, S2, S3)
    Point S1 = {center_x - side / 2, center_y - (sqrt(3) / 6) * side};
    Point S2 = {center_x + side / 2, center_y - (sqrt(3) / 6) * side};
    double height = (sqrt(3) / 2) * side;
    Point S3 = {center_x, center_y + height - (sqrt(3) / 6) * side};

    // Distances des satellites
    double r1 = 23;
    double r2 = 20;
	double r3 = 25;

    // Trouver l'intersection
    Point T = find_intersection(&S1, &S2, &S3, r1, r2, r3);

    // Calcul des distances entre T et chaque satellite
    double d1 = distance(&T, &S1);
    double d2 = distance(&T, &S2);
    double d3 = distance(&T, &S3);

    // Affichage des résultats
    printf("Intersection: (%.2f, %.2f)\n", T.x, T.y);
    printf("Distance T-S1: %.4f (rayon: %.2f)\n", d1, r1);
    printf("Distance T-S2: %.4f (rayon: %.2f)\n", d2, r2);
    printf("Distance T-S3: %.4f (rayon: %.2f)\n", d3, r3);

    while (1) { ; }

    return 0;
}

