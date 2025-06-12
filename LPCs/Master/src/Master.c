
#ifdef __USE_CMSIS
#include "LPC17xx.h"
#endif

#include <time.h>
#include <uart.h>
#include <can.h>
#include <canopen.h>
#include <callback.h>
#include <lcd.h>
#include <circular_buffer.h>
#include <obj_dict.h>
#include "gui.h"

#define DEBUG_PRINT 1

#define TRAIN_UID 72

#define REFRESH_HZ 2

// Configuration des satellites à envoyer au receiver
typedef struct {
    double x, y;
    uint32_t trigger, echo;
} satellite_config_t;

typedef struct {
    uint16_t freq;
    satellite_config_t satellites[6];
} master_config_t;

typedef struct {
	int16_t x;
	int16_t y;
	uint8_t status;
} point_can_t;

// Configuration à envoyer au receiver
master_config_t config = {
	.freq = REFRESH_HZ, // HZ
    .satellites = {
        {SAT0_POS_X, SAT0_POS_Y, SAT0_TRIG, SAT0_ECHO},
        {SAT1_POS_X, SAT1_POS_Y, SAT1_TRIG, SAT1_ECHO},
        {SAT2_POS_X, SAT2_POS_Y, SAT2_TRIG, SAT2_ECHO},
        {SAT3_POS_X, SAT3_POS_Y, SAT3_TRIG, SAT3_ECHO},
        {SAT4_POS_X, SAT4_POS_Y, SAT4_TRIG, SAT4_ECHO},
        {SAT5_POS_X, SAT5_POS_Y, SAT5_TRIG, SAT5_ECHO}
    }
};

// État de la configuration SDO
typedef enum {
    CONFIG_IDLE,
    CONFIG_FREQ,
    CONFIG_SAT0_X, CONFIG_SAT0_Y, CONFIG_SAT0_TRIG, CONFIG_SAT0_ECHO,
    CONFIG_SAT1_X, CONFIG_SAT1_Y, CONFIG_SAT1_TRIG, CONFIG_SAT1_ECHO,
    CONFIG_SAT2_X, CONFIG_SAT2_Y, CONFIG_SAT2_TRIG, CONFIG_SAT2_ECHO,
    CONFIG_SAT3_X, CONFIG_SAT3_Y, CONFIG_SAT3_TRIG, CONFIG_SAT3_ECHO,
    CONFIG_SAT4_X, CONFIG_SAT4_Y, CONFIG_SAT4_TRIG, CONFIG_SAT4_ECHO,
    CONFIG_SAT5_X, CONFIG_SAT5_Y, CONFIG_SAT5_TRIG, CONFIG_SAT5_ECHO,
    CONFIG_COMPLETE
} config_state_t;

uart_instance_t uart0;
struct circbuf buf;

static config_state_t current_config_state = CONFIG_IDLE;
static bool config_in_progress = false;
static bool sdo_error_received = false;

#define TO_Q14_1(x) ((int16_t)((x) * 100.0))

void send_sat_pos(uint32_t index, uint32_t subindex, float sat_pos) {
    int16_t sat0_x = TO_Q14_1(sat_pos);
    uint8_t data[4];
    data[0] = sat0_x & 0xFF;
    data[1] = (sat0_x >> 8) & 0xFF;
    canopen_send_sdo_write(NODE_ID, 2, index, subindex, (uint8_t *)data);
}

