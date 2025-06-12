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
#include "fifo.h"

#define DEBUG_PRINT 0

#define SAT_QUANTITY 6 // Nombre de satellites dans la constellation

#define SPEED_OF_SOUND 0.0343 // en cm/us

#define REFRESH_HZ 10
#define HEARBEAT_PERIOD_HZ 1

#define FROM_Q14_1(x_q14) (((double)(x_q14)) / 100.0) // Get pos from dictionnary

#define POINT_STATUS_FOUND 0
#define POINT_STATUS_LOST 1

#define MAX_X 150
#define MAX_Y 314

typedef struct {
	int16_t x;
	int16_t y;
	uint8_t status;
} point_can_t;

// Local copy of obj dict
rcwl_instance *satellites[SAT_QUANTITY];
Point sat_positions[SAT_QUANTITY];

od_tab_t object_dictionary = {.current_size = 0};
canopen_state_t heartbeat_state = STATE_PREOP;

FifoBuffer fifo;

void update_sat_position(uint16_t index, uint8_t subindex, uint32_t value){
	double val = FROM_Q14_1(value);
	if (subindex == SUBIDX_POS_X)
		sat_positions[index].x = val;
	else
		sat_positions[index].y = val;
}

bool init_satellite_instances(void) {
	for (int i = 0; i < SAT_QUANTITY; i++) {
		uint16_t idx = INDEX_SAT0 + i;

		od_entry_t *entry_trig = get_entry(&object_dictionary, idx, SUBIDX_TRIGGER);
		od_entry_t *entry_echo = get_entry(&object_dictionary, idx, SUBIDX_ECHO);

		if (entry_trig && entry_echo) {
			uint32_t trig = entry_trig->value.u_val;
			uint32_t echo = entry_echo->value.u_val;

			satellites[i] = rcwl_init(trig, echo);
		} else {
			satellites[i] = NULL;
			return false;
		}
	}
	return true;
}

void can_send_pdo(uint32_t flag, void *data, uint32_t data_len) {
	if (heartbeat_state != STATE_OPERATIONAL) return;

	for (int i = 0; i < SAT_QUANTITY; i++) {
		rcwl_reset(satellites[i]);
	}

	rcwl_trigger_on(satellites[0]); // sat1
	delay_us(10);
	rcwl_trigger_off(satellites[0]);

	bool status[SAT_QUANTITY] = {0};

	// Compter le nombre de valeurs valides
	int valid_count = 0;

	for (int i = 0; i < SAT_QUANTITY; i++) {
		status[i] = rcwl_wait(satellites[i]);
		if (status[i]) {
			valid_count++;
		}
	}

	point_can_t can_point = {.x = 0, .y = 0, .status = POINT_STATUS_LOST};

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

		if (T.x > 0 && T.x <= MAX_X && T.y > 0 && T.y < MAX_Y) {

			fifo_add(&fifo, T);

			if (fifo.is_full) {

				Point median_point = fifo_median(&fifo);

				can_point.x = (int16_t)median_point.x * 100;
				can_point.y = (int16_t)median_point.y * 100;
				can_point.status = POINT_STATUS_FOUND;

#if DEBUG_PRINT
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
#endif
			} else {
#if DEBUG_PRINT
				printf("FIFO is not full (%d/%d)\n", fifo.count, FIFO_SIZE);
#endif
			}
		}
	} else {
#if DEBUG_PRINT
		printf("Error: Not enough sats\n");
#endif
	}

	canopen_send_pdo(NODE_ID, sizeof(point_can_t), (uint8_t *)&can_point);

	callback_ack(TIMER0_MR0_CALLBACK);
}

