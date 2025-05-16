/*
 * can.c
 *
 *  Created on: Mar 28, 2025
 *      Author: Aymeric Gros
 */
#ifdef __USE_CMSIS
#include "LPC17xx.h"
#endif
#include <can.h>
#include <callback.h>
#include <stdio.h>

void can_config(unsigned int bitrate) {
	LPC_SC->PCONP |= (1 << 13); // PCCAN1
	LPC_SC->PCLKSEL0 |= (PCLK_CAN1 | PCLK_CAN2 | PCLK_ACF);
	LPC_PINCON->PINSEL1 |= (RD1 | TD1);
    LPC_CANAF->AFMR = FULLCAN;
    LPC_CAN1->MOD = 0b1;
    uint32_t cycles_per_bit = SystemCoreClock / bitrate;
    uint32_t brp = (cycles_per_bit / 20);
    // uint32_t baud_rate_prescaler = (SystemCoreClock / (bitrate * (TESG1 + TESG2 + SJW))) - 1;
	LPC_CAN1->BTR = (BTR_CONFIG_CAN1 | (brp-1));
	LPC_CAN1->IER = 1; // Receiver Interrupt Enable
	NVIC_EnableIRQ(CAN_IRQn);
	LPC_CAN1->MOD = 0b0;
}

void CAN_IRQHandler(void) {
	uint8_t receive_interrupt = (LPC_CAN1->ICR & 1);
	if (receive_interrupt) {

		can_msg_t can_received_msg;

        uint32_t data = LPC_CAN1->RFS;

        can_received_msg.dlc = EXTRACT_DLC(data);
        can_received_msg.type = EXTRACT_TYPE(data);
        can_received_msg.rtr = EXTRACT_RTR(data);
        if ((data & (1 << 31))) // Type
        	can_received_msg.id = EXTRACT_ID_29B(LPC_CAN1->RID);
        else
        	can_received_msg.id = EXTRACT_ID_11B(LPC_CAN1->RID);

        uint32_t data_A = LPC_CAN1->RDA;
        uint32_t data_B = LPC_CAN1->RDB;

        for (uint8_t i = 0; i < 4; i++) {
        	can_received_msg.data[i] = ((data_A >> (i*8)) & 0xFF);
        	can_received_msg.data[i + 4] = ((data_B >> (i*8)) & 0xFF);
        }
		LPC_CAN1->CMR = RRB;
		callback_trigger(CAN_CALLBACK, 1, &can_received_msg, sizeof(can_msg_t));
	}
}

void can_send(can_msg_t *msg) {
	uint32_t msg_info = (((msg->dlc & DLC_MASK) << 16) |
			((msg->rtr & 0b1) << 30) |
			((msg->type & 0b1) << 31));

	uint32_t id = (msg->id & CAN_ID_L29_MASK);

	if (msg->type == TYPE_NOR) // if true id is represented with 11 bits
		id = (msg->id & CAN_ID_L11_MASK);

	uint32_t dataA =  ((msg->data[0]) |  // LSB
            (msg->data[1] << 8)  |
            (msg->data[2] << 16) |
            (msg->data[3] << 24));

	uint32_t dataB = ((msg->data[4]) | // MSB
            (msg->data[5] << 8)  |
            (msg->data[6] << 16) |
            (msg->data[7] << 24));

    if (TBS1_IS_RELEASED(LPC_CAN1->SR)) {
    	LPC_CAN1->TFI1 = msg_info;
    	LPC_CAN1->TID1 = id;
        LPC_CAN1->TDA1 = dataA;
        LPC_CAN1->TDB1 = dataB;
        LPC_CAN1->CMR = ((TR | STB1) & CMR_MASK);
    }
    else if (TBS2_IS_RELEASED(LPC_CAN1->SR)) {
    	LPC_CAN1->TFI2 = msg_info;
    	LPC_CAN1->TID2 = id;
        LPC_CAN1->TDA2 = dataA;
        LPC_CAN1->TDB2 = dataB;
        LPC_CAN1->CMR = ((TR | STB2) & CMR_MASK);
    } else {
    	while (TBS3_IS_RELEASED(LPC_CAN1->SR)) {
        	LPC_CAN1->TFI3 = msg_info;
        	LPC_CAN1->TID3 = id;
            LPC_CAN1->TDA3 = dataA;
            LPC_CAN1->TDB3 = dataB;
            LPC_CAN1->CMR = ((TR | STB3) & CMR_MASK);
    	}
    }
}
