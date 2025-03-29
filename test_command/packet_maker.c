#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <stdbool.h>

#define PACKET_LEN 13

typedef enum {
    COMMAND_GO,
    COMMAND_STOP,
    COMMAND_UNKNOWN
} Command;

uint8_t *create_tab(int len){
    uint8_t *tab = calloc(len, sizeof(*tab));
    if (NULL == tab){
        fprintf(stderr, "Allocating cmd tab error.\n");
        exit(EXIT_FAILURE);
    }
    return tab;
}

void free_tab(uint8_t *tab){
    if (NULL != tab){
        free(tab);
        tab = NULL;
    }
}

bool make_command(uint8_t *tab, uint8_t prio, uint8_t id_com, uint8_t rep, uint16_t hash, uint8_t DLC, uint32_t UID, uint32_t sub_cmd){
    if (prio > 0xF){
        fprintf(stderr, "Priority isn't represented with 4 bits.\n");
        return false;
    }
    uint8_t rep_bit = 0;
    tab[0] = (((prio & 0x0F) << 1) | (id_com & 0x80));
    tab[1] = ((id_com & 0x7F) << 1) | rep;
    tab[2] = (hash & 0xFF00);
    tab[3] = (hash & 0x00FF);
    tab[4] = (((DLC & 0x0F) << 4) | (UID & 0xF0000000));
    tab[5] = (UID & 0x0FF00000);
    tab[5] = (UID & 0x000FF000);
    tab[5] = (UID & 0x00000FF0);
    tab[5] = (((UID & 0x0000000F) << 4) | (sub_cmd & 0xF0));

    return true;
}

Command get_command_from_string(const char *command) {
    if (strcmp(command, "Go") == 0) {
        return COMMAND_GO;
    } else if (strcmp(command, "Stop") == 0) {
        return COMMAND_STOP;
    } else {
        return COMMAND_UNKNOWN;
    }
}

int main(int argc, char *argv[]){
    if (2 != argc){
        fprintf(stderr, "Only one argument is required, the name command.\n");
        return EXIT_FAILURE;
    }

    uint8_t *cmd = create_tab(PACKET_LEN);
    Command command = get_command_from_string(argv[1]);

    switch (command) {
        case COMMAND_GO:
            printf("Command is Go\n");
            break;
        case COMMAND_STOP:
            printf("Command is Stop\n");
            break;
        default:
            printf("Unknown command\n");
            break;
    }

    free_tab(cmd);

    return EXIT_SUCCESS;
}