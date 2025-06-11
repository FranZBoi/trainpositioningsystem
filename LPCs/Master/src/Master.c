
#ifdef __USE_CMSIS
#include "LPC17xx.h"
#endif

#include <time.h>
#include <uart.h>
#include <can.h>
#include <canopen.h>
#include <callback.h>
#include <lcd.h>
#include <circular_buffer.h>

#include "gui.h"
#include "config_gui.h"

#define TRAIN_UID 72

#define NODE_ID 0x42

typedef struct {
	int16_t x;
	int16_t y;
} point_can_t;

uart_instance_t uart0;
struct circbuf buf;

void can_receive_nmt(uint32_t flag, void *data, uint32_t data_len) {

	callback_ack(CANOPEN_NMT_CALLBACK);
}

void can_receive_pdo(uint32_t flag, void *data, uint32_t data_len) {

	circbuf_put_array(&buf, data, sizeof(point_can_t));

	uart_send(&uart0);

	callback_ack(CANOPEN_PDO_CALLBACK);
}

// Pas besoin de verifier si le message est bien dedie au slave (node-id) car deja fait dans la callback dispatcheuse
void can_receive_sdo(uint32_t flag, void *data, uint32_t data_len) {
	/*uint16_t index = (can_received_msg.data[1] | (can_received_msg.data[2] << 8)); // little endian
	uint8_t subindex = can_received_msg.data[3];
	int32_t i_value = 0;
	uint32_t u_value = 0;
	int8_t expected_size = -1;

	od_entry_t *entry = get_entry(&object_dictionary, index, subindex);
	if (NULL == entry){
		send_sdo_error(NODE_ID, index, subindex);
		return;
	}

	switch (can_received_msg.data[0]) {
		case SDO_WRITE_COMMAND_1:
			expected_size = 1;
			break;
		case SDO_WRITE_COMMAND_2:
			expected_size = 2;
			break;
		case SDO_WRITE_COMMAND_3:
			expected_size = 3;
			break;
		case SDO_WRITE_COMMAND_4:
			expected_size = 4;
			break;
		case SDO_REQUEST_READ_CMD:
			expected_size = 0;
		default:
			break;
	}
	// Write
	if (expected_size > 0){
		if (entry->size != expected_size){
			send_sdo_error(NODE_ID, index, subindex);
			return;
		}
		for (int i = 0; i < expected_size; i++) {
			if (entry->is_signed){
				i_value |= (can_received_msg.data[SDO_MAX_DATA_SIZE + i] << (8 * i));
			}
			else{
				u_value |= (can_received_msg.data[SDO_MAX_DATA_SIZE + i] << (8 * i));
			}
		}
		if (entry->is_signed){
			if (!master_update_entry(entry, (void *)&i_value)){
				send_sdo_error(NODE_ID, index, subindex);
				return;
			}
		}else{
			if (!master_update_entry(entry, (void *)&u_value)){
				send_sdo_error(NODE_ID, index, subindex);
				return;
			}
		}

		send_sdo_answer_write(NODE_ID, index, subindex);
	}else if (!expected_size){ // READ - only slave
		uint8_t temp[4]; // use only if big-endian
		uint8_t *data = get_entry_le_bytes(entry, temp);
		send_sdo_answer_read(NODE_ID, entry->size, index, subindex, data);
	}
	// Don't know the command
	else{
		send_sdo_error(NODE_ID, index, subindex);
	}*/
	callback_ack(CANOPEN_SDO_CALLBACK);
}

void can_receive_hb(uint32_t flag, void *data, uint32_t data_len) {
    /*uint8_t status = can_received_msg.data[0] & 0x7F;
    static canopen_state_t previous_status = STATE_INVALID; // pour etre sur que previous status ne vaut pas status
    static bool nmt_sent = false; // Permet de ne pas renvoyer de demande de changement en boucle

    // 1. Si on est en PRE-OP, on (re)demande de passer en OP
    if (status == STATE_PREOP && !nmt_sent) {
        send_NMT(CODE_FUNC_NMT_ENTER_OP, NODE_ID);
        nmt_sent = true;
    }

    // 2. Si changement PRE-OP vers OP, on envoie la config
    if (previous_status == STATE_PREOP && status == STATE_OPERATIONAL) {
        uint8_t temp_buf[4];
        uint8_t *data = get_le_intervall(temp_buf);
        send_sdo_write(NODE_ID, SIZE_ACCEL, INDEX_ACCEL_INTERVAL, SUBINDEX_START, data);
    }

    // 3. Si retour en PRE-OP, on réarme tout pour pouvoir recommencer
    if (status == STATE_PREOP && previous_status == STATE_OPERATIONAL) {
        nmt_sent = false;
    }

    previous_status = status;
    heartbeat_received = true;*/
	callback_ack(CANOPEN_HEARTBEAT_CALLBACK);
}

int main(void) {

	time_init();
/*
	uart0.port = (LPC_UART_TypeDef *)LPC_UART0;
	uart0.tx_rx_routing_0 = 0b0101 << 4;
	uart0.buf = &buf;

	uart_init(&uart0, 115200);*/


    can_config(LPC_CAN1, 250000);
	canopen_init(LPC_CAN1);

	callback_register(CANOPEN_SDO_CALLBACK, &can_receive_sdo);
	callback_register(CANOPEN_PDO_CALLBACK, &can_receive_pdo);
	callback_register(CANOPEN_HEARTBEAT_CALLBACK, &can_receive_hb);
	callback_register(CANOPEN_NMT_CALLBACK, &can_receive_nmt);

	//tps_gui_init();
	//gui_init();
	//gui_main_loop();

    while(1) {
    	callback_manage();
    }

    return 0;
}
