import numpy as np
from scipy.optimize import minimize

S_height = 30.0 # cm

# Positions des satellites (x, y, z)
S1 = np.array([10.0, 16.5, S_height])
S2 = np.array([15.0, 5.2, S_height])
S3 = np.array([4.5, 5.0, S_height])

# Position réelle du capteur (au sol)
T_true = np.array([9.0, 13.0, 0.0])

# Fonction pour calculer la distance 3D entre capteur et satellite
def distance_3d(p1, p2):
    return np.linalg.norm(p1 - p2)

# Distances mesurées par les satellites
d1 = distance_3d(T_true, S1)
d2 = distance_3d(T_true, S2)
d3 = distance_3d(T_true, S3)

# Fonction à minimiser (erreur entre distances estimées et mesurées)
def error_function(pos_xy):
    x, y = pos_xy
    est1 = np.linalg.norm(np.array([x, y, 0]) - S1) - d1
    est2 = np.linalg.norm(np.array([x, y, 0]) - S2) - d2
    est3 = np.linalg.norm(np.array([x, y, 0]) - S3) - d3
    return est1**2 + est2**2 + est3**2  # somme des erreurs au carré

# Estimation via optimisation numérique
initial_guess = np.array([10.0, 10.0])
result = minimize(error_function, initial_guess)

estimated_T = result.x
print("Position réelle du capteur :", T_true[:2])
print("Position estimée :", estimated_T)
print("Erreur (en cm) :", np.linalg.norm(T_true[:2] - estimated_T))
