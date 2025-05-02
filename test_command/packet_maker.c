#include "packet_maker.h"

bool make_identifiant(uint8_t *identifiant, uint8_t prio, uint8_t id_cmd, uint8_t rep, uint16_t hash) {
    // Construction de l'identifiant (29 bits)
    identifiant[0] = (((prio & 0x0F) << 1) | (id_cmd & 0x80));
    identifiant[1] = ((id_cmd & 0x7F) << 1) | (rep & 0x80);
    identifiant[2] = (uint8_t)((hash & 0xFF00) >> 8);
    identifiant[3] = (hash & 0x00FF);
    return true;
}

bool make_data(uint8_t *data, uint32_t UID, uint32_t sub_cmd, uint32_t speed, uint8_t DLC) {
    // Construction des données (64 bits)
    data[0] = (UID & 0xFF000000) >> 24;
    data[1] = (UID & 0x00FF0000) >> 16;
    data[2] = (UID & 0x0000FF00) >> 8;
    data[3] = (UID & 0x000000FF);

    // Pour la commande de vitesse, on insère la valeur de vitesse à la place du sub_cmd
    if (DLC == VITESSE_DLC) {
        data[4] = (speed & 0xFF00) >> 8;
        data[5] = (speed & 0x00FF);
        return true;
    }

    // Pour les autres commandes
    for (int i = 4; i < DLC; i++) {
        data[i] = (sub_cmd >> ((DLC-i-1)*8)) & 0xFF;
    }
    return true;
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
    if (strcmp(command, "Go") == 0) {
        return COMMAND_GO;
    } else if (strcmp(command, "Stop") == 0) {
        return COMMAND_STOP;
    } else if (strcmp(command, "Vitesse") == 0) {
        return COMMAND_VITESSE;
    } else {
        return COMMAND_UNKNOWN;
    }
}

bool build(fields_t field, can_msg_t *msg, uint32_t speed) {
    if (!make_identifiant(field.identifiant, field.prio, field.id_cmd, field.rep, field.hash)) {
        fprintf(stderr, "Error creating the command identifiant.\n");
        return false;
    }

    if (!make_data(field.data, field.UID, field.sub_cmd, speed, msg->dlc)) {
        fprintf(stderr, "Error creating the command data.\n");
        return false;
    }

    msg->identifiant = field.identifiant;
    msg->data = field.data;
    return true;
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
        case COMMAND_VITESSE:
            field.id_cmd = ID_COM_VITESSE;
            field.UID = TRAIN_UID;
            field.sub_cmd = SUB_CMD_VITESSE; // La vitesse sera gérée séparément
            field.msg->dlc = VITESSE_DLC;
            break;
        default:
            fprintf(stderr, "Invalid command in get_fields_for_command\n");
            break;
    }

    return field;
}

// Nouvelle fonction qui peut être utilisée indépendamment de argc/argv
bool execute_command(Command command, uint32_t speed_value) {
    uint8_t identifiant[IDENTIFIANT_LEN] = {0};
    uint8_t data[DATA_LEN] = {0};
    can_msg_t msg = {0};

    if (command == COMMAND_UNKNOWN) {
        fprintf(stderr, "Unknown command.\n");
        return false;
    }

    fields_t field = get_fields_for_command(command, identifiant, data, &msg);

    // On utilise la vitesse uniquement pour la commande Vitesse
    if (!build(field, field.msg, speed_value)) {
        return false;
    }

    print_can_msg(&msg, msg.dlc);
    
    // Ici, vous pourriez ajouter le code pour envoyer effectivement le message CAN
    // sur la carte mylab2 au lieu de simplement l'afficher
    
    return true;
}

// Version main compatible avec la ligne de commande pour les tests
int main(int argc, char *argv[]) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <command> [speed]\n", argv[0]);
        fprintf(stderr, "Commands: Go, Stop, Vitesse\n");
        fprintf(stderr, "Speed: Required for Vitesse command (0-255)\n");
        return EXIT_FAILURE;
    }

    uint32_t speed = 0;
    Command cmd = get_command_from_string(argv[1]);
    
    // Si c'est la commande Vitesse, on attend un argument supplémentaire
    if (cmd == COMMAND_VITESSE) {
        if (argc < 3) {
            fprintf(stderr, "La commande Vitesse nécessite une valeur de vitesse en paramètre\n");
            return EXIT_FAILURE;
        }
        speed = (uint32_t)atoi(argv[2]);
    }

    if (!execute_command(cmd, speed)) {
        return EXIT_FAILURE;
    }

    return EXIT_SUCCESS;
}