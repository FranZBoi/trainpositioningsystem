---
author:
  - Tom Andrivet
  - Francesco Corvaglia
  - Aymeric Gros
title: "Train Positioning System (TPS)"
autoSectionLabels: true
autoEqnLabels: true
eqnPrefix:
  - "éq."
  - "éqs."
chapters: true
numberSections: false
chaptersDepth: 1
sectionsDepth: 3
lang: fr
documentclass: article
papersize: A4
cref: false
pandoc-numbering:
  - category: TP
urlcolor: blue
---

\pagebreak

## Introduction

Pour ce projet nous avons créé un Train Positioning System (TPS). L’idée est de reproduire le principe de trilatération utilisé par le GPS, mais à l’échelle d’une maquette de train. En utilisant des capteurs ultrasons, nous serons capables de mesurer les distances entre chaque satellite et le train pour déterminer sa position exacte en temps réel.

Notre projet ne se contente pas seulement de localiser le train : nous allons également intégrer un système de cartographie permettant de visualiser les trajectoires en temps réel sur un ordinateur. Les positions calculées seront envoyées à un programme python, qui les affichera graphiquement, offrant ainsi une vue d’ensemble du déplacement du train.

Ainsi, à travers ce projet, nous cherchons à prouver qu'il est possible de créer un système de positionnement assez précis, tout en abordant les défis techniques liés à la synchronisation des capteurs et au calcul de la position dans un environnement fermé.

---

## Capteurs

Pour simuler les satellites dans notre système de positionnement, nous avons utilisé des capteurs **RCWL-1601**. Ces capteurs sont à la base des capteurs de distance, mais ils ne renvoient pas directement de valeur numérique. Ils fonctionnent de manière un peu différente, avec deux modules principaux : un **transmitter** (T) et un **receiver** (R).

![](capteur_nu.jpeg)

### Principe de fonctionnement des capteurs RCWL-1601

Lors de l'envoi, le module **transmitter** génère une onde ultrasonore. Cette onde se propage dans l'air, rencontre un obstacle, et revient vers le **receiver** du capteur. Ce receiver ne renvoie pas une valeur de distance directement. À la place, un **PIO** se met à **1** lorsque l'onde est émise, puis retourne à **0** lorsqu'elle est reçue, indiquant ainsi la durée de l'aller-retour de l'onde ultrasonore.

### Modification physique des capteurs

Afin d’adapter ces capteurs à notre système, nous avons dû procéder à une modification physique des capteurs **RCWL-1601**. À l'origine, chaque capteur possède un émetteur et un récepteur. Pour que notre système fonctionne correctement, il était nécessaire que les capteurs placés en tant que **satellites** (récepteurs) ne soient capables que de recevoir les ondes ultrasonores, tandis que celui placé sur le train (émetteur) ne devait qu'envoyer des ondes.

Pour ce faire, nous avons imprimé en 3D un couvercle rempli d'une couche d'aluminium à placer sur le module à "boucher" :

![](capteur_parts.jpeg)

Assemblé :

![](capteur.jpeg)

### Mesure de la distance avec le Systick

Nous utilisons le **Systick** de la carte **LPC1769** pour mesurer précisément le temps qui s'écoule entre l'émission et la réception de l'onde ultrasonore. Le Systick permet de déclencher une interruption lors de l'émission de l'onde (lorsque le PIO passe à 1), et d'arrêter le comptage lorsqu'il retourne à 0 à la réception de l'onde.

La **distance** peut ensuite être calculée à partir du temps mesuré, en utilisant la vitesse du son dans l'air. Comme le signal part directement d'un capteur émetteur vers un capteur récepteur, **il n'y a pas besoin de diviser la distance par 2** (contrairement au calcul de la distance dans un système classique avec aller-retour). La formule utilisée est donc simplement :

$$
\text{Distance} = v \times \text{temps}
$$

Où :
- $ v $ est la vitesse du son dans l'air, nous utilisons 0.0343 cm/us,
- $ \text{temps} $ est le temps mesuré grâce au Systick entre l'émission et la réception de l'onde.

---

## Trilatération

La trilatération est la méthode utilisée pour déterminer la position d'un objet dans l'espace en utilisant uniquement des mesures de distance. Contrairement à la **triangulation**, qui repose sur les angles, la trilatération se base uniquement sur les distances mesurées entre des capteurs (satellites) et le point recherché (train).

### Principe de la trilatération

Imaginons un capteur qui mesure la distance entre lui-même et un point inconnu. Cette distance définit une sphère centrée sur le capteur, dont le rayon est égal à cette distance. Ainsi, le point inconnu se trouve quelque part sur cette sphère. En utilisant trois capteurs, dont les positions sont connues, nous pouvons déterminer l'intersection de ces trois sphères, qui correspond à la position exacte du point recherché. Ce processus nécessite que les capteurs soient placés de manière non-colinéaire, c'est-à-dire que les trois satellites ne doivent pas être alignés sur une même droite.

