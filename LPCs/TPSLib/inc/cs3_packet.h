/*
 * packet_maker.h
 *
 *  Created on: May 16, 2025
 *      Author: tomandrivet
 */

#ifndef CS3_PACKET_H_
#define CS3_PACKET_H_

#include <stdint.h>

#define DEFAULT_PRIO 0
#define REP_RX 0
#define BROADCAST_UID 0x0
#define CS3_HASH 0x6760

#define STOP_SUB_CMD 0x00
#define GO_SUB_CMD 0x01
#define STOP_GO_DLC 5

#define SPEED_ID_CMD 0x00
#define SPEED_ID_COM 0x04
#define SPEED_SUB_CMD 0x02
#define SPEED_DLC 6

#define SWITCH_ID_COM 0x0b
#define SWITCH_DLC 6

typedef enum {
    COMMAND_GO,
    COMMAND_STOP,
    COMMAND_SPEED,
    COMMAND_SWITCH
} Command;

typedef struct {
    uint8_t prio;
    uint8_t id_cmd;
    uint8_t rep;
    uint16_t hash;
    uint32_t uid;
    uint32_t sub_cmd;
    uint8_t ids[4];
    uint8_t data[8];
    uint8_t dlc;
} fields_t;

typedef struct {
	uint8_t ids[4];
	uint8_t data[8];
	uint8_t dlc;
} cs3_packet_t;

cs3_packet_t cs3_packet_create(Command command, const uint32_t *extra_args);
uint32_t cs3_ids_to_id(uint8_t ids[4]);

#endif /* CS3_PACKET_H_ */
