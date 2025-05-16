#include "packet_maker.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define TRAIN_ID 72

typedef struct can_msg {
    uint8_t dlc;
    uint8_t type;
    uint8_t data[8];
    uint32_t id;
    uint8_t rtr;
} can_msg_t;

void make_id(cs3_packet_t *packet, const fields_t fields) {
    // 29 bits identifier
    packet->ids[0] = ((fields.prio & 0x0F) << 1) | (fields.id_cmd & 0x80);
    packet->ids[1] = ((fields.id_cmd & 0x7F) << 1) | (fields.rep & 0x80);
    packet->ids[2] = (uint8_t)((fields.hash & 0xFF00) >> 8);
    packet->ids[3] = fields.hash & 0xFF;
}

void make_data(cs3_packet_t *packet, const Command command, const fields_t fields, const uint32_t *extra_args) {
    // 64 bits UID
    packet->data[0] = (fields.uid & 0xFF000000) >> 24;
    packet->data[1] = (fields.uid & 0x00FF0000) >> 16;
    packet->data[2] = (fields.uid & 0x0000FF00) >> 8;
    packet->data[3] = (fields.uid & 0x000000FF);

    switch (command) {
        case COMMAND_SPEED:
            // For Speed, we put speed value instead of sub_cmd
            packet->data[4] = (extra_args[0] & 0xFF00) >> 8;
            packet->data[5] = (extra_args[0] & 0x00FF);
            break;
        case COMMAND_SWITCH:
            packet->data[4] = extra_args[1] & 0xFF; // Position arg
            packet->data[5] = extra_args[2] & 0xFF; // Power arg
            break;
        default:
            for (int i = 4; i < fields.dlc; i++) {
                packet->data[i] = (fields.sub_cmd >> ((fields.dlc - i - 1) * 8)) & 0xFF;
            }
            break;
    }
}

fields_t get_fields_for_command(Command cmd, const uint32_t *extra_args) {
    fields_t field = {
            .prio = DEFAULT_PRIO,
            .rep = REP_RX,
            .hash = CS3_HASH,
            .uid = BROADCAST_UID,
            .ids = {0},
            .data = {0}
    };

    switch (cmd) {
        case COMMAND_GO:
            field.id_cmd = SPEED_ID_CMD;
            field.sub_cmd = GO_SUB_CMD;
            field.dlc = STOP_GO_DLC;
            break;
        case COMMAND_STOP:
            field.id_cmd = SPEED_ID_CMD;
            field.sub_cmd = STOP_SUB_CMD;
            field.dlc = STOP_GO_DLC;
            break;
        case COMMAND_SPEED:
            field.id_cmd = SPEED_ID_COM;
            field.uid = extra_args[0];
            field.sub_cmd = 0;
            field.dlc = SPEED_DLC;
            break;
        case COMMAND_SWITCH:
            field.id_cmd = SWITCH_ID_COM;
            field.uid = 0x3000 + extra_args[0] - 1;
            field.sub_cmd = 0;
            field.dlc = SWITCH_DLC;
            break;
    }

    return field;
}

cs3_packet_t cs3_packet_create(Command command, const uint32_t *extra_args) {
    cs3_packet_t packet = {0};

    fields_t fields = get_fields_for_command(command, extra_args);

    make_id(&packet, fields);
    make_data(&packet, command, fields, extra_args);

    return packet;
}

void print_packet(const cs3_packet_t packet) {
    printf("Packet:\n");
    printf("DLC: %d\n", packet.dlc);
    printf("Identifiant:");
    for (int i = 0; i < 4; i++)
        printf("%02X ", packet.ids[i]);
    printf("\nData: ");
    for (int i = 0; i < packet.dlc; i++) {
        printf("%02X ", packet.data[i]);
    }
    printf("\n");
}

Command get_command_from_string(const char *command) {
    if (strcmp(command, "go") == 0) {
        return COMMAND_GO;
    } else if (strcmp(command, "stop") == 0) {
        return COMMAND_STOP;
    } else if (strcmp(command, "speed") == 0) {
        return COMMAND_SPEED;
    } else if (strcmp(command, "switch") == 0) {
        return COMMAND_SWITCH;
    } else {
        return 0;
    }
}

// Version main compatible avec la ligne de commande pour les tests
int main(int argc, char *argv[]) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <command> [speed] [id] [position] [power]\n", argv[0]);
        fprintf(stderr, "Commands: go, stop, speed, switch\n");
        fprintf(stderr, "speed: Required for speed command (0-255)\n");
        fprintf(stderr, "id: Required for switch command\n");
        fprintf(stderr, "position: Required for switch command (0-1)\n");
        fprintf(stderr, "power: Required for switch command (0-1)\n");
        return EXIT_FAILURE;
    }

    uint32_t extra_args[3] = {0};
    Command cmd = get_command_from_string(argv[1]);
    
    switch (cmd) {
        case COMMAND_SPEED:
            if (argc < 3) {
                fprintf(stderr, "Speed command need a extra value in parameter\n");
                return EXIT_FAILURE;
            }
            extra_args[0] = (uint32_t)atoi(argv[2]);
            break;
        case COMMAND_SWITCH:
            if (argc < 5) {
                fprintf(stderr, "Switch command need 3 extra value in parameter\n");
                return EXIT_FAILURE;
            }
            extra_args[0] = (uint32_t)atoi(argv[2]);
            extra_args[1] = (uint32_t)atoi(argv[3]);
            extra_args[2] = (uint32_t)atoi(argv[4]);
            break;
        default:
            extra_args[0] = TRAIN_ID;
            break;
    }

    cs3_packet_t packet = cs3_packet_create(cmd, extra_args);
    print_packet(packet);

    return EXIT_SUCCESS;
}