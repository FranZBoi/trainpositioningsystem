import numpy as np
import matplotlib.pyplot as plt
from scipy.optimize import minimize
from mpl_toolkits.mplot3d import Axes3D

# Définition des constantes
PLAN_WIDTH = 21  # cm
PLAN_HEIGHT = 21  # cm
VITESSE_SON = 34300  # cm/s (343 m/s)

# Conversion en cm/µs pour correspondre aux temps en microsecondes
VITESSE_SIGNAL = VITESSE_SON / 1000000  # cm/µs = 0.0343 cm/µs

# Positions des satellites sur le plan XY en cm
S1_2D = np.array([4, 3])
S2_2D = np.array([19, 6.4])
S3_2D = np.array([7.2, 16])

# Temps reçus en microsecondes
t1, t2, t3 = 29656.00, 29623.00, 29588.00

# Définissons la hauteur des satellites
hauteur = 71.9  # Hauteur des satellites au-dessus de la table en cm

# Conversion des positions 2D en positions 3D
S1 = np.append(S1_2D, hauteur)
S2 = np.append(S2_2D, hauteur)
S3 = np.append(S3_2D, hauteur)

# Liste des satellites et des temps
satellites = [S1, S2, S3]
temps = [t1, t2, t3]

def calcul_erreur(params):
    """
    Calcule l'erreur entre les temps mesurés et les temps calculés
    pour une position T et un temps initial t0 donnés.
    """
    x, y, t0 = params
    T = np.array([x, y, 0])  # T est sur le plan de la table (z=0)
    
    # Calcul des temps attendus pour chaque satellite
    temps_calcules = []
    for S in satellites:
        distance = np.linalg.norm(S - T)
        temps_calcule = t0 + distance / VITESSE_SIGNAL
        temps_calcules.append(temps_calcule)
    
    # Calcul de l'erreur quadratique
    erreur = 0
    for tc, tm in zip(temps_calcules, temps):
        erreur += (tc - tm)**2
    
    return erreur

# Recherche de la meilleure position et du meilleur temps initial
x_initial = PLAN_WIDTH / 2
y_initial = PLAN_HEIGHT / 2
t0_initial = min(temps)  # Estimation grossière du temps initial

resultat = minimize(
    calcul_erreur, 
    [x_initial, y_initial, t0_initial],
    bounds=[(0, PLAN_WIDTH), (0, PLAN_HEIGHT), (0, min(temps))]
)

