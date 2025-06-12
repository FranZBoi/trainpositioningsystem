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

## Structure et Fonctionnement du Système

### Master

Le **master**, situé au sol, est au cœur de l’architecture du système. Il gère la communication et le contrôle des différents composants du système. Son rôle principal est de configurer le **slave**, de recevoir les positions calculées et d’envoyer ces données à un ordinateur pour affichage via **UART**.

#### Rôle du Master

1. **Configuration du Slave** :
   - Le master initialise la configuration du slave (fréquence d'envoi des données, configuration des satellites, etc.) via des **SDOs**.
   - Il envoie les paramètres relatifs aux satellites et aux distances via des messages **CANopen**.

2. **Communication avec le Slave** :
   - La communication avec le slave se fait principalement via des **PDOs** (Process Data Objects) pour l'échange de données en temps réel. Le master reçoit les données de position calculées du train.

3. **Gestion de la Configuration de la Maquette** :
   - Le master dispose d'une interface graphique pour configurer dynamiquement les positions des satellites, la vitesse du train, et la gestion des aiguillages.

4. **Envoi des Données à l'Ordinateur** :
   - Les positions calculées par le slave sont envoyées au PC via **UART** pour affichage graphique.

#### Fonctionnement du GUI :
Le GUI permet à l'utilisateur de configurer dynamiquement :
- Les positions des satellites.
- La vitesse du train.
- La gestion des aiguillages (CS3).

Des commandes sont envoyées via **CANopen** pour mettre à jour les configurations sur le slave.

---

### Slave

Le **slave** est responsable de la trilatération et de l'envoi des données de position via **CANopen**. Il est situé sur un microcontrôleur **LPC1769**.

#### Rôle du Slave
- Effectue la trilatération des distances mesurées par les capteurs.
- Gère la communication avec le master via **CANopen** pour l'envoi des positions calculées via **PDOs** et la réception des commandes de configuration via **SDOs**.

#### Gestion du Dictionnaire d'Objets (Object Dictionary)
Le **dictionnaire d'objets** du slave est une structure qui gère les paramètres échangés entre le master et le slave. Il inclut :
- **Node ID** : Identifiant unique du nœud.
- **Fréquence d'envoi des mesures**.
- **Positions des Satellites** : Coordonnées des capteurs, modifiables dynamiquement.
- **GPIO Configuration** : Broches utilisées pour la gestion des signaux.

#### Processus de Configuration et Communication avec le Master

1. **Heartbeat** : Le slave envoie un signal pour indiquer sa disponibilité.
2. **Configuration Initiale** : Le master configure le slave via des **SDOs**.
3. **Mode Opérationnel** : Après configuration, le slave envoie des **PDOs** avec les données de position à la fréquence définie.
4. **Mise à jour dynamique des positions des satellites** : Le slave met à jour ses positions de manière dynamique via des **SDOs**.

---
