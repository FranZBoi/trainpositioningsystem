/*
 * canopen.c
 *
 *  Created on: Apr 25, 2025
 *      Author: Aymeric Gros
 */

#include <canopen.h>
#include <callback.h>

// https://gcc.gnu.org/onlinedocs/cpp/Common-Predefined-Macros.html
#if defined(__BYTE_ORDER__) && __BYTE_ORDER__ == __ORDER_BIG_ENDIAN__
    #define SYSTEM_BIG_ENDIAN
#elif defined(__BYTE_ORDER__) && __BYTE_ORDER__ == __ORDER_LITTLE_ENDIAN__
    #define SYSTEM_LITTLE_ENDIAN
#else
    #error "Cannot determine system endianness"
#endif

LPC_CAN_TypeDef *can;

void canopen_send_heartbeat(uint8_t node_id, canopen_state_t heartbeat_state) {
	can_msg_t msg = {
	        .id = COB_ID_HEARTBEAT + node_id,
	        .type = TYPE_NOR,
			.rtr = RTR_RX,
	        .dlc = DLC_HEARTBEAT,
	};
	memset(&msg.data[0], 0, sizeof(msg.data)); // set all bytes of data at 0
	msg.data[0] = (TOGGLE_HEARTBEAT | heartbeat_state);
	can_send(can, &msg);
}

void send_sdo(uint16_t COB_ID, uint8_t node_id, uint8_t type, uint8_t rtr, uint8_t dlc, uint8_t data_size, uint8_t cmd, uint16_t index, uint8_t subindex, uint8_t *data) {
	if ((data_size > SDO_MAX_DATA_SIZE) || (node_id > MAX_NODE_ID)) {
		return;
	}
	can_msg_t msg = {
	        .id = COB_ID + node_id,
	        .type = type,
			.rtr = rtr,
	        .dlc = dlc,
	};
	msg.data[0] = cmd;
	msg.data[1] = (index & 0xFF);
	msg.data[2] = (index >> 8);
	msg.data[3] = subindex;

    memset(&msg.data[4], 0, SDO_MAX_DATA_SIZE);

    // Copier les données si elles existent
    if (data_size > 0 && data != NULL){
        memcpy(&msg.data[4], data, data_size);
    }

	can_send(can, &msg);
}

void canopen_send_sdo_write(uint8_t node_id, uint8_t data_size, uint16_t index, uint8_t subindex, uint8_t *data) {
	uint8_t cmd = SDO_REQUEST_WRITE_CMD(data_size);
	send_sdo(COB_ID_SDO_REQUEST, NODE_ID, TYPE_NOR,
			RTR_RX, DLC_SDO, data_size, cmd,
			index, subindex, data);
}

void canopen_send_sdo_read(uint8_t node_id, uint16_t index, uint8_t subindex) {
	uint8_t cmd = SDO_REQUEST_READ_CMD;
	send_sdo(COB_ID_SDO_REQUEST, NODE_ID, TYPE_NOR,
			RTR_RX, DLC_SDO, NO_DATA, cmd,
			index, subindex, NULL);
}

void canopen_send_sdo_answer_write(uint8_t node_id, uint16_t index, uint8_t subindex) {
	uint8_t cmd = SDO_ANSWER_WRITE_CMD;
	send_sdo(COB_ID_SDO_RESPONSE, NODE_ID, TYPE_NOR,
			RTR_RX, DLC_SDO, NO_DATA, cmd,
			index, subindex, NULL);
}

void canopen_send_sdo_answer_read(uint8_t node_id, uint8_t data_size, uint16_t index, uint8_t subindex, uint8_t *data) {
	uint8_t cmd = SDO_ANSWER_READ_CMD(data_size);
	send_sdo(COB_ID_SDO_RESPONSE, NODE_ID, TYPE_NOR,
			RTR_RX, DLC_SDO, data_size, cmd,
			index, subindex, data);
}

void canopen_send_sdo_error(uint8_t node_id, uint16_t index, uint8_t subindex) {
	uint8_t cmd = SDO_ABORD_COMMAND;
	send_sdo(COB_ID_SDO_RESPONSE, NODE_ID, TYPE_NOR,
			RTR_RX, DLC_SDO, NO_DATA, cmd,
			index, subindex, NULL);
}

void canopen_send_pdo(uint8_t node_id, uint8_t data_size, uint8_t *data) {
	can_msg_t msg = {
	        .id = COB_ID_TX_PDO1 + node_id,
	        .type = TYPE_NOR,
			.rtr = 0,
	        .dlc = data_size,
	};
	for (uint8_t i = 0; i < data_size; i++){
		msg.data[i] = data[i];
	}

	can_send(can, &msg);
}

void canopen_send_NMT(uint8_t cmd, uint8_t node_id) {
	can_msg_t msg = {
	        .id = COB_ID_NMT,
	        .type = TYPE_NOR,
			.rtr = RTR_RX,
	        .dlc = DLC_NMT,
	};
	memset(&msg.data[0], 0, sizeof(msg.data));
	msg.data[0] = cmd;
	msg.data[1] = node_id;
	can_send(can, &msg);
}

void can_receive(uint32_t flag, void *data, uint32_t data_len) {
	can_msg_t can_received_msg = *(can_msg_t *)data;

	switch (can_received_msg.id) {
		case (COB_ID_HEARTBEAT+NODE_ID):
			callback_trigger(CANOPEN_HEARTBEAT_CALLBACK, 1, &can_received_msg, sizeof(can_msg_t));
			break;
		case COB_ID_NMT:
			callback_trigger(CANOPEN_NMT_CALLBACK, 1, &can_received_msg, sizeof(can_msg_t));
			break;
		case (COB_ID_TX_PDO1+NODE_ID):
			callback_trigger(CANOPEN_PDO_CALLBACK, 1, &can_received_msg, sizeof(can_msg_t));
			break;
		case (COB_ID_SDO_REQUEST+NODE_ID):
			callback_trigger(CANOPEN_SDO_CALLBACK, 1, &can_received_msg, sizeof(can_msg_t));
			break;
		case (COB_ID_SDO_RESPONSE+NODE_ID):
			callback_trigger(CANOPEN_SDO_CALLBACK, 2, &can_received_msg, sizeof(can_msg_t));
			break;
		default:
			break;
	}

	callback_ack(CAN_CALLBACK);
}

void canopen_init(LPC_CAN_TypeDef *can_l) {
	can = can_l;

	callback_register(CAN_CALLBACK, &can_receive);
}