Pour simplifier le calcul et les représentations, ces sphères peuvent être projetées sur un plan, où elles deviennent des cercles. L'intersection de ces cercles permet de trouver la position du point dans l’espace.

![](trilat.png)

### Étapes d'implémentation de la trilatération

1. **Relever les données pertinentes** : Nous avons besoin des coordonnées des capteurs ainsi que des distances mesurées par ces derniers.
2. **Mesurer les distances** : Les capteurs à ultrasons mesurent la distance entre le point inconnu et chaque capteur. Ces distances (D1, D2, D3) seront utilisées pour calculer la position du train.
3. **Visualisation avec Python et Matplotlib** : Avant de passer à l'implémentation en C, nous avons utilisé Python et Matplotlib pour visualiser l’agencement des capteurs et les résultats de la trilatération sous forme de cercles représentant les sphères projetées.
4. **Implémentation en C** : Une fois que nous avons validé la méthode de calcul, nous avons implémenté la trilatération en langage C, afin de pouvoir calculer la position du train en temps réel.

### Modèle mathématique

Pour implémenter la trilatération, nous avons utilisé un système d’équations linéaires basé sur les coordonnées des capteurs et les distances mesurées. Supposons que nous avons trois capteurs avec les coordonnées $ S_1(x_1, y_1) $, $ S_2(x_2, y_2) $, et $ S_3(x_3, y_3) $, et que les distances mesurées par les capteurs sont respectivement $ D_1 $, $ D_2 $, et $ D_3 $. Le but est de trouver les coordonnées du point $ T(x, y) $, qui représente la position du train.

Nous commençons par établir les équations à partir des relations géométriques entre les capteurs et le point inconnu. Pour chaque capteur, la distance au point inconnu est donnée par le rayon d'une sphère :

$$
(x - x_1)^2 + (y - y_1)^2 = D_1^2
$$
$$
(x - x_2)^2 + (y - y_2)^2 = D_2^2
$$
$$
(x - x_3)^2 + (y - y_3)^2 = D_3^2
$$

En simplifiant ces équations, nous obtenons un système de deux équations linéaires que nous pouvons résoudre par la méthode de **Cramer**.

#### Étapes de résolution

1. **Calcul des coefficients de la première équation linéaire** :

$$
a_1 = 2 \times (x_2 - x_1)
$$
$$
b_1 = 2 \times (y_2 - y_1)
$$
$$
c_1 = D_1^2 - D_2^2 - x_1^2 + x_2^2 - y_1^2 + y_2^2
$$

2. **Calcul des coefficients de la deuxième équation linéaire** :

$$
a_2 = 2 \times (x_3 - x_1)
$$
$$
b_2 = 2 \times (y_3 - y_1)
$$
$$
c_2 = D_1^2 - D_3^2 - x_1^2 + x_3^2 - y_1^2 + y_3^2
$$

3. **Résolution du système linéaire** : En utilisant la méthode de Cramer, nous calculons les coordonnées $ (x, y) $ du point inconnu, qui représentent la position du train.

$$
\Delta = a_1 \times b_2 - a_2 \times b_1
$$

Si \( \Delta \neq 0 \), les coordonnées du train sont :

$$
x = \frac{c_1 \times b_2 - c_2 \times b_1}{\Delta}
$$
$$
y = \frac{a_1 \times c_2 - a_2 \times c_1}{\Delta}
$$

---

## Système CANopen

### Architecture générale

Notre système utilise le protocole **CANopen** pour assurer la communication entre le **master** et le **slave**. Cette architecture permet une configuration dynamique du système de positionnement tout en maintenant des performances temps réel pour l'envoi des données de position.

Le **master** agit comme configurateur et collecteur de données, tandis que le **slave** est conçu pour être générique et autonome, ne dépendant que de sa configuration reçue via CANopen.

### Concept de Slave Générique

Le **slave** a été conçu selon une approche générique, ce qui signifie qu'au démarrage, il possède un **dictionnaire d'objets vide** mais avec une **structure pré-définie**. Cette structure comprend :
- Les **index et sub-index** de tous les objets possibles
- Les **types de données** et **tailles** de chaque objet  
- Les **droits d'accès** (lecture/écriture)
- Les **valeurs par défaut**

Cette approche permet au slave d'être totalement indépendant et réutilisable pour différentes configurations de maquettes.

### Dictionnaire d'Objets (Object Dictionary)

Le dictionnaire d'objets définit tous les paramètres configurables du système :

![](obj_dict.png)

### Optimisation des Données

