#ifdef __USE_CMSIS
#include "LPC17xx.h"
#endif

#include <cr_section_macros.h>

#include <stdio.h>

int main(void) {

    double table_length = 100, table_width = 100;
    double center_x = table_length / 2, center_y = table_width / 2;
    double side = 40;

    Point S1 = {center_x - side/2, center_y - (sqrt(3)/6) * side};
    Point S2 = {center_x + side/2, center_y - (sqrt(3)/6) * side};
    double height = (sqrt(3) / 2) * side;
    Point S3 = {center_x, center_y + height - (sqrt(3)/6) * side};

    double r1 = 23, r2 = 20, r3 = 25;

    Point T = find_intersection(S1, S2, S3, r1, r2, r3);

    printf("Intersection: (%.2f, %.2f)\n", T.x, T.y);

	while (1) { ; }

    return 0;
}
