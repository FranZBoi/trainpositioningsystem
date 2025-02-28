# 2. Commandes CAN - Système Märklin

Ce document fournit une explication détaillée des commandes système utilisées dans les installations Märklin pour contrôler le système, notamment les trains et les accessoires.

## 2.1 Befehl: **System Stopp (0x00)**

### Description
La commande **System Stopp** arrête le fonctionnement du **Gleis Format Prozessor** (processeur de format de voie). Après cette commande, aucune énergie électrique n'est fournie aux voies. Les vitesses et les paramètres de fonction restent toutefois mémorisés, ce qui permet une reprise ultérieure avec les mêmes paramètres après un redémarrage.

![alt text](figs/image.png)

### Format du Message
- **Prio** : 2+2 bits
- **Command** : 8 bits
- **Response** : 1 bit
- **Hash** : 16 bits
- **DLC** : 4 bits
- **D-Byte 0 à D-Byte 7** : Correspond aux données supplémentaires, dont la **UID de l'appareil cible** et le **sub-CMD**.

### Exemple
`00004711 5 00 00 00 00 00` Stop à tous 
`00004711 5 43 53 32 08 00` Stop à un participant spécifique (CS2 avec SNr. 08)


### Réponse
La réponse sera le même message avec le bit de réponse (`Response Bit`) activé.

### Particularités
- **Graphical User Interface** déclenche toujours la commande **System Stopp**.
- Aucun signal d'arrêt d'urgence (Fahrstufe 0 ou Nothalt) n'est envoyé.
- Après la commande **System Go**, toutes les locomotives reprendront leur fonctionnement selon les paramètres précédents.

---

## 2.2 Befehl: **System Go (0x01)**

### Description
La commande **System Go** réactive le **Gleis Format Prozessor**, lui permettant de fournir à nouveau de l'énergie aux voies. Les précédents niveaux de vitesse et fonctions sauvegardés seront restaurés.

![alt text](figs/image-8.png)

### Format du Message
- **Prio** : 2+2 bits
- **Command** : 8 bits
- **Response** : 1 bit
- **Hash** : 16 bits
- **DLC** : 4 bits
- **D-Byte 0 à D-Byte 7** : Contient la **UID de l'appareil cible** et le **sub-CMD**.

### Exemple
`00004711 5 00 00 00 00 02` Halt à tous 
`00004711 5 43 53 32 08 02` Halt à un participant spécifique (CS2 avec SNr. 04)


### Réponse
La réponse sera le même message avec le bit de réponse (`Response Bit`) activé.

### Particularités
- **Graphical User Interface** déclenche toujours la commande **System Halt**.
- Cette commande est utile pour l'arrêt contrôlé d'une installation.

---

## 2.5 Befehl: **Lok Zyklus beenden (0x04)**

### Description
La commande **Lok Zyklus beenden** supprime une locomotive de la liste de gestion du **Gleis Format Prozessor**, ce qui empêche toute communication ou réception de commandes pour cette locomotive. Elle sera réintégrée dans la gestion du système seulement après la mise en route ou une activation fonctionnelle.

![alt text](figs/image-1.png)

### Format du Message
- **Prio** : 2+2 bits
- **Command** : 8 bits
- **Response** : 1 bit
- **Hash** : 16 bits
- **DLC** : 4 bits
- **D-Byte 0 à D-Byte 7** : Contient la **Loc-ID** et le **sub-CMD**.

### Exemple
`00004711 5 00 00 00 48 04` Zyklus Fin MM2 72 
`00004711 5 00 00 C0 03 04` Zyklus Fin DCC Adr. 3 
`00004711 5 00 00 40 05 04` Zyklus Fin MFX SID 5 
`00004711 5 43 53 32 08 04` Zyklus Fin toutes les locomotives


### Réponse
La réponse sera le même message avec le bit de réponse (`Response Bit`) activé.

### Particularités
- **Graphical User Interface** déclenche toujours cette commande.
- Si la Loc-ID correspond à la **UID du Gleis Format Prozessor**, toute la table de gestion des locomotives est supprimée.

---

## 2.6 Befehl: **Lok Datenprotokoll (0x05)**

### Description
La commande **Lok Datenprotokoll** permet de modifier ou de sélectionner un sous-protocole de voie spécifique sans changer le protocole principal (MM2, DCC, etc.). Cela permet une configuration fine des modes de communication pour les locomotives et les décodeurs de fonctions.

