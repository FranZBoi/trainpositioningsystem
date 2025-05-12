# Allumage console

0          00        0   67 60     5     00 00 00 00   01
Prio  | Command | Resp | Hash |    DLC  | UID        | Sub command

0          00       1    53 13   5        63 73 AF 92   01
Prio  | Command | Resp | Hash |    DLC  | UID         | Sub command

0        00         1    53 13      5     00 00 00 00   01
Prio  | Command | Resp | Hash |    DLC  | UID         | Sub command

0        006             67 60   6       00 00 00 00     00 01
Prio  | Command | Resp | Hash |    DLC  | UID         | Sub command


# Vitesse du train cansend can0 00086760#000000480FFF

0         008            67 60       6    00 00 00 48   00 02
Prio  | Command | Resp | Hash |    DLC  | UID         | Sub command


0        008       1     53 13   6         00 00 00 48   00 02
Prio  | Command | Resp | Hash |    DLC  | UID         | Sub command


# Changement de sens

0        00        0     67 60    5       00 00 00 48    03
Prio  | Command | Resp | Hash |    DLC  | UID         | Sub command

0        009       1     67 60    5        00 00 00 48   02
Prio  | Command | Resp | Hash |    DLC  | UID         | Sub command

0        00       1      53 13    5        00 00 00 48   03
Prio  | Command | Resp | Hash |    DLC  | UID         | Sub command

0       00a       1      53 13   5         00 00 00 48   02
Prio  | Command | Resp | Hash |    DLC  | UID         | Sub command


0000 |  0000 1011 | 0 | 0110 0111 0110 0000

can0  00166760   [6]  00000000 00000000 00110000 00000000 00000001 00000001
  can0  00175313   [6]  00000000 00000000 00110000 00000000 00000001 00000001
  can0  00166760   [6]  00000000 00000000 00110000 00000000 00000001 00000000
  can0  00175313   [6]  00000000 00000000 00110000 00000000 00000001 00000000

  can0  00166760   [6]  00 00 30 00 00 01
  can0  00175313   [6]  00 00 30 00 00 01
  can0  00006760   [8]  00 00 00 00 20 13 0E 3C
  can0  00166760   [6]  00 00 30 00 00 00
  can0  00175313   [6]  00 00 30 00 00 00


00166760

000 (0 000) (0 000 1 011) 0 0110 0111 0110 0000 [6]

On recoit 32 bits mais le packet est de 29 bits donc il ya 3 bits de paddings au debut


00004711#0000000001

0000 0000 0000 0000 0100 0111 0001 0001 # 0000 0000 0000 0000 0000 0000 0000 0000 0000 0001

000(0 000 0)

00086760#000000480FFF

000(0 000)(0 0000 100)0

Aiguillage A1 (address 1)

Active l'aiguillage: 00166760#000030000101
Désactive l'aiguillage: 00166760#000030000001

A2:

Active l'aiguillage: 00166760#000030010101
Desactive l'aiguillage: 00166760#000030010001

B1

Active l'aiguillage: 00166760#000030040101
Desactive l'aiguillage: 00166760#000030040001

D2:

Gauche
Priority   Command   Hash             Id-Local     Position    Courant
00           16      6760             0000 300E         01          01 | 00166760#0000300E0101
00           16      6760             0000 300E         01          00 | 00166760#0000300E0100
00           16      6760             0000 300D         00          01 | 00166760#0000300D0001
00           16      6760             0000 300D         00          00 | 00166760#0000300D0000

Milieu
Priority   Command   Hash             Id-Local     Position    Courant
00           16      6760             0000 300E         01          01 | 00166760#0000300E0101
00           16      6760             0000 300E         01          00 | 00166760#0000300E0100
00           16      6760             0000 300D         01          01 | 00166760#0000300D0101
00           16      6760             0000 300D         01          00 | 00166760#0000300D0100

Droit
00           16      6760             0000 300D         01          01 | 00166760#0000300D0101
00           16      6760             0000 300D         01          00 | 00166760#0000300D0100
00           16      6760             0000 300E         00          01 | 00166760#0000300E0001
00           16      6760             0000 300E         00          00 | 00166760#0000300E0000






  Priority   Command   Hash            Id-Local     Position    Courant
    00         16      6760  #        0000 3000          01         01 | A1 (address 1)
    00         16      6760  #        0000 3001          01         01 | A2 (address 2)
    00         16      6760  #        0000 3004          01         01 | B1 (address 5)
    00         16      6760  #        0000 3008          01         01 | C1 (address 9)

00166760#0000   3000          00         01 | A1 (address 1)
00166760#0000   3001          00         01 | A2 (address 2)
00166760#0000   3004          00         01 | B1 (address 5)




