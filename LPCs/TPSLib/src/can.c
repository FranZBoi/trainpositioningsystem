/*
 * can.c
 *
 *  Created on: Mar 21, 2025
 *      Author: tomandrivet
 */
#include "LPC17xx.h"
#include <stdint.h>
#include <string.h>
#include <can.h>
#include <callback.h>
#include <time.h>

void can_check_interrupt(LPC_CAN_TypeDef *can, uint32_t status, uint32_t trigger) {
	if (status & 1) {

		can_msg_t received_message;

		uint32_t message_info = can->RFS;

		received_message.dlc = (message_info >> 16) & 0xF;
		received_message.rtr = (message_info >> 30) & 1;
		received_message.type = (message_info >> 31) & 1;

		if (received_message.type) {
			received_message.id = can->RID & 0x1FFFFFFF;
		} else {
			received_message.id = can->RID & 0x7FF;
		}

        uint32_t dataA = can->RDA;

    	for (uint32_t i = 0; i < 4; i++) {
    		if (received_message.dlc >= i + 1) {
    			received_message.data[i] = (dataA >> (i * 8)) & 0xFF;
    		} else {
    			received_message.data[i] = 0;
    		}
    	}

        uint32_t dataB = can->RDB;

    	for (uint32_t i = 4; i < 8; i++) {
    		if (received_message.dlc >= i + 1) {
    			received_message.data[i] = (dataB >> ((i - 4) * 8)) & 0xFF;
    		} else {
    			received_message.data[i] = 0;
    		}
    	}

    	/*
    	 * Release the Receive Buffer
    	 *
    	 * 2: Release Receive Buffer. When 1, The information in the Receive Buffer (consisting of CANxRFS, CANxRID, and if applicable the CANxRDA and CANxRDB registers) is released, and becomes eligible for replacement by the next received frame. If the next received frame is not available, writing this command clears the RBS bit in the Status Register(s).
    	 *
    	 * Table 318, Page 353
    	 */
    	can->CMR = 1 << 2;

        callback_trigger(CAN_CALLBACK, trigger, &received_message, sizeof(can_msg_t));
	}
}

void CAN_IRQHandler(void) {

	can_check_interrupt(LPC_CAN1, LPC_CAN1->ICR, 1);
	can_check_interrupt(LPC_CAN2, LPC_CAN2->ICR, 2);
}

uint32_t can_config_btr(uint32_t can_baudrate) {
    // Total duration of one CAN bit (in CAN clock cycles)
    uint32_t cycles_per_bit = SystemCoreClock / can_baudrate;

    // Select a BRP value to achieve an integer number of time quanta (tq)
    // Target around 20 tq per bit for CAN communication
    uint32_t brp = (cycles_per_bit / 20);

    // Actual recalculated tq
    uint32_t tq = brp;

    uint32_t tq_per_bit = cycles_per_bit / tq;

    // Set the sample point at approximately 75% of the bit duration
    uint32_t sample_point = (tq_per_bit * 75) / 100;

    // Sync Segment = 1 tq (fixed)
    // TSEG1 = Propagation Segment + Phase Segment1 = (sample_point - Sync)
    // TSEG2 = remaining tq_per_bit - sample_point
    uint32_t tseg1 = sample_point - 1;
    uint32_t tseg2 = tq_per_bit - sample_point;

    // Limit according to datasheet
    if (tseg1 > 15) tseg1 = 15;
    if (tseg2 > 7) tseg2 = 7; // TSEG2 smaller

    // SJW maximum 3 tq
    uint32_t sjw = ((tseg2 > 3) ? 3 : tseg2);

    return ((sjw - 1) << 14) | ((tseg1 - 1) << 16) | ((tseg2 - 1) << 20) | (brp - 1);
}