Pour optimiser les performances temps réel, le slave utilise deux structures de données distinctes :

#### 1. Structure des Capteurs RCWL
```c
typedef struct {
    uint32_t echo_pin;
    uint32_t trigger_pin;
    uint32_t echo_start;
    uint32_t echo_end;
    uint32_t echo_duration;
} rcwl_instance;
```

#### 2. Cache des Positions des Satellites
Lorsque le slave reçoit un SDO contenant les coordonnées d'un satellite (index 0x2100-0x21XX, sub-index 0x01 ou 0x02), il stocke automatiquement ces valeurs dans un **tableau de positions en cache**. Cette approche évite de relire le dictionnaire d'objets à chaque calcul de trilatération, ce qui améliore significativement les performances.

### Séquence de Communication

#### 1. Phase d'Initialisation

```Cepedantensiute pour la partie python
Slave (démarrage) → Heartbeat [PRE-OPERATIONAL]
Master ← Heartbeat
Master → SDO (Configuration fréquence)
Master → SDO (Configuration positions satellites)
Master → SDO (Configuration GPIO pins)
Master → NMT (START)
Slave → Heartbeat [OPERATIONAL]
```

#### 2. Phase Opérationnelle

```
Slave → PDO (Position calculée) [à la fréquence configurée]
Master → UART PC (Transmission des données)
```

#### 3. Reconfiguration Dynamique

```
Master → SDO (Nouvelles positions satellites)
Slave → Mise à jour cache positions
Slave → PDO (Nouvelles positions calculées)
```

### Gestion des États

Le système utilise les **messages Heartbeat** pour gérer les états du slave :

- **PRE-OPERATIONAL** : Le slave est prêt à recevoir la configuration
- **OPERATIONAL** : Le slave envoie les données de position via PDO

**Avantage de cette approche** : Si le master est déconnecté puis reconnecté, et que le slave envoie un Heartbeat avec l'état OPERATIONAL, le master sait que la configuration est déjà effectuée et peut directement passer en mode réception des données.

### Communication avec la CS3

En parallèle de la communication CANopen avec le slave, le master gère également la **centrale CS3** de la maquette de train via des **messages CAN classiques** (non CANopen). Cette communication permet de :

- Contrôler la **vitesse du train**
- Gérer les **aiguillages**
- Démarrer/arrêter le train

Le master peut également envoyer des **SDO** pour modifier dynamiquement la position des trains, permettant une reconfiguration en temps réel du système.

### Interface Utilisateur et Transmission PC

Le **GUI du master** permet de :
- Configurer les positions des satellites
- Modifier la vitesse du train
- Gérer les aiguillages via la CS3
- Visualiser l'état du système

Toutes les données de position reçues via **PDO** sont transmises au PC via **UART**, où un programme Python se charge de la visualisation graphique en temps réel.

## Programme de Visualisation Python

### Architecture du Programme

Le programme Python développé permet la **visualisation en temps réel** des positions calculées par le système TPS. Il reçoit les données via **UART** et les affiche graphiquement sur une interface interactive.

### Fonctionnalités Principales

#### 1. Réception des Données UART
Le programme lit les données binaires transmises par le master selon le format suivant :
```python
struct_format = "<hhh"  # 3 entiers 16 bits signés (little-endian)
# x_raw, y_raw, status
```

Les coordonnées reçues sont converties en centimètres :
```python
x_f = x_raw / 100.0
y_f = y_raw / 100.0
```

#### 2. Interface Graphique Interactive

L'interface utilise **Matplotlib** avec les fonctionnalités suivantes :

- **Affichage en temps réel** des positions du train
- **Image de fond** : Photo de la maquette de train (`train-map.png`) pour visualiser la position réelle du train sur le circuit
- **Points bleus** : Toutes les positions calculées
- **Point orange** : Position actuelle du train (mise en surbrillance)
- **Ligne rouge** : Trajectoire du train (mode optionnel)

#### 3. Contrôles Utilisateur

- **Bouton "Link Previous Point"** : Active/désactive le tracé de la trajectoire entre les points
- **Bouton "Clear Points"** : Efface tous les points affichés
- **Informations en temps réel** :
  - Heure actuelle
  - Dernière réception UART
  - Statut du système (FOUND/LOST)

#### 4. Mode Test

Le programme inclut un **mode test** qui génère des points aléatoires pour valider l'interface sans connexion UART :
```bash
python tps_display.py --test
```

### Gestion des États

Le système gère différents états transmis par le master :
- **Status 0** : Position trouvée (FOUND) - Le point est affiché
- **Status 1** : Position perdue (LOST) - Le point n'est pas affiché

### Utilisation

```bash
# Mode normal avec port série
python tps_display.py /dev/ttyUSB0

# Mode test
python tps_display.py --test
```
