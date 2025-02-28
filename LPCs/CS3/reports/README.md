# Commandes CAN pour le Système Märklin

Ce document présente une vue d'ensemble des commandes CAN essentielles pour le contrôle des trains et des aiguillages sur une installation Märklin. Il détaille les commandes permettant de démarrer et arrêter le train, de contrôler la direction et la vitesse, ainsi que de gérer les accessoires (aiguillages, éclairages, etc.).

## Format des Messages CAN

Les messages CAN suivent un format spécifique où chaque message est composé d'une **Meldungskennung** (ID de message), d'une **Priorité**, d'un **Commande**, d'une **Réponse**, et de **Données**. Le format de chaque message est structuré comme suit :

- **Meldungskennung (ID de message)** : Cette partie contient l'ID du message CAN.
- **Priorité (Prio)** : Ce champ détermine la priorité de la commande sur le bus CAN.
- **Commande (Command)** : Le code correspondant à la commande à exécuter.
- **Réponse (Response)** : Indique si la commande est une demande ou une réponse.
- **Données (Data)** : Contient les informations supplémentaires nécessaires pour exécuter la commande.

## Liste des Commandes Importantes

### 1. **System Stopp (0x00)**
- **Description** : Arrête immédiatement le système.
- **DLC** : 5
- **Utilisation** : Cette commande est utilisée pour stopper le système en cas d'urgence ou de besoin de mise à l'arrêt rapide.

### 2. **System Go (0x01)**
- **Description** : Démarre le système.
- **DLC** : 5
- **Utilisation** : Permet de démarrer le train ou de lancer l'exécution normale après un arrêt.

### 3. **System Halt (0x02)**
- **Description** : Arrêt contrôlé du système.
- **DLC** : 5
- **Utilisation** : Commande utilisée pour un arrêt planifié, différent du **System Stopp** qui est plus immédiat.

### 4. **Lok Geschwindigkeit (0x04)**
- **Description** : Change la vitesse d'un train.
- **DLC** : 4, 6
- **Utilisation** : Commande pour régler la vitesse d'un train, avec la possibilité de définir des valeurs précises pour la vitesse.

### 5. **Lok Richtung (0x05)**
- **Description** : Change la direction d'un train.
- **DLC** : 4, 5
- **Utilisation** : Permet d'inverser la direction du train, essentiel pour les manœuvres.

### 6. **Zubehör Schalten (0x0B)**
- **Description** : Commande pour activer ou désactiver un accessoire (aiguillage, signal, etc.).
- **DLC** : 6, 8
- **Utilisation** : Cette commande permet de contrôler les accessoires tels que les aiguillages et autres éléments de la voie.

### 7. **S88 Polling (Feedback) (0x10)**
- **Description** : Demande l'état des capteurs ou retours d'information.
- **DLC** : 5, 6, 7, 8
- **Utilisation** : Utilisée pour vérifier l'état des capteurs, essentiel pour les systèmes de rétroaction (feedback).

### 8. **Read Config (0x07)**
- **Description** : Lit la configuration du système.
- **DLC** : 6, 7
- **Utilisation** : Permet de lire les paramètres de configuration du système pour les ajustements nécessaires.

### 9. **Write Config (0x08)**
- **Description** : Écrit la configuration du système.
- **DLC** : 8
- **Utilisation** : Permet d'écrire ou de modifier la configuration du système pour ajuster le comportement des trains ou des accessoires.

---

## Détails Techniques du Protocole CAN

Le protocole CAN (Controller Area Network) est utilisé pour la communication entre les différents dispositifs du système. 
Il utilise un bus de communication à 250 Kbps et peut gérer jusqu'à 100 mètres de câblage. Les messages sont envoyés sous forme de trames CAN, chaque trame ayant une longueur fixe ou variable selon la commande.

