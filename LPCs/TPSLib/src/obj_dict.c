/*
 * obj_dict.c
 *
 *  Created on: Apr 25, 2025
 *      Author: rofyrs
 */

#include "obj_dict.h"

od_entry_t *get_entry(od_tab_t *object_dictionary, uint16_t index, uint8_t subindex) {
    for (int i = 0; i < object_dictionary->current_size; i++) {
        if (object_dictionary->tab[i].index == index &&
            object_dictionary->tab[i].subIdx == subindex) {
            return &object_dictionary->tab[i];
        }
    }
    return NULL;
}

bool add_entry(od_tab_t *object_dictionary, uint16_t index, uint8_t subindex, uint8_t data_size, uint8_t access, bool is_signed, void *data) {
    if (object_dictionary->current_size >= OD_SIZE)
        return false;

    od_entry_t entry = {index, subindex, data_size, access, is_signed};

    if (is_signed){
        switch (data_size) {
            case 1:
                entry.value.i_val = *(int8_t*)data;
                break;
            case 2:
            	entry.value.i_val = *(int16_t*)data;
                break;
            case 4:
            	entry.value.i_val = *(int32_t*)data;
                break;
            default:
                break;
        }
    }
    else{
        switch (data_size) {
            case 1:
                entry.value.u_val = *(uint8_t*)data;
                break;
            case 2:
            	entry.value.u_val = *(uint16_t*)data;
                break;
            case 4:
            	entry.value.u_val = *(uint32_t*)data;
                break;
            default:
                return false;
        }
    }

    object_dictionary->tab[object_dictionary->current_size++] = entry;
    return true;
}

bool update_entry_value(od_entry_t *entry, void *new_value, bool override_ro){
    if (entry == NULL || (entry->access == OD_ACCESS_RO && !override_ro))
        return false;

    if (entry->is_signed){
        switch (entry->size) {
            case 1:
                entry->value.i_val = *(int8_t*)new_value;
                break;
            case 2:
            	entry->value.i_val = *(int16_t*)new_value;
                break;
            case 4:
            	entry->value.i_val = *(int32_t*)new_value;
                break;
            default:
                break;
        }
    }
    else{
        switch (entry->size) {
            case 1:
                entry->value.u_val = *(uint8_t*)new_value;
                break;
            case 2:
            	entry->value.u_val = *(uint16_t*)new_value;
                break;
            case 4:
            	entry->value.u_val = *(uint32_t*)new_value;
                break;
            default:
                return false;
        }
    }
    return true;
}

bool master_update_entry(od_entry_t *entry, void *new_value) {
    return update_entry_value(entry, new_value, false);
}

bool slave_update_entry(od_entry_t *entry, void *new_value) {
    return update_entry_value(entry, new_value, true);
}

void *get_entry_value(od_entry_t *entry){
	if ((NULL == entry) || (entry->access != OD_ACCESS_WO)){
		if (entry->is_signed)
			return (void *)(&entry->value.i_val);
		return (void *)(&entry->value.u_val);
	}
	return NULL;
}