void send_next_sdo_config(void) {

    uint8_t data[4];
    switch (current_config_state) {
        case CONFIG_FREQ:
            data[0] = config.freq & 0xFF;
            data[1] = (config.freq >> 8) & 0xFF;
            canopen_send_sdo_write(NODE_ID, 2, INDEX_FREQ, 0x0, (uint8_t *)data);

#if DEBUG_PRINT
            printf("Sending FREQ: %d\n", config.freq);
#endif
            break;

        case CONFIG_SAT0_X:
        	send_sat_pos(INDEX_SAT0, SUBIDX_POS_X, config.satellites[0].x);
#if DEBUG_PRINT
            printf("Sending SAT0_X: %.1f\n", config.satellites[0].x);
#endif
            break;

        case CONFIG_SAT0_Y:
        	send_sat_pos(INDEX_SAT0, SUBIDX_POS_Y, config.satellites[0].y);

#if DEBUG_PRINT
            printf("Sending SAT0_Y: %.1f\n", config.satellites[0].y);
#endif
            break;

        case CONFIG_SAT0_TRIG:
        	send_sat_pos(INDEX_SAT0, SUBIDX_TRIGGER, config.satellites[0].trigger);

#if DEBUG_PRINT
            printf("Sending SAT0_TRIG: %d\n", config.satellites[0].trigger);
#endif
            break;

        case CONFIG_SAT0_ECHO:
        	send_sat_pos(INDEX_SAT0, SUBIDX_ECHO, config.satellites[0].echo);

#if DEBUG_PRINT
            printf("Sending SAT0_ECHO: %d\n", config.satellites[0].echo);
#endif
            break;

        // Répéter pour SAT1
        case CONFIG_SAT1_X:
        	send_sat_pos(INDEX_SAT1, SUBIDX_POS_X, config.satellites[1].x);

#if DEBUG_PRINT
            printf("Sending SAT1_X: %.1f\n", config.satellites[1].x);
#endif
            break;

        case CONFIG_SAT1_Y:
        	send_sat_pos(INDEX_SAT1, SUBIDX_POS_Y, config.satellites[1].y);

#if DEBUG_PRINT
            printf("Sending SAT1_Y: %.1f\n", config.satellites[1].y);
#endif
            break;

        case CONFIG_SAT1_TRIG:
        	send_sat_pos(INDEX_SAT1, SUBIDX_TRIGGER, config.satellites[1].trigger);

#if DEBUG_PRINT
            printf("Sending SAT1_TRIG: %d\n", config.satellites[1].trigger);
#endif
            break;

        case CONFIG_SAT1_ECHO:
        	send_sat_pos(INDEX_SAT1, SUBIDX_ECHO, config.satellites[1].echo);

#if DEBUG_PRINT
            printf("Sending SAT1_ECHO: %d\n", config.satellites[1].echo);
#endif
            break;

        // Répéter pour SAT2
        case CONFIG_SAT2_X:
        	send_sat_pos(INDEX_SAT2, SUBIDX_POS_X, config.satellites[2].x);

#if DEBUG_PRINT
            printf("Sending SAT2_X: %.1f\n", config.satellites[2].x);
#endif
            break;

        case CONFIG_SAT2_Y:
        	send_sat_pos(INDEX_SAT2, SUBIDX_POS_Y, config.satellites[2].y);

#if DEBUG_PRINT
            printf("Sending SAT2_Y: %.1f\n", config.satellites[2].y);
#endif
            break;

        case CONFIG_SAT2_TRIG:
        	send_sat_pos(INDEX_SAT2, SUBIDX_TRIGGER, config.satellites[2].trigger);

#if DEBUG_PRINT
            printf("Sending SAT2_TRIG: %d\n", config.satellites[2].trigger);
#endif
            break;

        case CONFIG_SAT2_ECHO:
        	send_sat_pos(INDEX_SAT2, SUBIDX_ECHO, config.satellites[2].echo);

#if DEBUG_PRINT
            printf("Sending SAT2_ECHO: %d\n", config.satellites[2].echo);
#endif
            break;

        // Répéter pour SAT3
        case CONFIG_SAT3_X:
        	send_sat_pos(INDEX_SAT3, SUBIDX_POS_X, config.satellites[3].x);

#if DEBUG_PRINT
            printf("Sending SAT3_X: %.1f\n", config.satellites[3].x);
#endif
            break;

        case CONFIG_SAT3_Y:
        	send_sat_pos(INDEX_SAT3, SUBIDX_POS_Y, config.satellites[3].y);

#if DEBUG_PRINT
            printf("Sending SAT3_Y: %.1f\n", config.satellites[3].y);
#endif
            break;

        case CONFIG_SAT3_TRIG:
        	send_sat_pos(INDEX_SAT3, SUBIDX_TRIGGER, config.satellites[3].trigger);

#if DEBUG_PRINT
            printf("Sending SAT3_TRIG: %d\n", config.satellites[3].trigger);
#endif
            break;

        case CONFIG_SAT3_ECHO:
        	send_sat_pos(INDEX_SAT3, SUBIDX_ECHO, config.satellites[3].echo);

#if DEBUG_PRINT
            printf("Sending SAT3_ECHO: %d\n", config.satellites[3].echo);
#endif
            break;

        // Répéter pour SAT4
        case CONFIG_SAT4_X:
        	send_sat_pos(INDEX_SAT4, SUBIDX_POS_X, config.satellites[4].x);

#if DEBUG_PRINT
            printf("Sending SAT4_X: %.1f\n", config.satellites[4].x);
#endif
            break;

        case CONFIG_SAT4_Y:
        	send_sat_pos(INDEX_SAT4, SUBIDX_POS_Y, config.satellites[4].y);

#if DEBUG_PRINT
            printf("Sending SAT4_Y: %.1f\n", config.satellites[4].y);
#endif
            break;

        case CONFIG_SAT4_TRIG:
        	send_sat_pos(INDEX_SAT4, SUBIDX_TRIGGER, config.satellites[4].trigger);

#if DEBUG_PRINT
            printf("Sending SAT4_TRIG: %d\n", config.satellites[4].trigger);
#endif
            break;

        case CONFIG_SAT4_ECHO:
        	send_sat_pos(INDEX_SAT4, SUBIDX_ECHO, config.satellites[4].echo);

#if DEBUG_PRINT
            printf("Sending SAT4_ECHO: %d\n", config.satellites[4].echo);
#endif
            break;

        // Répéter pour SAT5
        case CONFIG_SAT5_X:
        	send_sat_pos(INDEX_SAT5, SUBIDX_POS_X, config.satellites[5].x);

#if DEBUG_PRINT
            printf("Sending SAT5_X: %.1f\n", config.satellites[5].x);
#endif
            break;

        case CONFIG_SAT5_Y:
        	send_sat_pos(INDEX_SAT5, SUBIDX_POS_Y, config.satellites[5].y);

#if DEBUG_PRINT
            printf("Sending SAT5_Y: %.1f\n", config.satellites[5].y);
#endif
            break;

        case CONFIG_SAT5_TRIG:
        	send_sat_pos(INDEX_SAT5, SUBIDX_TRIGGER, config.satellites[5].trigger);

#if DEBUG_PRINT
            printf("Sending SAT5_TRIG: %d\n", config.satellites[5].trigger);
#endif
            break;

        case CONFIG_SAT5_ECHO:
        	send_sat_pos(INDEX_SAT5, SUBIDX_ECHO, config.satellites[5].echo);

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

void can_receive_pdo(uint32_t flag, void *data, uint32_t data_len) {

	can_msg_t msg = *(can_msg_t *)data;

	point_can_t point = *(point_can_t *)msg.data;

#if DEBUG_PRINT
	printf("Point with %d %d (Status: %d)\n", point.x/100, point.y/100, point.status);
#endif

	circbuf_put_array(&buf, (uint8_t *)&point, sizeof(point_can_t));

	uart_send(&uart0);

	callback_ack(CANOPEN_PDO_CALLBACK);
}

void can_receive_hb(uint32_t flag, void *data, uint32_t data_len) {
	can_msg_t can_received_msg = *(can_msg_t *)data;
    uint8_t status = can_received_msg.data[0] & 0x7F;
    static canopen_state_t previous_status = STATE_INVALID;

    if (status == STATE_OPERATIONAL) {
    	config_in_progress = false;
    }

    // Si on passe en PRE-OP et qu'aucune configuration n'est en cours
    if (status == STATE_PREOP && !config_in_progress && !sdo_error_received) {

#if DEBUG_PRINT
        printf("Node in PRE-OP, starting SDO configuration sequence\n");
#endif
        config_in_progress = true;
        current_config_state = CONFIG_FREQ;
        sdo_error_received = false;
        send_next_sdo_config();
    }

    // Reset des flags si on revient en PRE-OP depuis un autre état
    if (status == STATE_PREOP && previous_status != STATE_PREOP) {
        sdo_error_received = false;
        if (!config_in_progress) {
#if DEBUG_PRINT
            printf("Node back to PRE-OP, ready for new configuration\n");
#endif
        }
    }

    previous_status = status;
    callback_ack(CANOPEN_HEARTBEAT_CALLBACK);
}

void can_receive_sdo(uint32_t flag, void *data, uint32_t data_len) {
    can_msg_t can_received_msg = *(can_msg_t *)data;

    // Vérifier si c'est une réponse SDO positive
    if (can_received_msg.data[0] == SDO_ANSWER_WRITE_CMD) { // SDO response success
#if DEBUG_PRINT
        printf("SDO config step completed successfully\n");
#endif

        // Passer à l'étape suivante
        if (current_config_state < CONFIG_COMPLETE) {
            current_config_state++;
            send_next_sdo_config();
        }
    }
    else if (can_received_msg.data[0] == SDO_ABORD_COMMAND) { // SDO error
#if DEBUG_PRINT
        printf("SDO error received during configuration\n");
#endif
        sdo_error_received = true;
        config_in_progress = false;
        current_config_state = CONFIG_IDLE;
        // error
    }

    callback_ack_flag(CANOPEN_SDO_CALLBACK, flag);
}

int main(void) {

	time_init();
	gui_init();

	uart0.port = (LPC_UART_TypeDef *)LPC_UART0;
	uart0.tx_rx_routing_0 = 0b0101 << 4;
	uart0.buf = &buf;

	uart_init(&uart0, 115200);

    can_config(LPC_CAN1, 250000);
	canopen_init(LPC_CAN1);

	callback_register(CANOPEN_PDO_CALLBACK, &can_receive_pdo);
	callback_register(CANOPEN_HEARTBEAT_CALLBACK, &can_receive_hb);
	callback_register(CANOPEN_SDO_CALLBACK, &can_receive_sdo);

    while(1) {
    	callback_manage();
        handle_navigation();
    }

    return 0;
}
