/*
 * can.h
 *
 *  Created on: Mar 28, 2025
 *      Author: rofyrs
 */

#ifndef CAN_H_
#define CAN_H_

#include "LPC17xx.h"

#include <stdint.h>
#include <stdbool.h>

#define PCLK_CAN1 (0b01 << 26)
#define PCLK_CAN2 (0b00 << 28)
#define PCLK_ACF (0b01 << 30)
#define RD1 (0b11 << 10)
#define TD1 (0b11 << 12)
#define FULLCAN 0x2
#define CAN_ID_L11_MASK 0x7FF
#define CAN_ID_L29_MASK 0x1fffffff
#define DLC_MASK 0xF

#define SJW (0b1 << 15)
#define TESG1 (0xD << 16)
#define TESG2 (0x4 << 20)
#define SAM (0b0 << 23)
#define BTR_CONFIG_CAN1 (SAM | SJW | TESG1 | TESG2)

#define RRB 0b100

#define EXTRACT_DLC(data) ((data >> 16) & 0x0F)
#define EXTRACT_RTR(data) ((data >> 30) & 1)
#define EXTRACT_TYPE(data) ((data >> 31) & 1)
#define EXTRACT_ID_11B(data) (data & 0x7FF)
#define EXTRACT_ID_29B(data) (data & 0x1fffffff)

#define TR 0b1

// Select Tx Buffer
#define STB1 (0b1 << 5)
#define STB2 (0b1 << 6)
#define STB3 (0b1 << 7)

// Transmit Buffer Status
#define TBS1 (0b1 << 2)
#define TBS2 (0b1 << 10)
#define TBS3 (0b1 << 18)
#define TBS1_IS_RELEASED(data) (data & TBS1)
#define TBS2_IS_RELEASED(data) (data & TBS2)
#define TBS3_IS_RELEASED(data) (data & TBS3)

#define CMR_MASK 0xFF
#define TYPE_NOR 0
#define TYPE_EXT 1

typedef struct can_msg {
	uint8_t dlc;
	uint8_t type;
	uint8_t data[8];
	uint32_t id;
	uint8_t rtr;
} can_msg_t;

void can_config(unsigned int bitrate);
void can_send(can_msg_t *msg);

#endif /* CAN_H_ */
