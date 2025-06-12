/*
 * master_utils.c
 *
 *  Created on: Jun 12, 2025
 *      Author: tomandrivet
 */
#include "master_utils.h"

#include "canopen.h"

void send_next_sdo_config(master_config_t config, config_state_t state) {
    uint8_t temp_buf[4];
    uint8_t *data;
    uint16_t index;
    uint8_t subindex;

    switch (state) {
        case CONFIG_FREQ:
            index = INDEX_FREQ;
            subindex = 0x00;
            temp_buf[0] = config.freq & 0xFF;
            temp_buf[1] = (config.freq >> 8) & 0xFF;
            data = temp_buf;
            canopen_send_sdo_write(NODE_ID, 2, index, subindex, data);

#if DEBUG_PRINT
            printf("Sending FREQ: %d\n", config.freq);
#endif
            break;

        case CONFIG_SAT0_X:
            index = INDEX_SAT0; subindex = SUBIDX_POS_X;
            int16_t sat0_x = TO_Q14_1(config.satellites[0].x);
            temp_buf[0] = sat0_x & 0xFF;
            temp_buf[1] = (sat0_x >> 8) & 0xFF;
            data = temp_buf;
            canopen_send_sdo_write(NODE_ID, 2, index, subindex, data);

#if DEBUG_PRINT
            printf("Sending SAT0_X: %.1f\n", config.satellites[0].x);
#endif
            break;

        case CONFIG_SAT0_Y:
            index = INDEX_SAT0; subindex = SUBIDX_POS_Y;
            int16_t sat0_y = TO_Q14_1(config.satellites[0].y);
            temp_buf[0] = sat0_y & 0xFF;
            temp_buf[1] = (sat0_y >> 8) & 0xFF;
            data = temp_buf;
            canopen_send_sdo_write(NODE_ID, 2, index, subindex, data);

#if DEBUG_PRINT
            printf("Sending SAT0_Y: %.1f\n", config.satellites[0].y);
#endif
            break;

        case CONFIG_SAT0_TRIG:
            index = INDEX_SAT0; subindex = SUBIDX_TRIGGER;
            temp_buf[0] = config.satellites[0].trigger & 0xFF;
            temp_buf[1] = (config.satellites[0].trigger >> 8) & 0xFF;
            temp_buf[2] = (config.satellites[0].trigger >> 16) & 0xFF;
            temp_buf[3] = (config.satellites[0].trigger >> 24) & 0xFF;
            data = temp_buf;
            canopen_send_sdo_write(NODE_ID, 4, index, subindex, data);

#if DEBUG_PRINT
            printf("Sending SAT0_TRIG: %d\n", config.satellites[0].trigger);
#endif
            break;

        case CONFIG_SAT0_ECHO:
            index = INDEX_SAT0; subindex = SUBIDX_ECHO;
            temp_buf[0] = config.satellites[0].echo & 0xFF;
            temp_buf[1] = (config.satellites[0].echo >> 8) & 0xFF;
            temp_buf[2] = (config.satellites[0].echo >> 16) & 0xFF;
            temp_buf[3] = (config.satellites[0].echo >> 24) & 0xFF;
            data = temp_buf;
            canopen_send_sdo_write(NODE_ID, 4, index, subindex, data);

#if DEBUG_PRINT
            printf("Sending SAT0_ECHO: %d\n", config.satellites[0].echo);
#endif
            break;

        // Répéter pour SAT1
        case CONFIG_SAT1_X:
            index = INDEX_SAT1; subindex = SUBIDX_POS_X;
            int16_t sat1_x = TO_Q14_1(config.satellites[1].x);
            temp_buf[0] = sat1_x & 0xFF;
            temp_buf[1] = (sat1_x >> 8) & 0xFF;
            data = temp_buf;
            canopen_send_sdo_write(NODE_ID, 2, index, subindex, data);

#if DEBUG_PRINT
            printf("Sending SAT1_X: %.1f\n", config.satellites[1].x);
#endif
            break;

        case CONFIG_SAT1_Y:
            index = INDEX_SAT1; subindex = SUBIDX_POS_Y;
            int16_t sat1_y = TO_Q14_1(config.satellites[1].y);
            temp_buf[0] = sat1_y & 0xFF;
            temp_buf[1] = (sat1_y >> 8) & 0xFF;
            data = temp_buf;
            canopen_send_sdo_write(NODE_ID, 2, index, subindex, data);

#if DEBUG_PRINT
            printf("Sending SAT1_Y: %.1f\n", config.satellites[1].y);
#endif
            break;

        case CONFIG_SAT1_TRIG:
            index = INDEX_SAT1; subindex = SUBIDX_TRIGGER;
            temp_buf[0] = config.satellites[1].trigger & 0xFF;
            temp_buf[1] = (config.satellites[1].trigger >> 8) & 0xFF;
            temp_buf[2] = (config.satellites[1].trigger >> 16) & 0xFF;
            temp_buf[3] = (config.satellites[1].trigger >> 24) & 0xFF;
            data = temp_buf;
            canopen_send_sdo_write(NODE_ID, 4, index, subindex, data);

#if DEBUG_PRINT
            printf("Sending SAT1_TRIG: %d\n", config.satellites[1].trigger);
#endif
            break;

        case CONFIG_SAT1_ECHO:
            index = INDEX_SAT1; subindex = SUBIDX_ECHO;
            temp_buf[0] = config.satellites[1].echo & 0xFF;
            temp_buf[1] = (config.satellites[1].echo >> 8) & 0xFF;
            temp_buf[2] = (config.satellites[1].echo >> 16) & 0xFF;
            temp_buf[3] = (config.satellites[1].echo >> 24) & 0xFF;
            data = temp_buf;
            canopen_send_sdo_write(NODE_ID, 4, index, subindex, data);

#if DEBUG_PRINT
            printf("Sending SAT1_ECHO: %d\n", config.satellites[1].echo);
#endif
            break;

        // Répéter pour SAT2
        case CONFIG_SAT2_X:
            index = INDEX_SAT2; subindex = SUBIDX_POS_X;
            int16_t sat2_x = TO_Q14_1(config.satellites[2].x);
            temp_buf[0] = sat2_x & 0xFF;
            temp_buf[1] = (sat2_x >> 8) & 0xFF;
            data = temp_buf;
            canopen_send_sdo_write(NODE_ID, 2, index, subindex, data);

#if DEBUG_PRINT
            printf("Sending SAT2_X: %.1f\n", config.satellites[2].x);
#endif
            break;

        case CONFIG_SAT2_Y:
            index = INDEX_SAT2; subindex = SUBIDX_POS_Y;
            int16_t sat2_y = TO_Q14_1(config.satellites[2].y);
            temp_buf[0] = sat2_y & 0xFF;
            temp_buf[1] = (sat2_y >> 8) & 0xFF;
            data = temp_buf;
            canopen_send_sdo_write(NODE_ID, 2, index, subindex, data);

#if DEBUG_PRINT
            printf("Sending SAT2_Y: %.1f\n", config.satellites[2].y);
#endif
            break;

        case CONFIG_SAT2_TRIG:
            index = INDEX_SAT2; subindex = SUBIDX_TRIGGER;
            temp_buf[0] = config.satellites[2].trigger & 0xFF;
            temp_buf[1] = (config.satellites[2].trigger >> 8) & 0xFF;
            temp_buf[2] = (config.satellites[2].trigger >> 16) & 0xFF;
            temp_buf[3] = (config.satellites[2].trigger >> 24) & 0xFF;
            data = temp_buf;
            canopen_send_sdo_write(NODE_ID, 4, index, subindex, data);

#if DEBUG_PRINT
            printf("Sending SAT2_TRIG: %d\n", config.satellites[2].trigger);
#endif
            break;

        case CONFIG_SAT2_ECHO:
            index = INDEX_SAT2; subindex = SUBIDX_ECHO;
            temp_buf[0] = config.satellites[2].echo & 0xFF;
            temp_buf[1] = (config.satellites[2].echo >> 8) & 0xFF;
            temp_buf[2] = (config.satellites[2].echo >> 16) & 0xFF;
            temp_buf[3] = (config.satellites[2].echo >> 24) & 0xFF;
            data = temp_buf;
            canopen_send_sdo_write(NODE_ID, 4, index, subindex, data);

#if DEBUG_PRINT
            printf("Sending SAT2_ECHO: %d\n", config.satellites[2].echo);
#endif
            break;

        // Répéter pour SAT3
        case CONFIG_SAT3_X:
            index = INDEX_SAT3; subindex = SUBIDX_POS_X;
            int16_t sat3_x = TO_Q14_1(config.satellites[3].x);
            temp_buf[0] = sat3_x & 0xFF;
            temp_buf[1] = (sat3_x >> 8) & 0xFF;
            data = temp_buf;
            canopen_send_sdo_write(NODE_ID, 2, index, subindex, data);

#if DEBUG_PRINT
            printf("Sending SAT3_X: %.1f\n", config.satellites[3].x);
#endif
            break;

        case CONFIG_SAT3_Y:
            index = INDEX_SAT3; subindex = SUBIDX_POS_Y;
            int16_t sat3_y = TO_Q14_1(config.satellites[3].y);
            temp_buf[0] = sat3_y & 0xFF;
            temp_buf[1] = (sat3_y >> 8) & 0xFF;
            data = temp_buf;
            canopen_send_sdo_write(NODE_ID, 2, index, subindex, data);

#if DEBUG_PRINT
            printf("Sending SAT3_Y: %.1f\n", config.satellites[3].y);
#endif
            break;

        case CONFIG_SAT3_TRIG:
            index = INDEX_SAT3; subindex = SUBIDX_TRIGGER;
            temp_buf[0] = config.satellites[3].trigger & 0xFF;
            temp_buf[1] = (config.satellites[3].trigger >> 8) & 0xFF;
            temp_buf[2] = (config.satellites[3].trigger >> 16) & 0xFF;
            temp_buf[3] = (config.satellites[3].trigger >> 24) & 0xFF;
            data = temp_buf;
            canopen_send_sdo_write(NODE_ID, 4, index, subindex, data);

#if DEBUG_PRINT
            printf("Sending SAT3_TRIG: %d\n", config.satellites[3].trigger);
#endif
            break;

        case CONFIG_SAT3_ECHO:
            index = INDEX_SAT3; subindex = SUBIDX_ECHO;
            temp_buf[0] = config.satellites[3].echo & 0xFF;
            temp_buf[1] = (config.satellites[3].echo >> 8) & 0xFF;
            temp_buf[2] = (config.satellites[3].echo >> 16) & 0xFF;
            temp_buf[3] = (config.satellites[3].echo >> 24) & 0xFF;
            data = temp_buf;
            canopen_send_sdo_write(NODE_ID, 4, index, subindex, data);

#if DEBUG_PRINT
            printf("Sending SAT3_ECHO: %d\n", config.satellites[3].echo);
#endif
            break;

        // Répéter pour SAT4
        case CONFIG_SAT4_X:
            index = INDEX_SAT4; subindex = SUBIDX_POS_X;
            int16_t sat4_x = TO_Q14_1(config.satellites[4].x);
            temp_buf[0] = sat4_x & 0xFF;
            temp_buf[1] = (sat4_x >> 8) & 0xFF;
            data = temp_buf;
            canopen_send_sdo_write(NODE_ID, 2, index, subindex, data);

#if DEBUG_PRINT
            printf("Sending SAT4_X: %.1f\n", config.satellites[4].x);
#endif
            break;

        case CONFIG_SAT4_Y:
            index = INDEX_SAT4; subindex = SUBIDX_POS_Y;
            int16_t sat4_y = TO_Q14_1(config.satellites[4].y);
            temp_buf[0] = sat4_y & 0xFF;
            temp_buf[1] = (sat4_y >> 8) & 0xFF;
            data = temp_buf;
            canopen_send_sdo_write(NODE_ID, 2, index, subindex, data);

#if DEBUG_PRINT
            printf("Sending SAT4_Y: %.1f\n", config.satellites[4].y);
#endif
            break;

        case CONFIG_SAT4_TRIG:
            index = INDEX_SAT4; subindex = SUBIDX_TRIGGER;
            temp_buf[0] = config.satellites[4].trigger & 0xFF;
            temp_buf[1] = (config.satellites[4].trigger >> 8) & 0xFF;
            temp_buf[2] = (config.satellites[4].trigger >> 16) & 0xFF;
            temp_buf[3] = (config.satellites[4].trigger >> 24) & 0xFF;
            data = temp_buf;
            canopen_send_sdo_write(NODE_ID, 4, index, subindex, data);

#if DEBUG_PRINT
            printf("Sending SAT4_TRIG: %d\n", config.satellites[4].trigger);
#endif
            break;

        case CONFIG_SAT4_ECHO:
            index = INDEX_SAT4; subindex = SUBIDX_ECHO;
            temp_buf[0] = config.satellites[4].echo & 0xFF;
            temp_buf[1] = (config.satellites[4].echo >> 8) & 0xFF;
            temp_buf[2] = (config.satellites[4].echo >> 16) & 0xFF;
            temp_buf[3] = (config.satellites[4].echo >> 24) & 0xFF;
            data = temp_buf;
            canopen_send_sdo_write(NODE_ID, 4, index, subindex, data);

#if DEBUG_PRINT
            printf("Sending SAT4_ECHO: %d\n", config.satellites[4].echo);
#endif
            break;

        // Répéter pour SAT5
        case CONFIG_SAT5_X:
            index = INDEX_SAT5; subindex = SUBIDX_POS_X;
            int16_t sat5_x = TO_Q14_1(config.satellites[5].x);
            temp_buf[0] = sat5_x & 0xFF;
            temp_buf[1] = (sat5_x >> 8) & 0xFF;
            data = temp_buf;
            canopen_send_sdo_write(NODE_ID, 2, index, subindex, data);

#if DEBUG_PRINT
            printf("Sending SAT5_X: %.1f\n", config.satellites[5].x);
#endif
            break;

        case CONFIG_SAT5_Y:
            index = INDEX_SAT5; subindex = SUBIDX_POS_Y;
            int16_t sat5_y = TO_Q14_1(config.satellites[5].y);
            temp_buf[0] = sat5_y & 0xFF;
            temp_buf[1] = (sat5_y >> 8) & 0xFF;
            data = temp_buf;
            canopen_send_sdo_write(NODE_ID, 2, index, subindex, data);

#if DEBUG_PRINT
            printf("Sending SAT5_Y: %.1f\n", config.satellites[5].y);
#endif
            break;

        case CONFIG_SAT5_TRIG:
            index = INDEX_SAT5; subindex = SUBIDX_TRIGGER;
            temp_buf[0] = config.satellites[5].trigger & 0xFF;
            temp_buf[1] = (config.satellites[5].trigger >> 8) & 0xFF;
            temp_buf[2] = (config.satellites[5].trigger >> 16) & 0xFF;
            temp_buf[3] = (config.satellites[5].trigger >> 24) & 0xFF;
            data = temp_buf;
            canopen_send_sdo_write(NODE_ID, 4, index, subindex, data);

#if DEBUG_PRINT
            printf("Sending SAT5_TRIG: %d\n", config.satellites[5].trigger);
#endif
            break;

        case CONFIG_SAT5_ECHO:
            index = INDEX_SAT5; subindex = SUBIDX_ECHO;
            temp_buf[0] = config.satellites[5].echo & 0xFF;
            temp_buf[1] = (config.satellites[5].echo >> 8) & 0xFF;
            temp_buf[2] = (config.satellites[5].echo >> 16) & 0xFF;
            temp_buf[3] = (config.satellites[5].echo >> 24) & 0xFF;
            data = temp_buf;
            canopen_send_sdo_write(NODE_ID, 4, index, subindex, data);

#if DEBUG_PRINT
            printf("Sending SAT5_ECHO: %d\n", config.satellites[5].echo);
#endif
            break;

        case CONFIG_COMPLETE:

#if DEBUG_PRINT
            printf("Configuration complete! Switching to OPERATIONAL\n");
#endif
            canopen_send_NMT(CODE_FUNC_NMT_ENTER_OP, NODE_ID);
            break;

        default:
            break;
    }
}

