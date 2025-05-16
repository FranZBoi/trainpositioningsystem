/*
 * callback.h
 *
 *  Created on: Mar 29, 2025
 *      Author: tomandrivet
 */

#ifndef CALLBACK_H_
#define CALLBACK_H_

#include <stdint.h>

#define CALLBACK_SIZE 32
#define CONTEXT_SIZE 64

typedef enum {
	CAN_CALLBACK,
	UART_CALLBACK,
	CANOPEN_GENERAL_CALLBACK,
	CANOPEN_SDO_CALLBACK,
	CANOPEN_PDO_CALLBACK,
	CANOPEN_HEARTBEAT_CALLBACK,
	CANOPEN_NMT_CALLBACK,
	TIMER0_MR0_CALLBACK,
	TIMER1_MR0_CALLBACK,
	BUTTON_A_RISE_CALLBACK,
	BUTTON_A_FALL_CALLBACK,
	BUTTON_B_RISE_CALLBACK,
	BUTTON_B_FALL_CALLBACK,
} callback_type;

typedef void (*callback_t)(uint32_t flag, void *data, uint32_t data_len);

struct callback_store_t {
	callback_type type;
	callback_t callback;
	volatile uint32_t flag;
	uint8_t ctx_data[CONTEXT_SIZE];
	uint32_t ctx_data_len;
};

// Register a callback function for a specific type
void callback_register(callback_type type, callback_t callback);

// Trigger callbacks of a given type with flag and data payload
void callback_trigger(callback_type type, uint32_t flag, void *data, uint32_t data_len);

// Process and execute any pending callback events
void callback_manage(void);

// Acknowledge a callback with a specific type, flag and callback function
void callback_ack_flag_func(callback_type type, uint32_t flag, callback_t callback);

// Acknowledge all callbacks registered for a type with a specific flag
void callback_ack_flag(callback_type type, uint32_t flag);

// Acknowledge all callbacks registered for a type with flag 1
void callback_ack(callback_type type);

#endif /* CALLBACK_H_ */