void can_receive_sdo(uint32_t flag, void *data, uint32_t data_len) {
	can_msg_t can_received_msg = *(can_msg_t *)data;

	printf("SDO Message Reçu (ID: 0x%X, DLC: %u): ", can_received_msg.id, can_received_msg.dlc);
	for (int i = 0; i < can_received_msg.dlc; i++) {
		printf("%02X ", can_received_msg.data[i]);
	}
	printf("\n");

	uint16_t index = (can_received_msg.data[1] | (can_received_msg.data[2] << 8)); // little endian
	uint8_t subindex = can_received_msg.data[3];
	int32_t i_value = 0;
	uint32_t u_value = 0;
	int8_t expected_size = -1;

	od_entry_t *entry = get_entry(&object_dictionary, index, subindex);
	if (NULL == entry){
		canopen_send_sdo_error(NODE_ID, index, subindex);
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
			canopen_send_sdo_error(NODE_ID, index, subindex);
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
			if (!slave_update_entry(entry, (void *)&i_value)){
				canopen_send_sdo_error(NODE_ID, index, subindex);
				return;
			}
			if (index >= INDEX_SAT0 && subindex <= SUBIDX_POS_Y)
				update_sat_position((index-INDEX_SAT0), subindex, i_value);
		}else{
			if (!slave_update_entry(entry, (void *)&u_value)){
				canopen_send_sdo_error(NODE_ID, index, subindex);
				return;
			}
		}

		canopen_send_sdo_answer_write(NODE_ID, index, subindex);
	}
	else{
		// Don't know the command
		canopen_send_sdo_error(NODE_ID, index, subindex);
	}

	callback_ack(CANOPEN_SDO_CALLBACK);
}

void can_receive_nmt(uint32_t flag, void *data, uint32_t data_len) {
	can_msg_t can_received_msg = *(can_msg_t *)data;
	if (((can_received_msg.data[1] == NODE_ID) || (can_received_msg.data[1] == BROADCAST_ID)) &&
			(can_received_msg.data[0] == CODE_FUNC_NMT_ENTER_OP) &&
			(heartbeat_state != STATE_OPERATIONAL)){
		heartbeat_state = STATE_OPERATIONAL;
		init_satellite_instances();
	}
	callback_ack(CANOPEN_NMT_CALLBACK);
}

void can_send_hb(uint32_t flag, void *data, uint32_t data_len) {
	canopen_send_heartbeat(NODE_ID, heartbeat_state);
	callback_ack(TIMER1_MR0_CALLBACK);
}

bool init_dictionary(void) {
    bool res = true;
    uint8_t node_id = NODE_ID;
    uint16_t no_data = NO_DATA;
    // Entrées globales
    res &= add_entry(&object_dictionary, INDEX_NODE_ID, 0x00, SIZE_ID, OD_ACCESS_RO, SIGNE_NODE_ID, &node_id);
    res &= add_entry(&object_dictionary, INDEX_FREQ, 0x00, SIZE_FREQ, OD_ACCESS_RO, SIGNE_FREQ, &no_data);

    for (int i = 0; i < NB_SATELLITE; i++) {
        uint16_t idx = INDEX_SAT0 + i;
        res &= add_entry(&object_dictionary, idx, SUBIDX_POS_X, SIZE_POS, OD_ACCESS_RW, SIGNE_POS, &no_data);
        res &= add_entry(&object_dictionary, idx, SUBIDX_POS_Y, SIZE_POS, OD_ACCESS_RW, SIGNE_POS, &no_data);

        res &= add_entry(&object_dictionary, idx, SUBIDX_TRIGGER, SIZE_PIN, OD_ACCESS_RW, SIGNE_PIN, &no_data);
        res &= add_entry(&object_dictionary, idx, SUBIDX_ECHO, SIZE_PIN, OD_ACCESS_RW, SIGNE_PIN, &no_data);
    }

    return res;
}


int main(void) {

    time_init();

    fifo_init(&fifo);

    can_config(LPC_CAN2, 250000);
	canopen_init(LPC_CAN2);

    // chaine 1 premier = 1
    // chaine 1 milieu = 2
    // dernier = 3

	if (!init_dictionary()){
		fprintf(stderr, "Init dictionary error.\n");
		return EXIT_FAILURE;
	}

	// send pdo only if dico is ready
    callback_register(TIMER0_MR0_CALLBACK, can_send_pdo);
    callback_register(TIMER1_MR0_CALLBACK, can_send_hb);

	callback_register(CANOPEN_SDO_CALLBACK, &can_receive_sdo);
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
