#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <stdbool.h>

#define IDENTIFIANT_LEN 4  // 4 bytes for the identifier
#define DATA_LEN 8         // 8 bytes for the data
#define STOP_GO_DLC 5
#define VITESSE_DLC 6

typedef struct can_msg {
    uint8_t dlc;           // Data Length Code
    uint8_t *identifiant;  // Identifiant (29 bits)
    uint8_t *data;         // Data (64 bits)
} can_msg_t;

typedef enum {
    COMMAND_GO,
    COMMAND_STOP,
    COMMAND_VITESSE,
    COMMAND_UNKNOWN
} Command;

bool make_identifiant(uint8_t *identifiant, uint8_t prio, uint8_t id_com, uint8_t rep, uint16_t hash) {
    // Construction de l'identifiant (29 bits)
    identifiant[0] = (((prio & 0x0F) << 1) | (id_com & 0x80));
    identifiant[1] = ((id_com & 0x7F) << 1) | (rep & 0x80);
    identifiant[2] = (uint8_t)((hash & 0xFF00) >> 8);
    identifiant[3] = (hash & 0x00FF);
    return true;
}

bool make_data(uint8_t *data, uint32_t UID, uint32_t sub_cmd, uint8_t DLC) {
    // Construction des données (64 bits)
    data[0] = (UID & 0xFF000000) >> 24;
    data[1] = (UID & 0x00FF0000) >> 16;
    data[2] = (UID & 0x0000FF00) >> 8;
    data[3] = (UID & 0x000000FF);

    for (int i = 4; i < DLC; i++){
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
    }else {
        return COMMAND_UNKNOWN;
    }
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Only one argument is required, the name command (Go or Stop).\n");
        return EXIT_FAILURE;
    }

    // Création de la structure can_msg_t
    can_msg_t msg;
    // Variables de construction du message CAN
    uint8_t prio = 0;
    uint8_t id_com = 0;
    uint8_t rep = 0;
    uint16_t hash = 0x6760;
    uint32_t UID = 0x0;
    uint32_t sub_cmd  = 0;

    // Création des tableaux pour l'identifiant et les données
    uint8_t identifiant[IDENTIFIANT_LEN];
    uint8_t data[DATA_LEN];

    // Déterminer la commande à exécuter
    Command command = get_command_from_string(argv[1]);

    // En fonction de la commande (Go ou Stop)
    switch (command) {
        case COMMAND_GO:
            printf("Command is Go\n");
            sub_cmd = 0x01;
            msg.dlc = STOP_GO_DLC;
            if (!make_identifiant(identifiant, prio, id_com, rep, hash)) {
                fprintf(stderr, "Error creating the 'Go' command identifiant.\n");
                return EXIT_FAILURE;
            }
            if (!make_data(data, UID, sub_cmd, msg.dlc)) {
                fprintf(stderr, "Error creating the 'Go' command data.\n");
                return EXIT_FAILURE;
            }
            break;
        case COMMAND_STOP:
            printf("Command is Stop\n");
            msg.dlc = STOP_GO_DLC;
            sub_cmd = 0x00;
            if (!make_identifiant(identifiant, prio, id_com, rep, hash)) {
                fprintf(stderr, "Error creating the 'Stop' command identifiant.\n");
                return EXIT_FAILURE;
            }
            if (!make_data(data, UID, sub_cmd, msg.dlc)) {
                fprintf(stderr, "Error creating the 'Stop' command data.\n");
                return EXIT_FAILURE;
            }
            break;
        case COMMAND_VITESSE:
            id_com = 4;
            sub_cmd = 0x02;
            UID = 72;
            printf("Command is Vitesse\n");
            msg.dlc = VITESSE_DLC;
            sub_cmd = 0x00;
            if (!make_identifiant(identifiant, prio, id_com, rep, hash)) {
                fprintf(stderr, "Error creating the 'Stop' command identifiant.\n");
                return EXIT_FAILURE;
            }
            if (!make_data(data, UID, sub_cmd, msg.dlc)) {
                fprintf(stderr, "Error creating the 'Stop' command data.\n");
                return EXIT_FAILURE;
            }
            break;
        default:
            printf("Unknown command\n");
            return EXIT_FAILURE;
    }

    msg.identifiant = identifiant;
    msg.data = data;
    print_can_msg(&msg, msg.dlc);
    return EXIT_SUCCESS;
}
