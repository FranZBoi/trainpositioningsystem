import numpy as np
import matplotlib.pyplot as plt
from scipy.optimize import minimize

# Dimensions de la zone
area_length = 21  
area_width = 21   

# Positions des récepteurs (S1, S2, S3)
S1 = (4, 3) 
S2 = (19, 6.4) 
S3 = (7.2, 16)

# Valeurs brutes reçues par les récepteurs (timestamps)
# Dans un cas réel, ces valeurs représenteraient le temps d'arrivée du signal
t1_RAW = 16782.00  # Temps d'arrivée au récepteur S1
t2_RAW = 16800.00  # Temps d'arrivée au récepteur S2
t3_RAW = 16839.00  # Temps d'arrivée au récepteur S3

# Nous n'avons pas besoin de connaître le moment d'émission du signal
# Seules les différences entre les temps d'arrivée sont importantes

# Calcul des différences de temps d'arrivée
# On prend t1 comme référence
dt21 = t2_RAW - t1_RAW  # Différence entre S2 et S1
dt31 = t3_RAW - t1_RAW  # Différence entre S3 et S1

print(f"Différences de temps d'arrivée:")
print(f"dt21 = {dt21:.2f}")
print(f"dt31 = {dt31:.2f}")

# Vitesse du signal (vitesse de propagation)
# Pour simplifier, on suppose une vitesse unitaire
# Dans un cas réel, ce serait la vitesse du son ou la vitesse de la lumière selon le type de signal
velocity = 1.0

# Fonction objectif pour l'optimisation TDOA
def tdoa_objective(point):
    x, y = point
    
    # Distances euclidiennes entre le point et chaque récepteur
    d1 = np.sqrt((x - S1[0])**2 + (y - S1[1])**2)
    d2 = np.sqrt((x - S2[0])**2 + (y - S2[1])**2)
    d3 = np.sqrt((x - S3[0])**2 + (y - S3[1])**2)
    
    # Différences de distances théoriques (proportionnelles aux différences de temps)
    # avec une vitesse de propagation de 1, d = v*t donc d = t
    delta_d21 = d2 - d1  # Différence de distance entre S2 et S1
    delta_d31 = d3 - d1  # Différence de distance entre S3 et S1
    
    # Erreur entre les différences mesurées et calculées
    # Note: dt*velocity = différence de distance théorique
    error = (delta_d21 - dt21*velocity)**2 + (delta_d31 - dt31*velocity)**2
    
    return error

# Point initial pour l'optimisation (centre de la zone)
initial_guess = [area_length/2, area_width/2]

# Optimisation pour trouver la position de l'émetteur T
result = minimize(tdoa_objective, initial_guess, method='Nelder-Mead')

# Position estimée de l'émetteur T
T = result.x
print(f"Position estimée de l'émetteur: ({T[0]:.2f}, {T[1]:.2f})")

# Vérification des distances
d1 = np.sqrt((T[0] - S1[0])**2 + (T[1] - S1[1])**2)
d2 = np.sqrt((T[0] - S2[0])**2 + (T[1] - S2[1])**2)
d3 = np.sqrt((T[0] - S3[0])**2 + (T[1] - S3[1])**2)

print(f"Distances de l'émetteur aux récepteurs:")
print(f"S1: {d1:.2f}")
print(f"S2: {d2:.2f}")
print(f"S3: {d3:.2f}")

# Vérification des différences de distances
print(f"Différences de distances calculées:")
print(f"d2-d1: {(d2-d1):.2f} (attendu: {dt21*velocity:.2f})")
print(f"d3-d1: {(d3-d1):.2f} (attendu: {dt31*velocity:.2f})")

# Visualisation
plt.figure(figsize=(10, 10))

# Configuration des limites des axes
plt.xlim(0, area_length)
plt.ylim(0, area_width)
plt.xticks(np.arange(0, area_length+1, 3))
plt.yticks(np.arange(0, area_width+1, 3))
plt.grid(True)

# Dessiner les bordures de la zone
plt.plot([0, area_length, area_length, 0, 0], [0, 0, area_width, area_width, 0], 'k-', linewidth=2)

# Dessiner les récepteurs
plt.plot(S1[0], S1[1], 'bo', markersize=10, label=f'S1 (récepteur 1)')
plt.plot(S2[0], S2[1], 'go', markersize=10, label=f'S2 (récepteur 2)')
plt.plot(S3[0], S3[1], 'ro', markersize=10, label=f'S3 (récepteur 3)')

# Dessiner l'émetteur T
plt.plot(T[0], T[1], 'ko', markersize=8, label=f'Émetteur T ({T[0]:.2f}, {T[1]:.2f})')

# Dessiner les hyperboloïdes (représentés par leurs coupes 2D = hyperboles)
# Nous dessinons les courbes où la différence de distance est constante

# Fonction pour générer des points sur une hyperbole TDOA
def generate_hyperbola_points(f1, f2, delta_d, num_points=100):
    points = []
    for x in np.linspace(0, area_length, num_points):
        for y in np.linspace(0, area_width, num_points):
            d1 = np.sqrt((x - f1[0])**2 + (y - f1[1])**2)
            d2 = np.sqrt((x - f2[0])**2 + (y - f2[1])**2)
            if abs((d2 - d1) - delta_d) < 0.1:  # Tolérance
                points.append((x, y))
    return np.array(points)

# Générer les points des hyperboles
hyperbola21 = generate_hyperbola_points(S1, S2, dt21*velocity)
hyperbola31 = generate_hyperbola_points(S1, S3, dt31*velocity)

# Tracer les hyperboles
if len(hyperbola21) > 0:
    plt.scatter(hyperbola21[:, 0], hyperbola21[:, 1], c='cyan', s=1, alpha=0.5, label='Hyperbole S2-S1')
if len(hyperbola31) > 0:
    plt.scatter(hyperbola31[:, 0], hyperbola31[:, 1], c='magenta', s=1, alpha=0.5, label='Hyperbole S3-S1')

plt.title('Localisation par TDOA (Time Difference of Arrival)')
plt.xlabel('X')
plt.ylabel('Y')
plt.legend(loc='upper center', bbox_to_anchor=(0.5, -0.05), ncol=2)

# Forcer le ratio des axes à être égal (1:1)
plt.gca().set_aspect('equal')

plt.tight_layout()
plt.show()