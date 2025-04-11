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