![alt text](figs/image-2.png)

### Format du Message
- **Prio** : 2+2 bits
- **Command** : 8 bits
- **Response** : 1 bit
- **Hash** : 16 bits
- **DLC** : 4 bits
- **D-Byte 0 à D-Byte 7** : Contient la **Loc-ID** et le **sub-CMD**.

### Exemple
`00004711 6 00 00 C0 03 05 02` DCC Adr. 03 avec 126 vitesses

### Réponse
La réponse sera le même message avec le bit de réponse (`Response Bit`) activé. Si la **Loc-ID** est invalide, aucune réponse n'est envoyée.

### Particularités
- **Graphical User Interface** déclenche toujours cette commande.
- Cette commande permet de configurer le protocole de communication utilisé pour chaque locomotive sans modifier le protocole général.

---

# 2.12 Befehl: System Status

![alt text](figs/image-3.png)

- **Objectif**: Vérifier l'état d'un appareil spécifique.
- **Format**: La commande inclut un message avec les paramètres comme la priorité, le type de commande et la réponse.
  - **Exemple**: Si la demande est pour obtenir un "Status" d'un appareil avec une certaine UID et un numéro de canal, cela serait indiqué dans le message.
  - **Réponse**: Cela contient un retour avec les mesures ou un indicateur de succès ou d'échec selon les données spécifiques demandées.
- **Particularités**: La communication peut se faire en mode "broadcast", mais dans ce cas, elle ne permet pas d'identifier un appareil en particulier.

---

# 5.1 Befehl: S88 Polling

![alt text](figs/image-4.png)

- **Objectif**: Lire l'état des entrées sur un bus S88, en utilisant un mode de compatibilité avec les anciennes commandes.
- **Format**: Ce message inclut des informations comme l'UID de l'appareil et le nombre de modules S88 à interroger.
  - **Exemple**: Le message de demande interroge les états des 16 entrées d'un module S88.
  - **Réponse**: La réponse indiquera l'état des entrées pour chaque module.
- **Particularités**: Les réponses sont envoyées pour chaque module séparément. Ce mode est principalement destiné aux anciens systèmes S88, et peut ne pas être pertinent pour les nouveaux systèmes Märklin.

---

# 3.7 Befehl: Read Config

![alt text](figs/image-7.png)

- **Objectif**: Lire les valeurs de configuration (CV) d'un décodeur programmable.
- **Format**: Cette commande spécifie l'ID de la locomotive et l'index CV, ainsi que le nombre d'octets à lire.
  - **Exemple**: Une demande pourrait être formulée pour lire une configuration spécifique à partir d'un décodeur.
  - **Réponse**: Le décodeur renvoie les valeurs des CV demandées.
- **Particularités**: Le protocole détermine si le décodeur sera lu depuis le rail principal ou le rail de programmation. Les décodeurs peuvent ne pas accepter toutes les demandes selon leur type (DCC, MFX, SX1, etc.).

---

# 3.8 Befehl: Write Config


![alt text](figs/image-6.png)

- **Objectif**: Écrire des valeurs dans un décodeur programmable.
- **Format**: La commande comprend l'ID de la locomotive, l'index CV, et la valeur à écrire.
  - **Exemple**: Cette commande permet de changer des configurations telles que la vitesse maximale ou les paramètres spécifiques d'un décodeur.
  - **Réponse**: Le décodeur renverra une confirmation que la valeur a été écrite et éventuellement vérifiée.
- **Particularités**: Le résultat peut varier en fonction du protocole, et certaines erreurs peuvent être ignorées par les décodeurs qui ne supportent pas la lecture ou la vérification.

---

# Détails supplémentaires

- **Réponses et échecs**: Les commandes sont souvent suivies d'une confirmation ou d'un échec, avec des codes spécifiques pour chaque cas. Par exemple, un message d'échec avec DLC=6 indique l'absence de données ou une erreur dans la demande.
- **Séquencement**: Certaines commandes, comme "Write Config", nécessitent une réponse avant de pouvoir envoyer une nouvelle commande.

Ces commandes sont donc utilisées dans un environnement de contrôle ferroviaire, pour interroger ou configurer des dispositifs, lire des états, ou modifier des paramètres sur des décodeurs programmables. Elles sont typiques des protocoles utilisés dans les systèmes de contrôle de trains numériques comme ceux de Märklin.