if resultat.success:
    x_opt, y_opt, t0_opt = resultat.x
    print(f"Position optimale de T: ({x_opt:.2f}, {y_opt:.2f}) cm")
    print(f"Temps initial estimé: {t0_opt:.2f} µs")
    
    # Calcul des distances aux satellites
    T_opt = np.array([x_opt, y_opt, 0])
    distances = []
    for S in satellites:
        distance = np.linalg.norm(S - T_opt)
        distances.append(distance)
    
    print("\nDistances réelles aux satellites:")
    print(f"Distance à S1: {distances[0]:.2f} cm")
    print(f"Distance à S2: {distances[1]:.2f} cm")
    print(f"Distance à S3: {distances[2]:.2f} cm")
    
    # Vérification de la cohérence des temps
    temps_calcules = [t0_opt + d/VITESSE_SIGNAL for d in distances]
    print("\nComparaison des temps:")
    print(f"Temps calculé pour S1: {temps_calcules[0]:.2f} µs, temps mesuré: {t1:.2f} µs")
    print(f"Temps calculé pour S2: {temps_calcules[1]:.2f} µs, temps mesuré: {t2:.2f} µs")
    print(f"Temps calculé pour S3: {temps_calcules[2]:.2f} µs, temps mesuré: {t3:.2f} µs")
    
    # Calcul des distances apparentes (sans prendre en compte t0)
    distances_apparentes = []
    for t in temps:
        distance = t * VITESSE_SIGNAL
        distances_apparentes.append(distance)
    
    print("\nDistances apparentes calculées directement à partir des temps reçus:")
    print(f"Distance apparente à S1: {distances_apparentes[0]:.2f} cm")
    print(f"Distance apparente à S2: {distances_apparentes[1]:.2f} cm")
    print(f"Distance apparente à S3: {distances_apparentes[2]:.2f} cm")
    
    # Temps réel d'émission du signal
    print(f"\nTemps réel d'émission du signal (t0): {t0_opt:.2f} µs")
    print(f"Temps de propagation jusqu'à S1: {t1 - t0_opt:.2f} µs")
    print(f"Temps de propagation jusqu'à S2: {t2 - t0_opt:.2f} µs")
    print(f"Temps de propagation jusqu'à S3: {t3 - t0_opt:.2f} µs")
    
    # Visualisation
    fig = plt.figure(figsize=(12, 10))
    ax = fig.add_subplot(111, projection='3d')
    
    # Tracer le plan de la table
    X, Y = np.meshgrid(np.linspace(0, PLAN_WIDTH, 10), np.linspace(0, PLAN_HEIGHT, 10))
    Z = np.zeros_like(X)
    ax.plot_surface(X, Y, Z, alpha=0.3, color='green')
    
    # Tracer les satellites
    ax.scatter([S1[0], S2[0], S3[0]], [S1[1], S2[1], S3[1]], [S1[2], S2[2], S3[2]], 
               color='red', s=100, label='Satellites')
    
    # Tracer le point T
    ax.scatter([x_opt], [y_opt], [0], color='blue', s=100, label='Position de T')
    
    # Calculer et tracer les points de réception apparents
    points_reception = []
    for i, (S, t, da) in enumerate(zip(satellites, temps, distances_apparentes)):
        # Direction normalisée de S vers T
        direction = T_opt - S
        direction = direction / np.linalg.norm(direction)
        
        # Point de réception apparent (à la distance apparente dans la direction de T)
        point_reception = S + direction * (distances[i] - (t - t0_opt) * VITESSE_SIGNAL)
        points_reception.append(point_reception)
        
        # Tracer les lignes de T vers chaque satellite
        ax.plot([x_opt, S[0]], [y_opt, S[1]], [0, S[2]], 'k--', alpha=0.5)
        
        # Tracer les lignes des points de réception vers les satellites
        ax.plot([point_reception[0], S[0]], [point_reception[1], S[1]], [point_reception[2], S[2]], 
                'g--', alpha=0.7)
    
    # Tracer les points de réception apparents
    points_reception = np.array(points_reception)
    ax.scatter(points_reception[:, 0], points_reception[:, 1], points_reception[:, 2], 
               color='purple', s=80, label='Points de réception apparents')
    
    # Ajouter des points représentant les distances apparentes
    for i, (S, da) in enumerate(zip(satellites, distances_apparentes)):
        # Direction normalisée de S vers T
        direction = T_opt - S
        direction = direction / np.linalg.norm(direction)
        
        # Point à la distance apparente
        point_da = S + direction * da
        ax.scatter([point_da[0]], [point_da[1]], [point_da[2]], color='orange', s=80)
        ax.text(point_da[0], point_da[1], point_da[2], f'  D{i+1}={da:.1f}cm', fontsize=9)
        
        # Ligne de S au point da
        ax.plot([S[0], point_da[0]], [S[1], point_da[1]], [S[2], point_da[2]], 'm-', alpha=0.5)
    
    ax.set_xlabel('X (cm)')
    ax.set_ylabel('Y (cm)')
    ax.set_zlabel('Z (cm)')
    ax.set_title('Localisation du point T avec points de réception apparents')
    ax.legend()
    
    plt.tight_layout()
    plt.show()
    
    # Visualisation 2D (vue de dessus)
    plt.figure(figsize=(10, 10))
    plt.plot([0, PLAN_WIDTH, PLAN_WIDTH, 0, 0], [0, 0, PLAN_HEIGHT, PLAN_HEIGHT, 0], 'k-')
    plt.scatter([S1[0], S2[0], S3[0]], [S1[1], S2[1], S3[1]], color='red', s=100, label='Satellites')
    plt.scatter([x_opt], [y_opt], color='blue', s=100, label='Position de T')
    
    # Projeter les points de réception sur le plan XY
    plt.scatter(points_reception[:, 0], points_reception[:, 1], color='purple', s=80, 
                label='Projection des points de réception')
    
    # Cercles représentant les distances réelles
    for S_2D, d in zip([S1_2D, S2_2D, S3_2D], distances):
        # Rayon au sol (théorème de Pythagore: d² = r² + hauteur²)
        rayon_sol = np.sqrt(max(0, d**2 - hauteur**2))  # max pour éviter les valeurs négatives
        circle = plt.Circle(S_2D, rayon_sol, fill=False, linestyle='--', color='blue', alpha=0.7)
        plt.gca().add_patch(circle)
    
    # Cercles représentant les distances apparentes
    for S_2D, da in zip([S1_2D, S2_2D, S3_2D], distances_apparentes):
        # Rayon au sol pour la distance apparente
        rayon_sol_apparent = np.sqrt(max(0, da**2 - hauteur**2))  # max pour éviter les valeurs négatives
        circle = plt.Circle(S_2D, rayon_sol_apparent, fill=False, linestyle=':', color='orange', alpha=0.7)
        plt.gca().add_patch(circle)
    
    plt.xlim(-1, PLAN_WIDTH+1)
    plt.ylim(-1, PLAN_HEIGHT+1)
    plt.grid(True)
    plt.axis('equal')
    plt.title('Vue de dessus - Cercles bleus: distances réelles, Cercles orange: distances apparentes')
    plt.legend()
    plt.show()
