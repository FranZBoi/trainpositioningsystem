/*
 * can.h
 *
 *  Created on: Mar 21, 2025
 *      Author: tomandrivet
 */

#ifndef CAN_H_
#define CAN_H_

#include "LPC17xx.h"

#define CAN_WAIT_TIMEOUT 1000000 // in us

typedef struct {
uint32_t id;
uint8_t rtr;
uint8_t type; /* Ext/Std frame */
uint8_t dlc;
uint8_t data[8];
} can_msg_t;

// Configure CAN interface with a specified baudrate
void can_config(LPC_CAN_TypeDef *can, uint32_t can_baudrate);

// Send a CAN message structure
int can_send(LPC_CAN_TypeDef *can, can_msg_t *msg);

// Send a CAN frame
int can_send_simple(LPC_CAN_TypeDef *can, uint32_t id, uint8_t rtr, uint8_t type, uint8_t dlc, uint8_t *data);

#endif /* CAN_H_ */
