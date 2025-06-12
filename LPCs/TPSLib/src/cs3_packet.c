#include <cs3_packet.h>
#include <string.h>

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
            packet->data[4] = (extra_args[1] & 0xFF00) >> 8;
            packet->data[5] = (extra_args[1] & 0x00FF);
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

uint32_t cs3_ids_to_id(uint8_t ids[4]) {
	return (uint32_t)((uint32_t)ids[0] << 24 | (uint32_t)ids[1] << 16 | (uint32_t)ids[2] << 8 | (uint32_t)ids[3]);
}

cs3_packet_t cs3_packet_create(Command command, const uint32_t *extra_args) {
    cs3_packet_t packet = {0};

    fields_t fields = get_fields_for_command(command, extra_args);

    make_id(&packet, fields);
    make_data(&packet, command, fields, extra_args);
    packet.dlc = fields.dlc;

    return packet;
}
