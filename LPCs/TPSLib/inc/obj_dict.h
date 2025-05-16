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

#define OD_SIZE 5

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
