import numpy as np

def trilateration_2d(P1, P2, P3, d1, d2, d3):
    """
    P1, P2, P3 : tuples ou arrays (x, y)
    d1, d2, d3 : distances depuis les points jusqu'au point inconnu
    """

    def equation(A, B, dA, dB):
        xA, yA = A
        xB, yB = B
        return np.array([
            2*(xB - xA),
            2*(yB - yA),
            dA**2 - dB**2 - xA**2 + xB**2 - yA**2 + yB**2
        ])

    eq1 = equation(P1, P2, d1, d2)
    eq2 = equation(P1, P3, d1, d3)

    A = np.array([
        [eq1[0], eq1[1]],
        [eq2[0], eq2[1]]
    ])
    b = np.array([eq1[2], eq2[2]])

    try:
        x, y = np.linalg.solve(A, b)
        return (x, y)
    except np.linalg.LinAlgError:
        print("Erreur : les points sont probablement colinéaires.")
        return None


# Données fournies
S1 = (56, 25)
S2 = (94, 76)
S3 = (37, 79)

d1 = 163.44
d2 = 164.81
d3 = 177.5

# d1 = 32.7
# d2 = 34
# d3 = 33

# Calcul de la position
estimated_position = trilateration_2d(S1, S2, S3, d1, d2, d3)

print("Position estimée du point au sol (en cm) :", estimated_position)
