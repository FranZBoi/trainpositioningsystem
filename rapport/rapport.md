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
- $v$ est la vitesse du son dans l'air, nous utilisons 0.0343 cm/us,
- $\text{temps}$ est le temps mesuré grâce au Systick entre l'émission et la réception de l'onde.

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

Pour implémenter la trilatération, nous avons utilisé un système d’équations linéaires basé sur les coordonnées des capteurs et les distances mesurées. Supposons que nous avons trois capteurs avec les coordonnées $S_1(x_1, y_1)$, $S_2(x_2, y_2)$, et $S_3(x_3, y_3)$, et que les distances mesurées par les capteurs sont respectivement $D_1$, $D_2$, et $D_3$. Le but est de trouver les coordonnées du point $T(x, y)$, qui représente la position du train.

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

3. **Résolution du système linéaire** : En utilisant la méthode de Cramer, nous calculons les coordonnées $(x, y)$ du point inconnu, qui représentent la position du train.

$$
\Delta = a_1 \times b_2 - a_2 \times b_1
$$

Si $\Delta \neq 0$, les coordonnées du train sont :

$$
x = \frac{c_1 \times b_2 - c_2 \times b_1}{\Delta}
$$
$$
y = \frac{a_1 \times c_2 - a_2 \times c_1}{\Delta}
$$

## Installation

Afin d'installer les capteurs et satellites de manière optimale pour la trilatération, nous avons conçu un système de référence basé sur les axes $x$ et $y$. Voici les étapes de notre approche :

### Création des axes $x$ et $y$

Pour commencer, nous avons choisi un coin de la table comme point de référence et y avons défini un système de coordonnées cartésiennes. À partir de ce point, nous avons tracé les axes $x$ et $y$ de manière à couvrir toute la surface de la maquette.

### Disposition des capteurs

Nous avons disposé un total de **6 capteurs** sur le toit, organisés de manière à créer des **triangles équilatéraux**. Cette disposition permet de garantir une couverture uniforme de la zone à observer et facilite la trilatération, car chaque capteur mesure la distance à la position du train en utilisant la géométrie des triangles.

![](toit.jpeg)

Les capteurs sont placés à des positions stratégiques pour maximiser la précision des mesures de distance. L'arrangement en triangles équilatéraux assure que les signaux émis par les capteurs se croisent de manière optimale pour la détermination de la position du train, en somme cela augmente la précision.

### Installation des composants électroniques

- **Microcontrôleur LPC1769** : Nous avons utilisé un microcontrôleur **LPC1769**, qui a été monté sur le toit au-dessus de la maquette. Ce microcontrôleur joue un rôle central dans la gestion de la communication entre les capteurs et le système de contrôle, en plus d'effectuer le calcul nécessaire à la trilatération en temps réel.

- **Transceivers CAN** : Nous avons également installé des **transceivers CAN** de la carte **myLab 2**. Ces transceivers permettent de gérer les échanges de données entre le microcontrôleur et le système maître, tout en assurant une communication rapide et fiable sur le bus CAN.

### Relier les capteurs au microcontrôleur

Chaque capteur à ultrasons est relié au microcontrôleur. Cela permet au microcontrôleur de recevoir les distances mesurées par les capteurs et de les utiliser dans le calcul de la position du train. Le microcontrôleur envoie ensuite au master par CAN la position calculée du train.

### Relier le microcontôleur au train

Cela a malheureusement été nécessaire pour synchroniser les capteurs et recevoir des valeurs de distances cohérentes, le TPS est par conséquent fillaire ce qui n'est évidemment pas idéal mais qui permet tout de même de démontrer le fonctionnement

## Système CANopen

### Architecture générale

Notre système utilise le protocole **CANopen** pour assurer la communication entre le **master** et le **slave**. Cette architecture permet une configuration dynamique du système de positionnement tout en maintenant des performances temps réel pour l'envoi des données de position.

Le **master** agit comme configurateur et collecteur de données, tandis que le **slave** est conçu pour être générique et autonome, ne dépendant que de sa configuration reçue via CANopen.

### Concept du Slave

Le **slave** a été conçu selon une approche générique, ce qui signifie qu'au démarrage, il possède un **dictionnaire d'objets vide** mais avec une **structure pré-définie**. Cette structure comprend :

- Les **index et sub-index** de tous les objets possibles
- Les **types de données** et **tailles** de chaque objet  
- Les **droits d'accès** (lecture/écriture)
- Les **valeurs par défaut**

Cette approche permet au slave d'être totalement indépendant et réutilisable pour différentes configurations de maquettes.

### Dictionnaire d'objets

