#ifndef PACKET_MAKER_MODIFIED_H
#define PACKET_MAKER_MODIFIED_H

#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>
#include <stdio.h>

#define IDENTIFIANT_LEN 4
#define DATA_LEN 8
#define STOP_GO_DLC 5
#define VITESSE_DLC 6

#define DEFAULT_PRIO 0
#define REP_RX 0
#define BROADCAST_UID 0x0
#define CS3_HASH 0x6760

#define SUB_CMD_STOP 0x00
#define SUB_CMD_GO 0x01
#define SUB_CMD_VITESSE 0x02

#define ID_CMD 0x00
#define ID_COM_VITESSE 0x04

#define TRAIN_UID 72

typedef struct {
    uint8_t dlc;
    uint8_t *identifiant;
    uint8_t *data;
} can_msg_t;

typedef enum {
    COMMAND_GO,
    COMMAND_STOP,
    COMMAND_VITESSE,
    COMMAND_UNKNOWN
} Command;

typedef struct {
    uint8_t prio;
    uint8_t id_cmd;
    uint8_t rep;
    uint16_t hash;
    uint32_t UID;
    uint32_t sub_cmd;
    uint8_t *identifiant;
    uint8_t *data;
    can_msg_t *msg;
} fields_t;

bool make_identifiant(uint8_t *identifiant, uint8_t prio, uint8_t id_cmd, uint8_t rep, uint16_t hash);
bool make_data(uint8_t *data, uint32_t UID, uint32_t sub_cmd, uint32_t speed, uint8_t DLC);
bool build(fields_t field, can_msg_t *msg, uint32_t speed);
void print_can_msg(const can_msg_t *msg, uint8_t DLC);
Command get_command_from_string(const char *command);
fields_t get_fields_for_command(Command cmd, uint8_t *identifiant, uint8_t *data, can_msg_t *msg);

// Nouvelle fonction principale qui peut être utilisée sur la carte mylab2
bool execute_command(Command command, uint32_t speed_value);

#endif