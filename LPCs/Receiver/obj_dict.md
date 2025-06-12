| Index     | Sub-Index | Nom                            | Type     | Accès | Valeur par défaut | Description                              |
|-----------|-----------|---------------------------------|----------|-------|--------------------|------------------------------------------|
| 0x2000    | 0x00      | Node ID                         | uint8    | RW    | 0x42               | Identifiant du nœud CAN                  |
| 0x2001    | 0x00      | Fréquence d'envoi (Hz)          | uint16   | RW    | 2                  | Fréquence d'envoi des mesures            |
| 0x2100    | 0x01      | Pos X satellite 0 (cm)          | int16 (Q14.1)    | R/W   | 73.5               | Position X du satellite 0                |
|           | 0x02      | Pos Y satellite 0 (cm)          | int16 (Q14.1)    | R/W   | 69.5               | Position Y du satellite 0                |
|           | 0x03      | Trigger pin satellite 0         | uint32    | RW    | 27                 | Numéro de GPIO trigger                   |
|           | 0x04      | Echo pin satellite 0            | uint32    | RW    | 28                 | Numéro de GPIO echo                      |
| 0x2101    | 0x01      | Pos X satellite 1 (cm)          | int16 (Q14.1)    | R/W   | 8.5                | Position X du satellite 1                |
|           | 0x02      | Pos Y satellite 1 (cm)          | int16 (Q14.1)    | R/W   | 75                 | Position Y du satellite 1                |
|           | 0x03      | Trigger pin satellite 1         | uint32    | RW    | 21                 | Numéro de GPIO trigger                   |
|           | 0x04      | Echo pin satellite 1            | uint32    | RW    | 0                  | Numéro de GPIO echo                      |
| 0x2102    | 0x01      | Pos X satellite 2 (cm)          | int16 (Q14.1)    | R/W   | 40.5               | Position X du satellite 2                |
|           | 0x02      | Pos Y satellite 2 (cm)          | int16 (Q14.1)    | R/W   | 12.5               | Position Y du satellite 2                |
|           | 0x03      | Trigger pin satellite 2         | uint32    | RW    | 22                 | Numéro de GPIO trigger                   |
|           | 0x04      | Echo pin satellite 2            | uint32    | RW    | 0                  | Numéro de GPIO echo                      |
| 0x2103    | 0x01      | Pos X satellite 3 (cm)          | int16 (Q14.1)    | R/W   | 112                | Position X du satellite 3                |
|           | 0x02      | Pos Y satellite 3 (cm)          | int16 (Q14.1)    | R/W   | 13.5               | Position Y du satellite 3                |
|           | 0x03      | Trigger pin satellite 3         | uint32    | RW    | 3                  | Numéro de GPIO trigger                   |
|           | 0x04      | Echo pin satellite 3            | uint32    | RW    | 0                  | Numéro de GPIO echo                      |
| 0x2104    | 0x01      | Pos X satellite 4 (cm)          | int16 (Q14.1)    | R/W   | 143                | Position X du satellite 4                |
|           | 0x02      | Pos Y satellite 4 (cm)          | int16 (Q14.1)    | R/W   | 74                 | Position Y du satellite 4                |
|           | 0x03      | Trigger pin satellite 4         | uint32    | RW    | 26                 | Numéro de GPIO trigger                   |
|           | 0x04      | Echo pin satellite 4            | uint32    | RW    | 0                  | Numéro de GPIO echo                      |
| 0x2105    | 0x01      | Pos X satellite 5 (cm)          | int16 (Q14.1)    | R/W   | 109                | Position X du satellite 5                |
|           | 0x02      | Pos Y satellite 5 (cm)          | int16 (Q14.1)    | R/W   | 131                | Position Y du satellite 5                |
|           | 0x03      | Trigger pin satellite 5         | uint32    | RW    | 2                  | Numéro de GPIO trigger                   |
|           | 0x04      | Echo pin satellite 5            | uint32    | RW    | 0                  | Numéro de GPIO echo                      |
