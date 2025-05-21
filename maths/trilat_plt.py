import numpy as np
import matplotlib.pyplot as plt
from mpl_toolkits.mplot3d import Axes3D
from scipy.optimize import minimize

# Hauteur des satellites au-dessus du sol (en cm)
hauteur_satellites = 10  # Cette valeur peut être modifiée

# Positions connues des satellites en 3D (x, y, z)
# Les coordonnées x et y sont sur le plan horizontal, z est la hauteur
satellites = np.array([
    [10, 16.5, hauteur_satellites],  # S1
    [15, 5.2, hauteur_satellites],   # S2
    [4.5, 5, hauteur_satellites]     # S3
])

# Position réelle de l'émetteur (pour le test)
# L'émetteur est sur le plan horizontal, donc z=0
emetteur_reel = np.array([9, 13, 0])

def calculer_distances_reelles(emetteur, satellites):
    """Calcule les distances 3D entre l'émetteur et chaque satellite"""
    distances = []
    for sat in satellites:
        distance = np.sqrt(np.sum((emetteur - sat)**2))
        distances.append(distance)
    return np.array(distances)

# Calcul des distances "mesurées" (simulées ici à partir de la position de test)
distances_mesurees = calculer_distances_reelles(emetteur_reel, satellites)
print(f"Distances mesurées entre l'émetteur et les satellites: {distances_mesurees}")

def fonction_erreur(position_xy, satellites, distances_mesurees):
    """
    Fonction d'erreur à minimiser: somme des carrés des différences entre
    les distances calculées et les distances mesurées
    
    Note: La position est limitée au plan horizontal (z=0)
    """
    # Construire la position 3D (x, y, 0) à partir des coordonnées x, y
    position_3d = np.array([position_xy[0], position_xy[1], 0])
    distances_calculees = calculer_distances_reelles(position_3d, satellites)
    erreur = np.sum((distances_calculees - distances_mesurees)**2)
    return erreur

# Méthode 1: Minimisation de l'erreur avec scipy.optimize
position_initiale = np.array([10, 10])  # Point de départ au centre du plan
resultat = minimize(
    fonction_erreur,
    position_initiale,
    args=(satellites, distances_mesurees),
    method='L-BFGS-B',
    bounds=[(0, 20), (0, 20)]  # Limites du plan 20cm x 20cm
)

position_estimee_xy = resultat.x
position_estimee_3d = np.array([position_estimee_xy[0], position_estimee_xy[1], 0])

print(f"Position estimée (x, y): ({position_estimee_xy[0]:.2f}, {position_estimee_xy[1]:.2f})")
print(f"Position réelle (x, y):  ({emetteur_reel[0]}, {emetteur_reel[1]})")
print(f"Erreur 2D: {np.sqrt(np.sum((position_estimee_xy - emetteur_reel[:2])**2)):.4f} cm")

# Méthode 2: Résolution par la méthode analytique de trilatération 3D
def trilateration_analytique_3d(satellites, distances):
    """
    Résout analytiquement le problème de trilatération 3D pour trois satellites
    avec la contrainte que l'émetteur est sur le plan z=0
    """
    # On sait que l'émetteur est sur le plan z=0
    # On peut donc réduire le problème à trouver x et y
    
    def equations(xy):
        x, y = xy
        z = 0  # Contrainte: l'émetteur est sur le plan z=0
        
        residus = []
        for i, sat in enumerate(satellites):
            # Distance calculée entre le satellite et le point (x,y,0)
            dist_calc = np.sqrt((sat[0] - x)**2 + (sat[1] - y)**2 + sat[2]**2)
            # Différence avec la distance mesurée
            residus.append((dist_calc - distances[i])**2)
        
        return sum(residus)
    
    # Utiliser minimize pour trouver la solution analytique
    resultat = minimize(equations, [10, 10], method='L-BFGS-B', bounds=[(0, 20), (0, 20)])
    
    if resultat.success:
        x, y = resultat.x
        return np.array([x, y, 0])
    else:
        return None

# Calculer la position avec la méthode analytique 3D
position_analytique = trilateration_analytique_3d(satellites, distances_mesurees)

if position_analytique is not None:
    print("\nMéthode analytique:")
    print(f"Position estimée (x, y): ({position_analytique[0]:.2f}, {position_analytique[1]:.2f})")
    print(f"Position réelle (x, y):  ({emetteur_reel[0]}, {emetteur_reel[1]})")
    print(f"Erreur 2D: {np.sqrt(np.sum((position_analytique[:2] - emetteur_reel[:2])**2)):.4f} cm")
else:
    print("\nLa méthode analytique n'a pas convergé.")

# Visualisation des résultats en 3D
fig = plt.figure(figsize=(12, 10))
ax = fig.add_subplot(111, projection='3d')

# Limites du graphique
ax.set_xlim(0, 20)
ax.set_ylim(0, 20)
ax.set_zlim(0, hauteur_satellites * 1.2)

# Surface du sol (plan z=0)
x_sol = np.linspace(0, 20, 10)
y_sol = np.linspace(0, 20, 10)
X_sol, Y_sol = np.meshgrid(x_sol, y_sol)
Z_sol = np.zeros_like(X_sol)
ax.plot_surface(X_sol, Y_sol, Z_sol, alpha=0.2, color='gray')

