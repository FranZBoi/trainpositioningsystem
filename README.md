# Train Positioning System (TPS)

Un « GPS » à l'échelle d'une maquette ferroviaire : la position d'un train est calculée en temps réel par
**trilatération ultrason**, transmise sur un **bus CAN (CANopen)** et affichée en direct sur un PC.

<p align="center">
  <img src="media/train.jpg" alt="Wagon équipé de l'émetteur ultrason" width="49%">
  <img src="media/satellites.jpg" alt="Capteurs récepteurs fixés au plafond" width="49%">
  <br><em>À gauche : le wagon qui porte l'émetteur ultrason. À droite : les 6 « satellites » récepteurs fixés au plafond.</em>
</p>

📄 **[Rapport (PDF)](rapport/Rapport.pdf)**

## Principe

1. Un émetteur ultrason, monté sur un wagon du train, envoie une impulsion.
2. Six récepteurs fixés au plafond, disposés en triangles équilatéraux au-dessus de la maquette, mesurent le temps
   de vol de l'impulsion grâce au SysTick d'un LPC1769. Chaque temps donne une distance (d = v × t).
3. Le microcontrôleur calcule la position du train par **trilatération** : il linéarise les équations des cercles,
   puis résout le système par la méthode de Cramer.
4. La position est envoyée au master en **PDO CANopen**, puis au PC par UART, où un programme Python
   l'affiche sur une photo de la maquette.

Les capteurs utilisés sont des RCWL-1601 modifiés : un capot imprimé en 3D et doublé d'aluminium bouche
l'émetteur ou le récepteur selon le rôle du capteur.

## Architecture

```mermaid
flowchart LR
    T["Émetteur ultrason<br/>(sur le train)"] -. impulsion .-> S["6 récepteurs<br/>au plafond"]
    S --> R["LPC1769 Receiver<br/>(slave CANopen)<br/>temps de vol + trilatération"]
    R -- "PDO : position" --> M["LPC1769 Master<br/>GUI sur LCD"]
    M -- "SDO / NMT : configuration" --> R
    M -- "CAN : vitesse, aiguillages" --> CS3["Centrale CS3<br/>(maquette)"]
    M -- UART --> PC["PC : tracker Python<br/>(Matplotlib)"]
```

- **Slave générique** : au démarrage, le Receiver ne connaît rien de la maquette. Le master lui envoie la position
  des satellites, la fréquence de mesure et les broches GPIO par SDO, puis le démarre (NMT START). Les positions
  peuvent être modifiées à chaud.
- **Gestion des états par Heartbeat** : si le master redémarre et que le slave est déjà OPERATIONAL, il reprend
  directement la réception des positions.
- **Master** : interface sur écran LCD pour configurer les satellites, piloter la vitesse du train et les
  aiguillages via la centrale CS3, et relayer les positions au PC.
- **Tracker Python** : affichage en temps réel des positions sur une photo de la maquette, avec tracé de la
  trajectoire et état FOUND / LOST.

## Limites et suite

La synchronisation entre l'émetteur et les récepteurs passe par un **fil** entre le train et le microcontrôleur :
sans elle, les distances mesurées n'étaient pas cohérentes. Le système fonctionne, mais il n'est pas entièrement sans fil.
Une locomotive sans fil avait été préparée pour la suite :

<p align="center"><img src="media/loco_wireless.jpg" alt="Prototype de locomotive sans fil" width="300"></p>

## Structure

| Dossier | Contenu |
|---|---|
| `LPCs/Receiver/` | Slave CANopen : mesure des temps de vol et trilatération (`trilateration.c`) |
| `LPCs/Master/` | Master CANopen : GUI LCD, configuration du slave, pilotage de la CS3, relais UART |
| `LPCs/Sender/` | Déclenchement de l'émetteur ultrason |
| `LPCs/TPSLib/` | Bibliothèque commune : CAN, CANopen, dictionnaire d'objets, capteurs RCWL, UART, LCD, FIFO |
| `LPCs/TestingProject/` | Programmes de test des capteurs et de l'UART |
| `maths/` | Prototypes de trilatération en Python et en C, dont une approche TDOA |
| `tracker/` | Visualisation Python en temps réel |
| `test_command/` | Outil de test des trames CAN de la CS3 |
| `docs/` | Brochages (draw.io) et liens vers les datasheets des capteurs |
| `rapport/` | Rapport (sources Markdown, images et PDF) |

## Utilisation

Les firmwares sont des projets **MCUXpresso** pour la carte LPCXpresso LPC1769 (dossier `LPCs/`).

Pour le tracker :

```bash
pip install -r tracker/requirements.txt
python tracker/main.py /dev/ttyUSB0   # avec le master branché en UART
python tracker/main.py --test         # mode démo avec des points aléatoires
```

## Auteurs

Projet de systèmes embarqués, HEPIA (HES-SO Genève), 2025.

| Auteur | Partie principale |
|---|---|
| **Tom Andrivet** | Bibliothèque bas niveau (CAN, CANopen, UART, LCD), pilotes des capteurs RCWL, envoi des positions par PDO et tracker Python |
| **Aymeric Gros** | Dictionnaire d'objets et configuration dynamique CANopen (SDO, Heartbeat), interface du master, communication avec la CS3 |
| **Francesco Corvaglia** | Trilatération : prototypes en Python (approches vectorielle et TDOA) puis implémentation en C sur le Receiver, pour un nombre quelconque de satellites |
