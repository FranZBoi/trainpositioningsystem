/*
 * SSP.c
 *
 *  Created on: 2025/02/21
 *      Author: Tom Andrivet
 */
#include <stdbool.h>
#include "LPC17xx.h"

void ssp0_init(uint8_t data_size_select, uint8_t scr) {
	/*
	 * Enable the SSP0 interface power/clock
	 * Table 46, Page 63
	 */
	LPC_SC->PCONP |= 1 << 21;

	/*
	 * Peripheral clock selection for SSP0
	 *
	 * 00 PCLK_peripheral = CCLK/4
	 * 01 PCLK_peripheral = CCLK
	 * 10 PCLK_peripheral = CCLK/2
	 * 11 PCLK_peripheral = CCLK/8, except for CAN1, CAN2, and CAN filtering when “11” selects = CCLK/6.
	 * Table 41, Page 57
	 */
	LPC_SC->PCLKSEL1 |= 0b01 << 10;

	/*
	 * Enable SCK0
	 * Table 79, Page 108
	 */
	LPC_PINCON->PINSEL0 |= 0b10 << 30;

	/*
	 * Enable MISO0, MOSI0
	 * (Not the SSEL0 because we want to control Chip Select manually)
	 * Table 80, Page 108
	 */
	LPC_PINCON->PINSEL1 |= 0b1010 << 2;

	/*
	 * Divide clock of SSP0
	 * Table 374, Page 424
	 */
	LPC_SSP0->CPSR = 2;

	/*
	 * Enable IRQ for SSP0
	 */
	//NVIC_EnableIRQ(SSP0_IRQn);

	/*
	 * Set data size & Set SCR
	 * Table 370, Page 422
	 */
	LPC_SSP0->CR0 = (data_size_select - 1) + (scr * 0x100);

	/*
	 * Set CPOL
	 * Table 370, Page 422
	 */
	//LPC_SSP0->CR0 |= 0 << 6;

	/*
	 * Set CPHA
	 * Table 370, Page 422
	 */
	//LPC_SSP0->CR0 |= 0 << 7;

	/*
	 * Master Mode
	 * Table 371, Page 423
	 */
	//LPC_SSP0->CR1 = 0 << 2;

	/*
	 * Enable SSP
	 * Table 371, Page 423
	 */
	LPC_SSP0->CR1 = 1 << 1;
}

bool ssp0_status_tnf(void) {
	/*
	 * Get Transmit FIFO Not Full bit
	 * Table 373, Page 424
	 */
	return LPC_SSP0->SR >> 1 & 1;
}


bool ssp0_status_bsy(void) {
	/*
	 * Busy. This bit is 0 if the SSPn controller is idle, or 1 if it is currently sending/receiving a frame and/or the Tx FIFO is not empty.
	 * Table 373, Page 424
	 */
	return LPC_SSP0->SR >> 4 & 1;
}

void ssp0_send_buf(uint8_t *buf, uint32_t length) {

	for (uint32_t i = 0; i < length; i++) {

		while (!ssp0_status_tnf()) { ; }

		LPC_SSP0->DR = 0xff & buf[i];
	}
}

void ssp_receive_buf(uint8_t *buf, uint32_t length) {
    while ((LPC_SSP0->SR >> 2) & 1) { ; }
    while ((LPC_SSP0->SR >> 4) & 1) { ; }

    for (uint32_t i = 0; i < length; i++) {
        LPC_SSP0->DR = 0x3E;

		while (!ssp0_status_tnf()) { ; }

        buf[i] = LPC_SSP0->DR;
    }
}