void can_config(LPC_CAN_TypeDef *can, uint32_t can_baudrate) {
	if (can == LPC_CAN1) {

		/*
		 * Enable the CAN1 interface power
		 *
		 * Table 46, Page 63
		 */
		LPC_SC->PCONP |= 1 << 13;

		/*
		 * Enable RD1, TD1
		 *
		 * Table 80, Page 108
		 */
		LPC_PINCON->PINSEL0 |= 0b1111 << 10;

	} else if (can == LPC_CAN2) {

		/*
		 * Enable the CAN2 interface power
		 *
		 * Table 46, Page 63
		 */
		LPC_SC->PCONP |= 1 << 14;

		/*
		 * Enable RD2, TD2
		 *
		 * Table 80, Page 108
		 */
		LPC_PINCON->PINSEL0 |= 0b1010 << 8;
	}

	/*
	 * Peripheral clock selection for CAN1, CAN2 & CAN Acceptance Filter
	 *
	 * 00 PCLK_peripheral = CCLK/4
	 * 01 PCLK_peripheral = CCLK
	 * 10 PCLK_peripheral = CCLK/2
	 * 11 PCLK_peripheral = CCLK/8, except for CAN1, CAN2, and CAN filtering when “11” selects = CCLK/6.
	 *
	 * Table 41, Page 57
	 */
	LPC_SC->PCLKSEL0 |= (0b01 << 26) | (0b01 << 28) | (0b01 << 30);

	/*
	 * Acceptance Filter Mode Register
	 *
	 * Table 342, Page 377
	 */
	LPC_CANAF->AFMR = 0x02;

	/*
	 * 0: Enable Reset Mode (for configure Can Controller)
	 *
	 * Table 317, Page 352
	 */
	can->MOD = 0b1;

	/*
	 *   23   : Sampling
	 * [22:20]: TESG2 The delay from the sample point to the next nominal sync point is (this value plus one) CAN clocks. The nominal CAN bit time is (this value plus the value in TSEG1 plus 3) CAN clocks.
	 * [19:16]: TESG1 The delay from the nominal Sync point to the sample point is (this value plus one) CAN clocks
	 * [15:14]: The Synchronization Jump Width is (this value plus one) CAN clocks
	 * [9:0]  : Baud Rate Prescaler. The APB clock is divided by (this value plus one) to produce the CAN clock
	 *
	 * Table 322, Page 361
	 */
	can->BTR = can_config_btr(can_baudrate);

	/*
	 * Enable interruptions
	 *
	 * 2: Error Warning Interrupt Enable. If the Error or Bus Status change (see Status Register), the CAN Controller requests the respective interrupt.
	 * 1: Transmit Interrupt Enable for Buffer1. When a message has been successfully transmitted out of TXB1 or Transmit Buffer 1 is accessible again (e.g. after an Abort Transmission command), the CAN Controller requests the respective interrupt.
	 * 0: Receiver Interrupt Enable. When the Receive Buffer Status is 'full', the CAN Controller requests the respective interrupt.
	 *
	 * Table 321, Page 360-361
	 */
	can->IER = 0b1;

	NVIC_EnableIRQ(CAN_IRQn);

	/*
	 * 0: Disable Reset Mode
	 */
	can->MOD = 0b0;
}

