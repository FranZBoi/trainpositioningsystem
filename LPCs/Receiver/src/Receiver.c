#include <stdio.h>
#include <stdbool.h>
#include <math.h>
#include <stdlib.h>
#include <string.h>
#include "trilateration.h"
#include "time.h"
#include "RCWL.h"
#include "canopen.h"
#include "callback.h"

#define SAT_QUANTITY 6 // Nombre de satellites dans la constellation

#define SPEED_OF_SOUND 0.0343 // en cm/us

#define REFRESH_HZ 2
#define HEARBEAT_PERIOD_HZ 1

typedef struct {
	int16_t x;
	int16_t y;
} point_can_t;

rcwl_instance *satellites[SAT_QUANTITY];
Point sat_positions[SAT_QUANTITY];

canopen_state_t heartbeat_state = STATE_OPERATIONAL;

void can_send_pdo(uint32_t flag, void *data, uint32_t data_len) {
	if (heartbeat_state != STATE_OPERATIONAL) return;

	for (int i = 0; i < SAT_QUANTITY; i++) {
		rcwl_reset(satellites[i]);
	}

	rcwl_trigger_on(satellites[0]); // sat1
	delay_us(10);
	rcwl_trigger_off(satellites[0]);

	bool status[SAT_QUANTITY] = {0};
	//bool any_timeout = false;

	// Compter le nombre de valeurs valides
	int valid_count = 0;

	for (int i = 0; i < SAT_QUANTITY; i++) {
		status[i] = rcwl_wait(satellites[i]);
		if (status[i]) {
			valid_count++;
		} else {
			//any_timeout = true;
		}
	}
/*
	if (any_timeout) {
		printf("Warn: Sat waits timeout");
		for (int i = 0; i < SAT_QUANTITY; i++) {
			printf(" | SAT%d: %d (%d)", i + 1, status[i], satellites[i]->echo_duration);
		}
		printf("\n");
	}
*/
	if (valid_count >= 3) {

		float distances[SAT_QUANTITY];

		// Calcul des distances pour les valeurs valides
		for (int i = 0; i < SAT_QUANTITY; i++) {
			if (status[i]) {
				float time_us = satellites[i]->echo_duration; // en us
				distances[i] = time_us * SPEED_OF_SOUND;
			} else {
				distances[i] = -1; // Marquer comme invalide
			}
		}

		// Trouver les 3 premiers satellites avec des valeurs valides
		int valid_indices[3];
		int found = 0;
		for (int i = 0; i < SAT_QUANTITY && found < 3; i++) {
			if (status[i]) {
				valid_indices[found] = i;
				found++;
			}
		}

		Point T;

		trilateration_2d(sat_positions[valid_indices[0]],
					   sat_positions[valid_indices[1]],
					   sat_positions[valid_indices[2]],
					   distances[valid_indices[0]],
					   distances[valid_indices[1]],
					   distances[valid_indices[2]], &T);

		point_can_t can_point;
		can_point.x = (int16_t)T.x * 100;
		can_point.y = (int16_t)T.y * 100;

		printf("====== Valeurs ======\n");
		printf("RAW   ::");
		for (int i = 0; i < SAT_QUANTITY; i++) {
			if (status[i]) {
				printf(" SAT%d: %d |", i + 1, satellites[i]->echo_duration);
			} else {
				printf(" SAT%d: TIMEOUT |", i + 1);
			}
		}
		printf("\n");

		printf("Dist  ::");
		for (int i = 0; i < SAT_QUANTITY; i++) {
			if (distances[i] >= 0) {
				printf(" SAT%d: %0.2f |", i + 1, distances[i]);
			} else {
				printf(" SAT%d: --- |", i + 1);
			}
		}
		printf("\n");

		printf("Satellites used: SAT%d, SAT%d, SAT%d\n",
			   valid_indices[0] + 1, valid_indices[1] + 1, valid_indices[2] + 1);

		printf("Position TDOA: (%.2f, %.2f) cm\n", can_point.x / 100.0f, can_point.y / 100.0f);
		printf("================================\n");

		canopen_send_pdo(NODE_ID, sizeof(point_can_t), (uint8_t *)&can_point);
	} else {
		printf("Error: Not enough sats\n");
	}

	callback_ack(TIMER0_MR0_CALLBACK);
}

void can_receive_pdo(uint32_t flag, void *data, uint32_t data_len) {

	//circbuf_put_array(&buf, data, sizeof(point_can_t));

	//uart_send(&uart0);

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

void can_receive_nmt(uint32_t flag, void *data, uint32_t data_len) {
	can_msg_t can_received_msg = *(can_msg_t *)data;
	if (((can_received_msg.data[1] == NODE_ID) || (can_received_msg.data[1] == BROADCAST_ID)) &&
			(can_received_msg.data[0] == CODE_FUNC_NMT_ENTER_OP) &&
			(heartbeat_state != STATE_OPERATIONAL)){
		heartbeat_state = STATE_OPERATIONAL;
	}
	callback_ack(CANOPEN_NMT_CALLBACK);
}

void can_send_hb(uint32_t flag, void *data, uint32_t data_len) {
	canopen_send_heartbeat(NODE_ID, heartbeat_state);
	callback_ack(TIMER1_MR0_CALLBACK);
}



int main(void) {

    time_init();

    can_config(LPC_CAN2, 250000);
	canopen_init(LPC_CAN2);

    // chaine 1 premier = 1
    // chaine 1 milieu = 2
    // dernier = 3
    //

    satellites[0] = rcwl_init(27, 28);
    sat_positions[0] = (Point){73.5, 69.5};

    satellites[1] = rcwl_init(21, 0);
    sat_positions[1] = (Point){8.5, 75};

    satellites[2] = rcwl_init(22, 0);
    sat_positions[2] = (Point){40.5, 12.5};

    satellites[3] = rcwl_init(3, 0);
    sat_positions[3] = (Point){112, 13.5};

    satellites[4] = rcwl_init(26, 0);
    sat_positions[4] = (Point){143, 74};

    satellites[5] = rcwl_init(2, 0);
    sat_positions[5] = (Point){109, 131};

    callback_register(TIMER0_MR0_CALLBACK, can_send_pdo);
    callback_register(TIMER1_MR0_CALLBACK, can_send_hb);

	callback_register(CANOPEN_SDO_CALLBACK, &can_receive_sdo);
	callback_register(CANOPEN_PDO_CALLBACK, &can_receive_pdo);
	callback_register(CANOPEN_NMT_CALLBACK, &can_receive_nmt);

    timer_reset(LPC_TIM0);
    timer_init_mr0(LPC_TIM0, REFRESH_HZ);
    timer_reset(LPC_TIM1);
    timer_init_mr0(LPC_TIM1, HEARBEAT_PERIOD_HZ);
    NVIC_EnableIRQ(TIMER0_IRQn);
    NVIC_EnableIRQ(TIMER1_IRQn);

    while(1) {
    	callback_manage();
    }
    return 0;
}
