#include <stdio.h>
#include <math.h>
#include <stdlib.h>
#include <float.h>

#define PLAN_WIDTH 21.0     // cm
#define PLAN_HEIGHT 21.0    // cm
#define VITESSE_SON 34300.0 // cm/s
#define VITESSE_SIGNAL (VITESSE_SON / 1000000.0) // cm/µs
#define HAUTEUR 71.9        // Hauteur des satellites (cm)
#define MAX_ITER 5000
#define ALPHA 1.0
#define GAMMA 2.0
#define RHO 0.5
#define SIGMA 0.5

// Structure pour un vecteur 3D
typedef struct {
    double x, y, z;
} Vec3;

// Vec3 S1 = {4.0, 3.0, HAUTEUR};
// Vec3 S2 = {19.0, 6.4, HAUTEUR};
// Vec3 S3 = {7.2, 16.0, HAUTEUR};

Vec3 satellites[3];// = {S1, S2, S3};
double temps[3];

// Fonction pour calculer la distance entre deux vecteurs 3D
double distance(Vec3 a, Vec3 b) {
    return sqrt((a.x - b.x)*(a.x - b.x) + (a.y - b.y)*(a.y - b.y) + (a.z - b.z)*(a.z - b.z));
}

// Fonction de coût (erreur quadratique)
double calcul_erreur(double x, double y, double t0) {
    Vec3 T = {x, y, 0};
    double erreur = 0.0;
    for (int i = 0; i < 3; i++) {
        double d = distance(T, satellites[i]);
        double t_calc = t0 + d / VITESSE_SIGNAL;
        erreur += (t_calc - temps[i]) * (t_calc - temps[i]);
    }
    return erreur;
}

// Simplex : Nelder-Mead pour minimiser l'erreur
void optimize(double* x_opt, double* y_opt, double* t0_opt) {
    int n = 3;
    double simplex[4][3] = {
        {PLAN_WIDTH / 2, PLAN_HEIGHT / 2, temps[0] - 100.0},
        {PLAN_WIDTH / 2 + 1, PLAN_HEIGHT / 2, temps[0] - 100.0},
        {PLAN_WIDTH / 2, PLAN_HEIGHT / 2 + 1, temps[0] - 100.0},
        {PLAN_WIDTH / 2, PLAN_HEIGHT / 2, temps[0] - 99.0}
    };

    double f[4];
    for (int i = 0; i < 4; i++)
        f[i] = calcul_erreur(simplex[i][0], simplex[i][1], simplex[i][2]);

    for (int iter = 0; iter < MAX_ITER; iter++) {
        // Trouver indices min et max
        int i_min = 0, i_max = 0;
        for (int i = 1; i < 4; i++) {
            if (f[i] < f[i_min]) i_min = i;
            if (f[i] > f[i_max]) i_max = i;
        }

        // Calcul du centroïde sans le pire point
        double centroid[3] = {0};
        for (int i = 0; i < 4; i++) {
            if (i == i_max) continue;
            for (int j = 0; j < 3; j++)
                centroid[j] += simplex[i][j] / 3.0;
        }

        // Réflexion
        double reflected[3];
        for (int j = 0; j < 3; j++)
            reflected[j] = centroid[j] + ALPHA * (centroid[j] - simplex[i_max][j]);

        double f_reflected = calcul_erreur(reflected[0], reflected[1], reflected[2]);

        if (f_reflected < f[i_min]) {
            // Expansion
            double expanded[3];
            for (int j = 0; j < 3; j++)
                expanded[j] = centroid[j] + GAMMA * (reflected[j] - centroid[j]);

            double f_expanded = calcul_erreur(expanded[0], expanded[1], expanded[2]);
            if (f_expanded < f_reflected) {
                for (int j = 0; j < 3; j++)
                    simplex[i_max][j] = expanded[j];
                f[i_max] = f_expanded;
            } else {
                for (int j = 0; j < 3; j++)
                    simplex[i_max][j] = reflected[j];
                f[i_max] = f_reflected;
            }
        } else if (f_reflected < f[i_max]) {
            for (int j = 0; j < 3; j++)
                simplex[i_max][j] = reflected[j];
            f[i_max] = f_reflected;
        } else {
            // Contraction
            double contracted[3];
            for (int j = 0; j < 3; j++)
                contracted[j] = centroid[j] + RHO * (simplex[i_max][j] - centroid[j]);

            double f_contracted = calcul_erreur(contracted[0], contracted[1], contracted[2]);
            if (f_contracted < f[i_max]) {
                for (int j = 0; j < 3; j++)
                    simplex[i_max][j] = contracted[j];
                f[i_max] = f_contracted;
            } else {
                // Réduction
                for (int i = 0; i < 4; i++) {
                    if (i == i_min) continue;
                    for (int j = 0; j < 3; j++)
                        simplex[i][j] = simplex[i_min][j] + SIGMA * (simplex[i][j] - simplex[i_min][j]);
                    f[i] = calcul_erreur(simplex[i][0], simplex[i][1], simplex[i][2]);
                }
            }
        }
    }

    // Meilleur point
    int best = 0;
    for (int i = 1; i < 4; i++)
        if (f[i] < f[best]) best = i;

    *x_opt = simplex[best][0];
    *y_opt = simplex[best][1];
    *t0_opt = simplex[best][2];
}

void analyse_temps(double t1, double t2, double t3) {
    temps[0] = t1;
    temps[1] = t2;
    temps[2] = t3;

    double x, y, t0;
    optimize(&x, &y, &t0);

    Vec3 T = {x, y, 0};
    double d1 = distance(T, satellites[0]);
    double d2 = distance(T, satellites[1]);
    double d3 = distance(T, satellites[2]);

    printf("\n--- Résultats pour TIME = (%.2f, %.2f, %.2f) ---\n", t1, t2, t3);
    printf("Position estimée de T : (%.2f, %.2f) cm\n", x, y);
    printf("Temps initial estimé  : %.2f µs\n", t0);
    printf("Delta T1: %.2f µs | T2: %.2f µs | T3: %.2f µs\n", t1 - t0, t2 - t0, t3 - t0);
    printf("Distances : %.2f cm, %.2f cm, %.2f cm\n", d1, d2, d3);
}

int main() {
    Vec3 S1 = {4.0, 3.0, HAUTEUR};
    Vec3 S2 = {19.0, 6.4, HAUTEUR};
    Vec3 S3 = {7.2, 16.0, HAUTEUR};
    Vec3 satellites[3];
    satellites[0] = S1;
    satellites[1] = S2;
    satellites[2] = S3;


    double liste_temps[][3] = {
        {4137.00, 4356.00, 4124.00},
        {16788.00, 16808.00, 16851.00},
        {16782.00, 16800.00, 16839.00},
        {19774.00, 19792.00, 19831.00},
        {17760.00, 17779.00, 17822.00},
        {14752.00, 14776.00, 14812.00},
        {19759.00, 19780.00, 19815.00},
        {22752.00, 22775.00, 22813.00},
        {13742.00, 13764.00, 13803.00},
        {4733.00, 4752.00, 4768.00},
        {18725.00, 18748.00, 18786.00}
    };

    int n = sizeof(liste_temps) / sizeof(liste_temps[0]);

    for (int i = 0; i < n; i++) {
        analyse_temps(liste_temps[i][0], liste_temps[i][1], liste_temps[i][2]);
    }

    return 0;
}