Le dictionnaire d'objets définit tous les paramètres configurables du système :

![](obj_dict.png)

### Optimisation des données

Pour optimiser les performances temps réel, le slave utilise deux structures de données distinctes :

#### 1. Structure des capteurs RCWL
```c
typedef struct {
    uint32_t echo_pin;
    uint32_t trigger_pin;
    uint32_t echo_start;
    uint32_t echo_end;
    uint32_t echo_duration;
} rcwl_instance;
```

#### 2. Cache des positions des satellites
Lorsque le slave reçoit un SDO contenant les coordonnées d'un satellite (index 0x2100-0x21XX, sub-index 0x01 ou 0x02), il stocke automatiquement ces valeurs dans un **tableau de positions en cache**. Cette approche évite de relire le dictionnaire d'objets à chaque calcul de trilatération, ce qui améliore significativement les performances.

### Séquence de communication

#### 1. Phase d'initialisation

```
Slave (démarrage) → Heartbeat [PRE-OPERATIONAL]
Master ← Heartbeat
Master → SDO (Configuration fréquence)
Master → SDO (Configuration positions satellites)
Master → SDO (Configuration GPIO pins)
Master → NMT (START)
Slave → Heartbeat [OPERATIONAL]
```

#### 2. Phase opérationnelle

```
Slave → PDO (Position calculée) [à la fréquence configurée]
Master → UART PC (Transmission des données)
```

#### 3. Reconfiguration dynamique

```
Master → SDO (Nouvelles positions satellites)
Slave → Mise à jour cache positions
Slave → PDO (Nouvelles positions calculées)
```

### Gestion des états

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

### Interface utilisateur et transmission PC
Et
Le **GUI du master** permet de :
- Configurer les positions des satellites
- Modifier la vitesse du train
- Gérer les aiguillages via la CS3
- Visualiser l'état du système

Toutes les données de position reçues via **PDO** sont transmises au PC via **UART**, où un programme Python se charge de la visualisation graphique en temps réel.

## Programme de visualisation Python

### Architecture du programme

Le programme Python développé permet la **visualisation en temps réel** des positions calculées par le système TPS. Il reçoit les données via **UART** et les affiche graphiquement sur une interface interactive.

### Fonctionnalités principales

#### 1. Réception des données UART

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

#### 2. Interface graphique

L'interface utilise **Matplotlib** avec les fonctionnalités suivantes :

- **Affichage en temps réel** des positions du train
- **Image de fond** : Photo de la maquette de train (`train-map.png`) pour visualiser la position réelle du train sur le circuit
- **Points bleus** : Toutes les positions calculées
- **Point orange** : Position actuelle du train (mise en surbrillance)
- **Ligne rouge** : Trajectoire du train (mode optionnel)

#### 3. Contrôles utilisateur

- **Bouton "Link Previous Point"** : Active/désactive le tracé de la trajectoire entre les points
- **Bouton "Clear Points"** : Efface tous les points affichés
- **Informations en temps réel** :
  - Heure actuelle
  - Dernière réception UART
  - Statut du système (FOUND/LOST)

#### 4. Mode test

Le programme inclut un **mode test** qui génère des points aléatoires pour valider l'interface sans connexion UART :
```bash
python main.py --test
```

### Gestion des états

Le système gère différents états transmis par le master :

- **Status 0** : Position trouvée (FOUND) - Le point est affiché
- **Status 1** : Position perdue (LOST) - Le point n'est pas affiché

### Utilisation

```bash
# Mode normal avec port série
python main.py /dev/ttyUSB0

# Mode test
python main.py --test
```

## Conclusion

Le Train Positioning System (TPS) que nous avons développé démontre la faisabilité de la trilatération en utilisant des capteurs à ultrasons pour localiser un train en temps réel. Nous avons mis en place un système de positionnement assez précis grâce à une série de capteurs configurés dans un arrangement optimal, ainsi qu'un microcontrôleur pour gérer la communication et les calculs nécessaires.

Ce projet ne se limite pas simplement à localiser le train, mais inclut également une interface de visualisation graphique en temps réel. En connectant les données de position à un programme Python, nous offrons une représentation claire du déplacement du train, tout en garantissant une communication fiable grâce à l’utilisation du protocole CANopen.

La plupart des défis rencontrés ont été surmontés, excepté pour la synchronisation qui a dû être effectuée de manière cablée.

Comme point d'amélioration on peut donc mentionner un système purement sans-fil et qui détecte les bonnes distances en se synchronisant avec le transmetteur. La locomotive sans-fil avait d'ailleurs déjà été faite :

![](loco_wireless.jpg){width=50%}

Elle ne sera au final pas utilisée.
