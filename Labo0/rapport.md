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
$$
x = \frac{c_1 \times b_2 - c_2 \times b_1}{\Delta}
$$
$$
y = \frac{a_1 \times c_2 - a_2 \times c_1}{\Delta}
$$

### Résultat

Les valeurs de $ x $ et $ y $ obtenues sont les coordonnées estimées du point inconnu, c'est-à-dire la position du train. Ces calculs sont effectués en temps réel, permettant ainsi de suivre avec précision la position du train sur la maquette.

---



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

- **Transceivers CAN** : Nous avons également installé des **transceivers CAN** de la carte **myLab 2**. Ces transceivers permettent de gérer les échanges de données entre le microcontrôleur et le système maître, tout en assurant une communication rapide et fiable sur le bus CAN. Chaque capteur est connecté via CAN pour transmettre les mesures de distance au microcontrôleur.

### Relier les capteurs au microcontrôleur

Chaque capteur à ultrasons est relié au microcontrôleur. Cela permet au microcontrôleur de recevoir les distances mesurées par les capteurs et de les utiliser dans le calcul de la position du train. Le microcontrôleur envoie ensuite au master par CAN la position calculée du train.


---

## Système et Implémentation

### Master

Le master, situé au sol, joue un rôle central dans la gestion de la communication et du contrôle du système. Il utilise le CANopen pour gérer le slave (le microcontrôleur LPC1769) ainsi que les ports CAN de la myLab2.

Le master :
- Configure le slave pour la gestion des paramètres nécessaires au fonctionnement du système.
- Reçoit les données calculées par le slave. Ces données, basées sur les distances mesurées par les capteurs, sont envoyées en utilisant les PDOs (Process Data Objects).
- Gère la CS3 en envoyant des messages CAN, en dehors du protocole CANopen, le tout via une GUI.

Une fois que le master reçoit les positions calculées par le slave, il transmet ces données vers l'ordinateur via UART, afin que l'interface graphique puisse afficher les résultats.

Le GUI du master permet de conigurer de nouvelle postions pour les satellites, de configurer la vitesse du train et l'ouverture et fermeture des 15 aiguallages. En appuyant sur le bouton cela envoie le message can necessaire, donc si cest le mode configurations satellites cest un sdo sion cest un messge can simple pour la cs3.

### Slave

Le slave, basé sur un microcontrôleur **LPC1769**, est responsable du calcul de la position du train à partir des données collectées par les capteurs à ultrasons via une méthode de trilatération.

#### Rôle du slave
Il fonctionne avec un dictionnaire d'objets **CANopen** pour configurer dynamiquement les paramètres de fonctionnement.

##### Fonctionnement du dictionnaire d'objets (Object Dictionary)

Le slave utilise un dictionnaire d'objets structuré pour gérer les configurations des satellites (capteurs à ultrasons) et autres paramètres nécessaires au bon fonctionnement du système. Voici le dictionnaire d'objets du slave :

![](obj_dict.png)

Chaque satellite (capteur à ultrasons) possède des informations de configuration comme sa position et les broches GPIO associées pour le déclenchement et la réception des signaux. Ces données sont envoyées au master par le biais de **SDOs** (Service Data Objects) lors de la phase de configuration.

#### Processus de Configuration et Communication avec le Master
1. **Heartbeat** : Le slave envoie un signal de "heartbeat" pour indiquer son statut (pré-opérationnel ou opérationnel).
2. **Configuration du Slave** : Lorsqu'un statut "pré-opérationnel" est reçu par le master, ce dernier commence la configuration en envoyant les paramètres du dictionnaire à l'exception du **Node ID**. Une fois la configuration terminée, le slave passe en mode **opérationnel** après avoir reçu une demande NMT (Network Management) du master.
3. **Mise en Mode Opérationnel** : Une fois en mode opérationnel, il commence à envoyer des **PDOs** à la fréquence spécifiée dans son dictionnaire d'objets. Les **PDOs** contiennent les positions calculées des satellites.

#### Gestion Dynamique des Positions des Satellites
Le slave possède deux tableaux :
- Un tableau pour **la configuration des broches GPIO**
- Un tableau pour **les positions des satellites**

Le premier tableau est copier une seul fois lorsque la configuration est termine puisque  dans aucun cas le master peut communiquer un changement sur ces parametres.
Tant dis que le second tableua est modifie à chaque envoie de nouvelle position puisuque le gui du master permet de chnger les postions des satellites et denvoyer un sdo
Lorsqu'une nouvelle position est reçue pour un satellite donné, cette position est intégrée à la fois dans le dictionnaire d'objets et dans le tableau de positions, sans avoir besoin de relire le dictionnaire complet. Cela permet d’optimiser l’accès aux données et d'éviter des accès répétitifs au dictionnaire.

Ainsi, à chaque fois qu’un **PDO** est envoyé, le slave travaille avec les informations actuelles des positions des satellites. Les données de position sont envoyées à la fréquence définie dans le dictionnaire, et le master les reçoit pour les afficher sur le PC.


### PC

L'ordinateur joue un rôle de réception des données et d'affichage. Une fois que le master envoie les données de position, elles sont envoyées à l'ordinateur via UART. Le programme Python sur le PC reçoit ces données et les affiche sous forme de trajectoires graphiques.

Le PC :
- Reçoit les données de position du master via UART.
- Affiche les données graphiquement, en traçant les trajets du train en temps réel à l'aide de Python et de Matplotlib.
- Permet à l'utilisateur de visualiser la position du train et d'analyser son déplacement sur la maquette.

### Communication entre les composants

- **Master <-> Slave** : La communication se fait via CANopen, où le master configure le slave via SDO et reçoit les données calculées via PDO.
- **Master <-> PC** : La communication se fait via UART, permettant de transmettre les positions calculées pour affichage sur l'interface graphique du PC.


---

## Conclusion



---
