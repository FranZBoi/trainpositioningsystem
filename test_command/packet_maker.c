#include "packet_maker.h"

void make_identifiant(uint8_t *identifiant, uint8_t prio, uint8_t id_cmd, uint8_t rep, uint16_t hash) {
    // Construction de l'identifiant (29 bits)
    identifiant[0] = (((prio & 0x0F) << 1) | (id_cmd & 0x80));
    identifiant[1] = ((id_cmd & 0x7F) << 1) | (rep & 0x80);
    identifiant[2] = (uint8_t)((hash & 0xFF00) >> 8);
    identifiant[3] = (hash & 0x00FF);
}

void make_data(Command command, uint8_t *data, uint32_t UID, uint32_t sub_cmd, const uint32_t *extra_args, uint8_t DLC) {
    // Construction des données (64 bits)
    data[0] = (UID & 0xFF000000) >> 24;
    data[1] = (UID & 0x00FF0000) >> 16;
    data[2] = (UID & 0x0000FF00) >> 8;
    data[3] = (UID & 0x000000FF);

    switch (command) {
        case COMMAND_SPEED:
            // Pour la commande de vitesse, on insère la valeur de vitesse à la place du sub_cmd
            data[4] = (extra_args[0] & 0xFF00) >> 8;
            data[5] = (extra_args[0] & 0x00FF);
            break;
        case COMMAND_SWITCH:
            data[3] = (extra_args[0] & 0xFF00) >> 8; // TODO: Ajouter dans les data le ID switch, la position et le courant
            data[4] = (extra_args[0] & 0xFF00) >> 8;
            data[5] = (extra_args[0] & 0x00FF);
            break;
        default:
            for (int i = 4; i < DLC; i++) {
                data[i] = (sub_cmd >> ((DLC-i-1)*8)) & 0xFF;
            }
            break;
    }
}

void print_can_msg(const can_msg_t *msg, uint8_t DLC) {
    printf("CAN Message:\n");
    printf("DLC: %d\n", msg->dlc);
    printf("Identifiant: ");
    for (int i = 0; i < IDENTIFIANT_LEN; i++) {
        printf("%02X ", msg->identifiant[i]);
    }
    printf("\nData: ");
    for (int i = 0; i < DLC; i++) {
        printf("%02X ", msg->data[i]);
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
        return COMMAND_UNKNOWN;
    }
}

void build(Command command, fields_t field, can_msg_t *msg, const uint32_t *extra_args) {
    make_identifiant(field.identifiant, field.prio, field.id_cmd, field.rep, field.hash);
    make_data(command, field.data, field.UID, field.sub_cmd, extra_args, msg->dlc);

    msg->identifiant = field.identifiant;
    msg->data = field.data;
}

fields_t get_fields_for_command(Command cmd, uint8_t *identifiant, uint8_t *data, can_msg_t *msg) {
    fields_t field = {
        .prio = DEFAULT_PRIO,
        .rep = REP_RX,
        .hash = CS3_HASH,
        .UID = BROADCAST_UID,
        .identifiant = identifiant,
        .data = data,
        .msg = msg,
    };

    switch (cmd) {
        case COMMAND_GO:
            field.id_cmd = ID_CMD;
            field.sub_cmd = SUB_CMD_GO;
            field.msg->dlc = STOP_GO_DLC;
            break;
        case COMMAND_STOP:
            field.id_cmd = ID_CMD;
            field.sub_cmd = SUB_CMD_STOP;
            field.msg->dlc = STOP_GO_DLC;
            break;
        case COMMAND_SPEED:
            field.id_cmd = ID_COM_VITESSE;
            field.UID = TRAIN_UID;
            field.sub_cmd = 0; // La vitesse sera gérée séparément
            field.msg->dlc = VITESSE_DLC;
            break;
        case COMMAND_SWITCH:
            field.id_cmd = ID_COM_SWITCH;
            field.UID = 0;
            field.sub_cmd = 0;
            field.msg->dlc = SWITCH_DLC;
            break;
        default:
            fprintf(stderr, "Invalid command in get_fields_for_command\n");
            break;
    }

    return field;
}

// Nouvelle fonction qui peut être utilisée indépendamment de argc/argv
bool execute_command(Command command, const uint32_t *extra_args) {
    uint8_t identifiant[IDENTIFIANT_LEN] = {0};
    uint8_t data[DATA_LEN] = {0};
    can_msg_t msg = {0};

    if (command == COMMAND_UNKNOWN) {
        fprintf(stderr, "Unknown command.\n");
        return false;
    }

    fields_t field = get_fields_for_command(command, identifiant, data, &msg);

    build(command, field, field.msg, extra_args);

    print_can_msg(&msg, msg.dlc);
    
    // Ici, vous pourriez ajouter le code pour envoyer effectivement le message CAN
    // sur la carte mylab2 au lieu de simplement l'afficher
    
    return true;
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
            break;
    }

    if (!execute_command(cmd, extra_args)) {
        return EXIT_FAILURE;
    }

    return EXIT_SUCCESS;
}