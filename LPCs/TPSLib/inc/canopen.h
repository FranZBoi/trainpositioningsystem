/*
 * canopen.h
 *
 *  Created on: Apr 25, 2025
 *      Author: rofyrs
 */

#ifndef CANOPEN_H_
#define CANOPEN_H_

#include "uart.h"
#include <can.h>
#include <obj_dict.h>
#include <stdio.h>
#include <string.h>

#define MAX_NODE_ID 127
#define NODE_ID 0x42
#define BROADCAST_ID 0x00

#define COB_ID_HEARTBEAT 0x700
#define DLC_HEARTBEAT 0x1
#define TOGGLE_HEARTBEAT (0b0 << 7)

#define COB_ID_NMT 0x000
#define DLC_NMT 0x2
#define CODE_FUNC_NMT_ENTER_OP 0x01

#define COB_ID_TX_PDO1 0x180
#define COB_ID_RX_PDO1 0x200
#define COB_ID_TX_PDO2 0x280
#define COB_ID_RX_PDO2 0x300

#define COB_ID_SDO_REQUEST 0x600
#define COB_ID_SDO_RESPONSE 0x580

#define SD0_WRITE_COMMAND_RETURN 0x60
#define SDO_WRITE_COMMAND_1 0x2F
#define SDO_WRITE_COMMAND_2 0x2B
#define SDO_WRITE_COMMAND_3 0x27
#define SDO_WRITE_COMMAND_4 0x23

#define SD0_READ_COMMAND 0x40
#define SDO_READ_COMMAND_1_RETURN 0x4F
#define SDO_READ_COMMAND_2_RETURN 0x4B
#define SDO_READ_COMMAND_3_RETURN 0x47
#define SDO_READ_COMMAND_4_RETURN 0x43

#define DLC_SDO 0x8
#define SDO_MAX_DATA_SIZE 4 // Number of bytes that really can contains data
#define SDO_EXPEDITED (0b1 << 1)
#define SDO_DATA_SPECIFIED (0b1)
#define SDO_ES (SDO_EXPEDITED | SDO_DATA_SPECIFIED)

#define SDO_CCS_WRITE 0b001
#define SDO_CCS_READ 0b010
#define SDO_SCS_READ 0b010
#define SDO_SCS_WRITE 0b011

#define SDO_REQUEST_READ_CMD (SDO_CCS_READ << 5) // 0x40
#define SDO_REQUEST_WRITE_CMD(data_size) ((SDO_CCS_WRITE << 5) | ((SDO_MAX_DATA_SIZE - data_size) << 2) | SDO_ES);
#define SDO_ANSWER_WRITE_CMD (SDO_SCS_WRITE << 5) // 0x60
#define SDO_ANSWER_READ_CMD(data_size) ((SDO_SCS_READ << 5) | ((SDO_MAX_DATA_SIZE - data_size) << 2) | SDO_ES);
#define SDO_ABORD_COMMAND 0x80

#define RTR_TX 0b1
#define RTR_RX 0b0

#define NO_DATA 0x0 // Not really usefull but autocomment the code

#define TYPE_NOR 0

typedef enum {
	STATE_INVALID = 0xFF,
    STATE_PREOP = 0x7F,
    STATE_OPERATIONAL = 0x05
} canopen_state_t;

void canopen_send_heartbeat(uint8_t node_id, canopen_state_t heartbeat_state);
void canopen_send_sdo_write(uint8_t node_id, uint8_t data_size, uint16_t index, uint8_t subindex, uint8_t *data);
void canopen_send_sdo_read(uint8_t node_id, uint16_t index, uint8_t subindex);
void canopen_send_sdo_answer_write(uint8_t node_id, uint16_t index, uint8_t subindex);
void canopen_send_sdo_answer_read(uint8_t node_id, uint8_t data_size, uint16_t index, uint8_t subindex, uint8_t *data);
void canopen_send_sdo_error(uint8_t node_id, uint16_t index, uint8_t subindex);
void canopen_send_pdo(uint8_t node_id, uint8_t data_size, uint8_t *data);
void canopen_send_NMT(uint8_t cmd, uint8_t node_id);
void canopen_init(LPC_CAN_TypeDef *can);

#endif /* CANOPEN_H_ */