void can_send_buf(LPC_CAN_TypeDef *can, can_msg_t *msg, volatile uint32_t *TFI, volatile uint32_t *TID, volatile uint32_t *TDA, volatile uint32_t *TDB, uint32_t buf_num) {
	/*
	 *   31   : FF. If this bit is 0, the next transmit message will be sent with an 11-bit Identifier (standard frame format), while if it’s 1, the message will be sent with a 29-bit Identifier (extended frame format).
	 *   30   : RTR. This value is sent in the RTR bit of the next transmit message. If this bit is 0, the number of data bytes called out by the DLC field are sent from the CANxTDA and CANxTDB registers. If this bit is 1, a Remote Frame is sent, containing a request for that number of bytes.
     * [19:16]: DLC. Data Length Code. This value is sent in the DLC field of the next transmit message. In addition, if RTR = 0, this value controls the number of Data bytes sent in the next transmit message, from the CANxTDA and CANxTDB registers: 0000-0111 = 0-7 bytes; 1xxx = 8 bytes.
     *  [7:0] : PRIO. If the TPM (Transmit Priority Mode) bit in the CANxMOD register is set to 1, enabled Tx Buffers contend for the right to send their messages based on this field. The buffer with the lowest TX Priority value wins the prioritization and is sent first.
     *
	 * Table 330, Page 367
	 */
	*TFI = ((msg->type & 1) << 31) | ((msg->rtr & 1) << 30) | ((msg->dlc & 0xF) << 16);

	/*
	 * [10:0]: The 11-bit Identifier to be sent in the next transmit message.
	 *
	 * OR
	 *
	 * [28:0]: The 29-bit Identifier to be sent in the next transmit message.
	 *
	 * Table 331-332, Page 368-369
	 */
	*TID = msg->id & 0x7FF;

	uint32_t dataA = 0;
	for (uint32_t i = 0; i < 4; i++)
		if (msg->dlc >= i + 1)
			dataA |= (msg->data[i] << (i * 8));

	/*
	 * [31:24]: Data 4. If RTR = 0 and DLC ≥ 0100 in the corresponding CANxTFI, this byte is sent as the 4th Data byte of the next transmit message.
	 * [23:16]: Data 3. If RTR = 0 and DLC ≥ 0011 in the corresponding CANxTFI, this byte is sent as the 3rd Data byte of the next transmit message.
     * [15:8] : Data 2. If RTR = 0 and DLC ≥ 0010 in the corresponding CANxTFI, this byte is sent as the 2nd Data byte of the next transmit message.
     * [7:0]  : Data 1. If RTR = 0 and DLC ≥ 0001 in the corresponding CANxTFI, this byte is sent as the first Data byte of the next transmit message.
     *
	 * Table 333, Page 369
	 */
	*TDA = dataA;

	uint32_t dataB = 0;
	for (uint32_t i = 0; i < 4; i++)
		if (msg->dlc >= i + 5)
			dataB |= (msg->data[i + 4] << (i * 8));

	/*
	 * [31:24]: Data 8. If RTR = 0 and DLC ≥ 1000 in the corresponding CANxTFI, this byte is sent as the 8th Data byte of the next transmit message.
	 * [23:16]: Data 7. If RTR = 0 and DLC ≥ 0111 in the corresponding CANxTFI, this byte is sent as the 7th Data byte of the next transmit message.
     * [15:8] : Data 6. If RTR = 0 and DLC ≥ 0110 in the corresponding CANxTFI, this byte is sent as the 6th Data byte of the next transmit message.
     * [7:0]  : Data 5. If RTR = 0 and DLC ≥ 0101 in the corresponding CANxTFI, this byte is sent as the 5th Data byte of the next transmit message.
     *
	 * Table 334, Page 369
	 */
	*TDB = dataB;

	/*
	 * 7: Select Tx Buffer 3
	 * 6: Select Tx Buffer 2
	 * 5: Select Tx Buffer 1
	 * 0: Transmission Request. When 1, the message, previously written to the CANxTFI, CANxTID, and optionally the CANxTDA and CANxTDB registers, is queued for transmission from the selected Transmit Buffer.
	 *
	 * Table 318, Page 353
	 */
	can->CMR = (1 << ((buf_num - 1) + 5)) | 1;
}

int can_send_simple(LPC_CAN_TypeDef *can, uint32_t id, uint8_t rtr, uint8_t type, uint8_t dlc, uint8_t *data) {
	can_msg_t msg = {
		.id = id,
		.rtr = rtr,
		.type = type,
		.dlc = dlc
	};
	memcpy(msg.data, data, dlc);

	return can_send(can, &msg);
}

int can_send(LPC_CAN_TypeDef *can, can_msg_t *msg) {

	uint32_t time = time_current();

	uint32_t max_time = time + CAN_WAIT_TIMEOUT;

	// A do while to make sure the message has a buffer available
	do {

		/*
		 * Check for buffer 1, 2, 3 free
		 */
		uint32_t status = can->SR;

		// Buffer 1
		if ((status >> 3) & 1) {

			can_send_buf(can, msg, &can->TFI1, &can->TID1, &can->TDA1, &can->TDB1, 1);
			return 0;
		}

		// Buffer 2
		if ((status >> 11) & 1) {

			can_send_buf(can, msg, &can->TFI2, &can->TID2, &can->TDA2, &can->TDB2, 2);
			return 0;
		}

		// Buffer 3
		if ((status >> 19) & 1) {

			can_send_buf(can, msg, &can->TFI3, &can->TID3, &can->TDA3, &can->TDB3, 3);
			return 0;
		}
	} while(time_current() < max_time);

	return -1;
}









