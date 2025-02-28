import matplotlib.pyplot as plt
import numpy as np
from scipy.optimize import minimize

# Plan avec placement des satellites (triangle équilatéral)
table_length = 100  # Longueur de la table
table_width = 100  # Largeur de la table
centre_x, centre_y = table_length / 2, table_width / 2


# Taille du triangle
cote = 40  # Distance entre les satellites

# Calcul des coordonnées pour centrer le triangle
S1 = (centre_x - cote/2, centre_y - (np.sqrt(3)/6)*cote)
S2 = (centre_x + cote/2, centre_y - (np.sqrt(3)/6)*cote)
hauteur = (np.sqrt(3) / 2) * cote
S3 = (centre_x, centre_y + hauteur - (np.sqrt(3)/6)*cote)

# Fonction pour calculer la distance entre deux points
def distance(p1, p2):
    return np.sqrt((p1[0] - p2[0])**2 + (p1[1] - p2[1])**2)

# Distances entre les sommets du triangle (normalement égale à "cote")
d_S1_S2 = distance(S1, S2)
d_S2_S3 = distance(S2, S3)
d_S3_S1 = distance(S3, S1)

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
    
    # Si l'erreur résiduelle est très petite, on a trouvé une intersection
    is_precise = residual_error < 1
    
    return T, is_precise, residual_error

def plot_triangle_circles(r1, r2, r3):
    T, is_precise, error = find_intersection(r1, r2, r3)
    
    # Création de la figure et des axes
    fig, ax = plt.subplots(figsize=(10, 10))  # Figure carrée

    ax.set_xlim(0, table_length)
    ax.set_ylim(0, table_width
)
    
    # Affichage des points S1, S2, S3
    ax.scatter(*S1, color='red', s=80, label='S1')
    ax.scatter(*S2, color='blue', s=80, label='S2')
    ax.scatter(*S3, color='green', s=80, label='S3')

    # Affichage du point T (intersection)
    if is_precise:
        ax.scatter(T[0], T[1], color='black', s=100, label='T (intersection exacte)')
    else:
        ax.scatter(T[0], T[1], color='black', s=100, alpha=0.5, 
                   label=f'T (approximation)')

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
    
    if is_precise:
        print("Les trois cercles s'intersectent exactement en un point T.")
    else:
        print("Les trois cercles ne s'intersectent pas exactement en un point commun.")
        print("Le point T affiché est la meilleure approximation.")

    # Ajustements du graphique
    ax.set_aspect('equal')
    ax.grid(True)
    ax.legend(loc='upper right')
    
    if is_precise:
        title = "Intersection précise des trois cercles"
    else:
        title = "Intersection imprécise des trois cercles"
        
    ax.set_title(title)
    
    # Ajouter les axes à 0
    plt.axhline(y=0, color='gray', linestyle='-', alpha=0.3)
    plt.axvline(x=0, color='gray', linestyle='-', alpha=0.3)
    
    plt.tight_layout()
    plt.show()
    
    return T, is_precise, error

# Valeurs retournées par les satellites (modifiables pour tester)
r1 = 23
r2 = 20
r3 = 25

# T = Train
T, is_precise, error = plot_triangle_circles(r1, r2, r3)
