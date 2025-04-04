import matplotlib.pyplot as plt
import numpy as np
from scipy.optimize import minimize

# Fonction pour calculer la distance entre deux points
def distance(p1, p2):
    return np.sqrt((p1[0] - p2[0])**2 + (p1[1] - p2[1])**2)

def find_intersection(r1, r2, r3):
    # Fonction objectif pour trouver l'intersection
    def objective(point):
        x, y = point
        # Calcul des distances aux trois points
        d1 = distance((x, y), S1)
        d2 = distance((x, y), S2)
        d3 = distance((x, y), S3)
        # On cherche à minimiser la somme des carrés des différences entre distances et rayons
        return (d1 - r1)**2 + (d2 - r2)**2 + (d3 - r3)**2

    # Point initial pour l'optimisation (centre du triangle)
    initial_guess = ((S1[0] + S2[0] + S3[0])/3, (S1[1] + S2[1] + S3[1])/3)

    # Trouver le point d'intersection
    result = minimize(objective, initial_guess)
    T = result.x
    
    # Vérifier si la solution est précise
    residual_error = objective(T)
    
    # On considère la solution précise si l'erreur est inférieure à un seuil
    is_precise = residual_error < 5
    
    return T, residual_error, is_precise

def plot_triangle_circles(r1, r2, r3):
    T, error, is_precise = find_intersection(r1, r2, r3)
    
    # Création de la figure et des axes
    fig, ax = plt.subplots(figsize=(10, 10))  # Figure carrée

    ax.set_xlim(0, table_length)
    ax.set_ylim(0, table_width)
    
    # Affichage des points S1, S2, S3
    ax.scatter(*S1, color='red', s=80, label='S1')
    ax.scatter(*S2, color='blue', s=80, label='S2')
    ax.scatter(*S3, color='green', s=80, label='S3')

    # Affichage du point T (intersection)
    ax.scatter(T[0], T[1], color='black', s=100, label='T')

    # Création des cercles autour de chaque point
    circle1 = plt.Circle(S1, r1, color='red', fill=False, linewidth=2, alpha=0.7)
    circle2 = plt.Circle(S2, r2, color='blue', fill=False, linewidth=2, alpha=0.7)
    circle3 = plt.Circle(S3, r3, color='green', fill=False, linewidth=2, alpha=0.7)

    # Ajout des cercles au graphique
    ax.add_artist(circle1)
    ax.add_artist(circle2)
    ax.add_artist(circle3)

    # Tracer les lignes entre les points S et le point T
    ax.plot([S1[0], T[0]], [S1[1], T[1]], 'r--', alpha=0.5)
    ax.plot([S2[0], T[0]], [S2[1], T[1]], 'b--', alpha=0.5)
    ax.plot([S3[0], T[0]], [S3[1], T[1]], 'g--', alpha=0.5)

    # Annotation des points
    ax.text(*S1, '  S1', fontsize=12)
    ax.text(*S2, '  S2', fontsize=12)
    ax.text(*S3, '  S3', fontsize=12)
    ax.text(T[0], T[1], '  T', fontsize=12)

    # Afficher les distances entre T et chaque point
    d1 = distance(T, S1)
    d2 = distance(T, S2)
    d3 = distance(T, S3)
    print(f"Distance T-S1: {d1:.4f} (rayon: {r1})")
    print(f"Distance T-S2: {d2:.4f} (rayon: {r2})")
    print(f"Distance T-S3: {d3:.4f} (rayon: {r3})")
    print(f"Erreur résiduelle: {error:.10f}")
    print(f"Solution précise: {is_precise}")
    
    # Ajustements du graphique
    ax.set_aspect('equal')
    ax.grid(True)
    ax.legend(loc='upper right')
    
    ax.set_title("Intersection des trois cercles")
    
    # Ajouter les axes à 0
    plt.axhline(y=0, color='gray', linestyle='-', alpha=0.3)
    plt.axvline(x=0, color='gray', linestyle='-', alpha=0.3)
    
    plt.tight_layout()
    plt.show()
    
    return T, is_precise, error

# Plan avec placement des satellites avec les coordonnées exactes données
table_length = 21  # Longueur de la table
table_width = 21   # Largeur de la table

# Positions exactes des satellites
S1 = (4, 3)
S2 = (19, 6.4)
S3 = (7.2, 16)

# Distances entre les sommets du triangle
d_S1_S2 = distance(S1, S2)
d_S2_S3 = distance(S2, S3)
d_S3_S1 = distance(S3, S1)

print(f"Distance S1-S2: {d_S1_S2:.4f}")
print(f"Distance S2-S3: {d_S2_S3:.4f}")
print(f"Distance S3-S1: {d_S3_S1:.4f}")

# Valeurs retournées par les satellites (modifiables pour tester)
r1_RAW = 17
r2_RAW = 6.5
r3_RAW = 21

# Liste des valeurs et identification du minimum
values_RAW = [r1_RAW, r2_RAW, r3_RAW]
min_value = min(values_RAW)

# Trouver l'indice du minimum
min_index = values_RAW.index(min_value)

# Créer un dictionnaire pour simplifier l'accès aux valeurs
values = {0: r1_RAW, 1: r2_RAW, 2: r3_RAW}

# Définir la nouvelle valeur pour chaque variable
for i in range(3):
    if i == min_index:
        values[i] = 0  # Le minimum devient 0
    else:
        values[i] -= min_value  # Les autres sont soustraits de la valeur min

# Résultat final
r1, r2, r3 = values[0], values[1], values[2]

r1, r2, r3 = r1_RAW, r2_RAW, r3_RAW # à commenter pour voir avec les deltas

# T = Train
T, is_precise, error = plot_triangle_circles(r1, r2, r3)
print(f"Position de T: ({T[0]:.4f}, {T[1]:.4f})")