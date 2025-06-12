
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

#include "gui.h"

#define DEBUG_PRINT 0

#define TRAIN_UID 72

#define NODE_ID 0x42

typedef struct {
	int16_t x;
	int16_t y;
	uint8_t status;
} point_can_t;

uart_instance_t uart0;
struct circbuf buf;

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
    /*uint8_t status = can_received_msg.data[0] & 0x7F;
    static canopen_state_t previous_status = STATE_INVALID; // pour etre sur que previous status ne vaut pas status
    static bool nmt_sent = false; // Permet de ne pas renvoyer de demande de changement en boucle

    // 1. Si on est en PRE-OP, on (re)demande de passer en OP
    if (status == STATE_PREOP && !nmt_sent) {
        send_NMT(CODE_FUNC_NMT_ENTER_OP, NODE_ID);
        nmt_sent = true;
    }

    // 2. Si changement PRE-OP vers OP, on envoie la config
    if (previous_status == STATE_PREOP && status == STATE_OPERATIONAL) {
        uint8_t temp_buf[4];
        uint8_t *data = get_le_intervall(temp_buf);
        send_sdo_write(NODE_ID, SIZE_ACCEL, INDEX_ACCEL_INTERVAL, SUBINDEX_START, data);
    }

    // 3. Si retour en PRE-OP, on réarme tout pour pouvoir recommencer
    if (status == STATE_PREOP && previous_status == STATE_OPERATIONAL) {
        nmt_sent = false;
    }

    previous_status = status;
    heartbeat_received = true;*/
	callback_ack(CANOPEN_HEARTBEAT_CALLBACK);
}

int main(void) {

	time_init();

	uart0.port = (LPC_UART_TypeDef *)LPC_UART0;
	uart0.tx_rx_routing_0 = 0b0101 << 4;
	uart0.buf = &buf;

	uart_init(&uart0, 115200);

    can_config(LPC_CAN1, 250000);
	canopen_init(LPC_CAN1);

	//callback_register(CANOPEN_SDO_CALLBACK, &can_receive_sdo);
	callback_register(CANOPEN_PDO_CALLBACK, &can_receive_pdo);
	callback_register(CANOPEN_HEARTBEAT_CALLBACK, &can_receive_hb);
	//callback_register(CANOPEN_NMT_CALLBACK, &can_receive_nmt);

	//gui_init();

    while(1) {
    	callback_manage();
        //handle_navigation();

        //delay_ms(10);
    }

    return 0;
}
