import numpy as np
from scipy.optimize import minimize
import matplotlib.pyplot as plt

# Vitesse du signal (choix arbitraire ou connue, ex: 1 unité par ms si tu veux que ça colle)
vitesse_signal = 1.0  # unités par unité de temps

# Taille du plan
PLAN_WIDTH = 21
PLAN_HEIGHT = 21

# Positions des satellites
S1 = np.array([4, 3])
S2 = np.array([19, 6.4])
S3 = np.array([7.2, 16])

# Temps reçus
t1, t2, t3 = 19774.00, 19792.00, 19831.00

# Conversion en différences de distance via vitesse du signal
delta_12 = vitesse_signal * (t1 - t2)
delta_13 = vitesse_signal * (t1 - t3)

# Fonction d'erreur à minimiser
def error_function(T):
    T = np.array(T)
    d1 = np.linalg.norm(T - S1)
    d2 = np.linalg.norm(T - S2)
    d3 = np.linalg.norm(T - S3)
    err1 = (d1 - d2 - delta_12)**2
    err2 = (d1 - d3 - delta_13)**2
    return err1 + err2

# Point de départ pour l'optimisation
initial_guess = [10, 10]

# Optimisation
result = minimize(error_function, initial_guess, bounds=[(0, PLAN_WIDTH), (0, PLAN_HEIGHT)])
T_estimated = result.x

print("Position estimée de T :", T_estimated)

# === Affichage du résultat ===
fig, ax = plt.subplots(figsize=(6, 6))
ax.set_xlim(0, PLAN_WIDTH)
ax.set_ylim(0, PLAN_HEIGHT)
ax.set_aspect('equal')

# Affichage des satellites
ax.scatter(*S1, color='red', label='S1', s=100)
ax.scatter(*S2, color='green', label='S2', s=100)
ax.scatter(*S3, color='blue', label='S3', s=100)

# Affichage de la position estimée
ax.scatter(*T_estimated, color='orange', label='T estimée', marker='o', s=100)

# Grille et légendes
ax.legend()
ax.grid(True)
ax.set_title("Estimation de la position de T (via TDOA)")

plt.show()


# idée, donner la distance réelle entre table et sats
