/*
 * callback.c
 *
 *  Created on: Mar 29, 2025
 *      Author: tomandrivet
 */
#include <callback.h>
#include <string.h>

struct callback_store_t callbacks[CALLBACK_SIZE];
uint32_t callbacks_index = 0;

void callback_register(callback_type type, callback_t callback) {
	callbacks[callbacks_index].type = type;
	callbacks[callbacks_index].callback = callback;
	callbacks[callbacks_index].flag = 0;
	for (uint32_t i = 0; i < CONTEXT_SIZE; i++) {
		callbacks[callbacks_index].ctx_data[i] = 0;
	}
	callbacks[callbacks_index].ctx_data_len = 0;

	callbacks_index++;
}

void callback_trigger(callback_type type, uint32_t flag, void *data, uint32_t data_len) {
	for (uint32_t i = 0; i < callbacks_index; i++) {
		if(callbacks[i].type == type) {
			callbacks[i].flag = flag;
			memcpy(callbacks[i].ctx_data, data, data_len);
			callbacks[i].ctx_data_len = data_len;
		}
	}
}

void callback_manage(void) {
	for (uint32_t i = 0; i < callbacks_index; i++) {
		if(callbacks[i].flag) {
			callbacks[i].callback(callbacks[i].flag, (void *)callbacks[i].ctx_data, callbacks[i].ctx_data_len);
		}
	}
}

void callback_ack_flag_func(callback_type type, uint32_t flag, callback_t callback) {
	for (uint32_t i = 0; i < callbacks_index; i++) {
		if(callbacks[i].type == type && callbacks[i].flag == flag && (callback == NULL || callbacks[i].callback == callback)) {
			callbacks[i].flag = 0;
		}
	}
}

void callback_ack_flag(callback_type type, uint32_t flag) {
	callback_ack_flag_func(type, flag, NULL);
}


void callback_ack(callback_type type) {
	callback_ack_flag(type, 1);
}
