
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
#include "master_utils.h"
#include "gui.h"

#define DEBUG_PRINT 0

#define REFRESH_HZ 2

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

uart_instance_t uart0;
struct circbuf buf;

static config_state_t current_config_state = CONFIG_IDLE;
static bool config_in_progress = false;
static bool sdo_error_received = false;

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
        send_next_sdo_config(config, current_config_state);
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
            send_next_sdo_config(config, current_config_state);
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
