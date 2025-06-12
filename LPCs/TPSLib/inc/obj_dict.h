/*
 * obj_dict.h
 *
 *  Created on: Apr 25, 2025
 *      Author: rofyrs
*/

#ifndef OBJ_DICT_H_
#define OBJ_DICT_H_

#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>
#include <limits.h>

#define USE_DEFAULT_SAT_CONFIG 0

#define NB_SATELLITE 6 // same macro on Receiver...

#define OD_SIZE 2 + (NB_SATELLITE * 4)  // 1 Node ID + 1 Freq + 6*4 satellites = 26

#define INDEX_NODE_ID 0x2000
#define INDEX_FREQ     0x2001

#define INDEX_SAT0     0x2100
#define INDEX_SAT1     0x2101
#define INDEX_SAT2     0x2102
#define INDEX_SAT3     0x2103
#define INDEX_SAT4     0x2104
#define INDEX_SAT5     0x2105

#define SUBIDX_POS_X   0x01
#define SUBIDX_POS_Y   0x02
#define SUBIDX_TRIGGER 0x03
#define SUBIDX_ECHO    0x04

#define SIZE_ID 1
#define SIZE_POS 2
#define SIZE_FREQ 2
#define SIZE_PIN 4

#define SIGNE_POS true
#define SIGNE_PIN false
#define SIGNE_FREQ false
#define SIGNE_NODE_ID false

#if USE_DEFAULT_SAT_CONFIG

// === SATELLITE 0 ===
#define SAT0_POS_X   73.5
#define SAT0_POS_Y   69.5
#define SAT0_TRIG    27.0
#define SAT0_ECHO    28.0

// === SATELLITE 1 ===
#define SAT1_POS_X   8.5
#define SAT1_POS_Y   75.0
#define SAT1_TRIG    21.0
#define SAT1_ECHO    0.0

// === SATELLITE 2 ===
#define SAT2_POS_X   40.5
#define SAT2_POS_Y   12.5
#define SAT2_TRIG    22.0
#define SAT2_ECHO    0.0

// === SATELLITE 3 ===
#define SAT3_POS_X   112.0
#define SAT3_POS_Y   13.5
#define SAT3_TRIG    3.0
#define SAT3_ECHO    0.0

// === SATELLITE 4 ===
#define SAT4_POS_X   143.0
#define SAT4_POS_Y   74.0
#define SAT4_TRIG    26.0
#define SAT4_ECHO    0.0

// === SATELLITE 5 ===
#define SAT5_POS_X   109.0
#define SAT5_POS_Y   131.0
#define SAT5_TRIG    2.0
#define SAT5_ECHO    0.0

#endif

#define OD_ACCESS_RO 0x01  // Read only
#define OD_ACCESS_WO 0x02  // Write only
#define OD_ACCESS_RW 0x03  // Read and write

typedef union {
	uint8_t  data[4]; // Envoie SDO
    int32_t i_val;    // Valeur signée
    uint32_t u_val;   // Valeur non signée
} od_value_t;

// Structure pour une entrée du dictionnaire d'objets
typedef struct {
    uint16_t index;     // Index de l'objet
    uint8_t subIdx;     // Sous-index
    uint8_t size;       // Taille en octets (1, 2 ou 4)
    uint8_t access;     // Type d'accès (RO, RW)
    bool is_signed;     // Indique si la valeur est signée
    od_value_t value;   // Valeurs possibles
} od_entry_t;

typedef struct {
    od_entry_t tab[OD_SIZE];
    uint8_t current_size;
} od_tab_t;

od_entry_t *get_entry(od_tab_t *object_dictionary, uint16_t index, uint8_t subindex);
bool add_entry(od_tab_t *object_dictionary, uint16_t index, uint8_t subindex, uint8_t data_size, uint8_t access, bool is_signed, void *data);
bool master_update_entry(od_entry_t *entry, void *new_value);
bool slave_update_entry(od_entry_t *entry, void *new_value);
void *get_entry_value(od_entry_t *entry);

#endif /* OBJ_DICT_H_ */