else:
    print("L'optimisation n'a pas convergé.")


# Liste de jeux de temps mesurés à tester
liste_temps = [
    (4137.00, 4356.00, 4124.00),
    (16788.00, 16808.00, 16851.00),
    (16782.00, 16800.00, 16839.00),
    (19774.00, 19792.00, 19831.00),
    (17760.00, 17779.00, 17822.00),
    (14752.00, 14776.00, 14812.00),
    (19759.00, 19780.00, 19815.00),
    (22752.00, 22775.00, 22813.00),
    (13742.00, 13764.00, 13803.00),
    (4733.00, 4752.00, 4768.00),
    (18725.00, 18748.00, 18786.00),
]

# Fonction d'analyse pour un triplet de temps
def analyse_temps(t1, t2, t3):
    global temps
    temps = [t1, t2, t3]

    t0_initial = min(temps) - 100  # estimation du temps initial
    resultat = minimize(
        calcul_erreur,
        [PLAN_WIDTH/2, PLAN_HEIGHT/2, t0_initial],
        bounds=[(0, PLAN_WIDTH), (0, PLAN_HEIGHT), (0, min(temps))]
    )

    if resultat.success:
        x_opt, y_opt, t0_opt = resultat.x
        print(f"\n--- Résultats pour TIME = ({t1}, {t2}, {t3}) ---")
        print(f"Position estimée de T : ({x_opt:.2f}, {y_opt:.2f}) cm")
        print(f"Temps initial estimé : {t0_opt:.2f} µs")
        print(f"Delta T1: {t1 - t0_opt:.2f} µs | T2: {t2 - t0_opt:.2f} µs | T3: {t3 - t0_opt:.2f} µs")

        T_opt = np.array([x_opt, y_opt, 0])
        distances = [np.linalg.norm(S - T_opt) for S in satellites]
        print(f"Distances aux satellites : {[f'{d:.2f} cm' for d in distances]}")
    else:
        print(f"Optimisation échouée pour TIME = ({t1}, {t2}, {t3})")

# Boucle de traitement
for t1, t2, t3 in liste_temps:
    analyse_temps(t1, t2, t3)
