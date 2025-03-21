import numpy as np
import matplotlib.pyplot as plt

# Angle du cône en degrés
angle_deg = 15
angle_rad = np.radians(angle_deg)

# Fonction calculant la surface au sol en fonction de la hauteur h
def surface_sol_cone(h):
    # rayon r déterminé par la hauteur h et l'angle
    r = h * np.tan(angle_rad)
    # Surface au sol (aire du disque)
    surface = np.pi * r**2
    return r*2

# Valeurs pour la hauteur en centimètres
hauteurs = np.linspace(0, 200, 500)
# Calcul des surfaces correspondantes
surfaces = surface_sol_cone(hauteurs)

# Graphique
plt.figure(figsize=(8, 6))
plt.plot(hauteurs, surfaces, label="Surface au sol (cm²)")
plt.xlabel('Hauteur du cône (cm)')
plt.ylabel('Surface au sol (cm²)')
plt.title('Surface au sol en fonction de la hauteur pour un cône de 15°')
plt.legend()
plt.grid(True)
plt.show()