# Afficher les satellites
for i, sat in enumerate(satellites):
    ax.scatter(sat[0], sat[1], sat[2], color='red', s=100, label=f'Satellite {i+1}' if i == 0 else "")
    ax.text(sat[0], sat[1], sat[2] + 1, f'S{i+1}')
    
    # Ligne verticale du satellite jusqu'au sol
    ax.plot([sat[0], sat[0]], [sat[1], sat[1]], [0, sat[2]], 'r--', alpha=0.3)
    
    # Cercle sur le sol représentant la projection du rayon de distance
    theta = np.linspace(0, 2*np.pi, 100)
    r = np.sqrt(distances_mesurees[i]**2 - sat[2]**2)  # Rayon du cercle sur le sol
    x_cercle = sat[0] + r * np.cos(theta)
    y_cercle = sat[1] + r * np.sin(theta)
    z_cercle = np.zeros_like(theta)
    ax.plot(x_cercle, y_cercle, z_cercle, 'g-', alpha=0.5)

# Afficher la position réelle et estimée de l'émetteur
ax.scatter(emetteur_reel[0], emetteur_reel[1], emetteur_reel[2], color='green', s=100, label='Position réelle')
ax.scatter(position_estimee_3d[0], position_estimee_3d[1], position_estimee_3d[2], color='blue', s=100, label='Position estimée (optimisation)')

if position_analytique is not None:
    ax.scatter(position_analytique[0], position_analytique[1], position_analytique[2], color='magenta', s=100, label='Position estimée (analytique)')

# Lignes entre l'émetteur et les satellites
for sat in satellites:
    ax.plot([emetteur_reel[0], sat[0]], [emetteur_reel[1], sat[1]], [emetteur_reel[2], sat[2]], 'k--', alpha=0.3)

ax.set_title('Localisation par trilatération 3D')
ax.set_xlabel('X (cm)')
ax.set_ylabel('Y (cm)')
ax.set_zlabel('Z (cm)')
ax.legend()

# Vue 2D du dessus (pour mieux voir les positions sur le plan)
plt.figure(figsize=(10, 10))
ax2d = plt.gca()
ax2d.set_xlim(0, 20)
ax2d.set_ylim(0, 20)
ax2d.grid(True)

# Dessiner les projections des satellites sur le sol
for i, sat in enumerate(satellites):
    ax2d.plot(sat[0], sat[1], 'ro', markersize=8)
    ax2d.text(sat[0] + 0.3, sat[1] + 0.3, f'S{i+1}', fontsize=12)
    
    # Dessiner les cercles représentant les distances projetées sur le sol
    r = np.sqrt(distances_mesurees[i]**2 - sat[2]**2)  # Rayon du cercle sur le sol
    circle = plt.Circle((sat[0], sat[1]), r, fill=False, alpha=0.3)
    ax2d.add_patch(circle)

# Dessiner la position réelle et estimée
ax2d.plot(emetteur_reel[0], emetteur_reel[1], 'go', markersize=8, label='Position réelle')
ax2d.plot(position_estimee_xy[0], position_estimee_xy[1], 'bo', markersize=8, label='Position estimée (optimisation)')

if position_analytique is not None:
    ax2d.plot(position_analytique[0], position_analytique[1], 'mo', markersize=8, label='Position estimée (analytique)')

ax2d.set_title('Vue de dessus - Localisation par trilatération')
ax2d.set_xlabel('X (cm)')
ax2d.set_ylabel('Y (cm)')
ax2d.legend()
ax2d.axis('equal')

plt.tight_layout()
plt.show()

# Fonction pour tester avec différentes hauteurs de satellites
def tester_differentes_hauteurs(hauteurs, position_emetteur=None):
    """
    Teste l'algorithme avec différentes hauteurs de satellites
    et affiche l'erreur pour chaque hauteur
    """
    if position_emetteur is None:
        position_emetteur = np.array([9, 13, 0])
    
    erreurs = []
    
    for h in hauteurs:
        # Mettre à jour la hauteur des satellites
        sats_temp = satellites.copy()
        sats_temp[:, 2] = h
        
        # Calculer les distances mesurées
        distances = calculer_distances_reelles(position_emetteur, sats_temp)
        
        # Estimer la position
        resultat = minimize(
            lambda xy: fonction_erreur(xy, sats_temp, distances),
            [10, 10],
            method='L-BFGS-B',
            bounds=[(0, 20), (0, 20)]
        )
        
        position_estimee = np.array([resultat.x[0], resultat.x[1], 0])
        erreur = np.sqrt(np.sum((position_estimee[:2] - position_emetteur[:2])**2))
        erreurs.append(erreur)
        
        print(f"Hauteur: {h} cm, Erreur: {erreur:.4f} cm")
    
    # Afficher un graphique des erreurs en fonction de la hauteur
    plt.figure(figsize=(10, 6))
    plt.plot(hauteurs, erreurs, 'o-')
    plt.title("Erreur de localisation en fonction de la hauteur des satellites")
    plt.xlabel("Hauteur des satellites (cm)")
    plt.ylabel("Erreur (cm)")
    plt.grid(True)
    plt.show()
    
    return erreurs

# Décommenter pour tester l'influence de la hauteur des satellites
# hauteurs_test = [5, 10, 20, 30, 50, 100]
# erreurs = tester_differentes_hauteurs(hauteurs_test)