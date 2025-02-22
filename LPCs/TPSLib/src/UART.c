/*
 * UART.c
 *
 *  Created on: Feb 21, 2025
 *      Author: Tom Andrivet
 */
#ifdef __USE_CMSIS
#include "LPC17xx.h"
#endif
#include "UART.h"
#include <stdlib.h>

static uart_callback_t receive_callback_global = NULL;

void UART0_IRQHandler(void) {
    /*
     * Check which interrupt(s) are pending
     * (get only status bits)
     * Table 276, Page 303
     */
	uint32_t interrupt_status = LPC_UART0->IIR & 0b1111;

	// Receive Data Available (RDA) OR Character Time-out Indicator (CTI) is flagged
	if (interrupt_status == 0b100 || interrupt_status == 0b1100) {

		// Get value received and quittance the interruption (by reading the registry RBR)
		uint8_t received = LPC_UART0->RBR;

		if (receive_callback_global != NULL) {
			receive_callback_global(received);
		}
	}
}

void uart0_init(uint32_t baudrate, uart_callback_t receive_callback) {

	/*
	 * Enable UART0 power/clock control bit
	 * Table 46, Page 63
	 */
	LPC_SC->PCONP = 1 << 3; // 4 uart1, 24 uart2, 25 uart3

	/*
	 * Enable Tx & Rx routing from/to UART0
	 * Table 79, Page 108
	 */
	LPC_PINCON->PINSEL0 |= 0b0101 << 4;

	/*
	 * Peripheral clock selection for UART0 (CCLK / 4)
	 * Table 40, Page 56
	 */
	LPC_SC->PCLKSEL0 |= 0b00 << 6; // 8 uart1, (sel1)16 uart2, (sel1)18 uart3

	/*
	 * Word Length Select | Set to 8 bits
	 * Table 279, Page 306
	 */
	LPC_UART0->LCR = 0b11;

	/*
	 * Set DLAB = 1 (start configuration of baudrate)
	 * Table 279, Page 306
	 */
	LPC_UART0->LCR |= 1 << 7;

	/*
	 * (CCLK / 4) for the UART0 speed (see PCLKSEL0 line)
	 */
	uint32_t baudrate_div = (SystemCoreClock / 4) / (16 * baudrate);


	/*
	 * Set Latch Divider (8 high bits)
	 * Table 274, Page 302
	 */
	LPC_UART0->DLM = (baudrate_div >> 8) & 0xFF;

	/*
	 * Set Latch Divider (8 low bits)
	 * Table 273, Page 302
	 */
	LPC_UART0->DLL = baudrate_div & 0xFF;

	/*
	 * Set DLAB = 0 (finished configuration of baudrate)
	 * Table 279, Page 306
	 */
	LPC_UART0->LCR &= ~(1 << 7);

	/*
	 * Enable FIFO & Reset Tx, Rx
	 * Table 278, Page 305
	 */
	LPC_UART0->FCR = 0b111;

	// Interruption only if receive is necessary
	if (receive_callback != NULL) {
		receive_callback_global = receive_callback;
		/*
		 * Enable Rx interruption
		 * Table 275, Page 302
		 */
		LPC_UART0->IER |= 1;

		NVIC_EnableIRQ(UART0_IRQn);
	}
}

void uart0_send(uint8_t *buf, uint32_t length) {
    if (buf == NULL || length == 0) {
        return;
    }

    while (length > 0) {
    	/*
    	 * Wait until Transmitter Holding Register Empty received (write is finished)
    	 * Table 280, Page 307
    	 */
        while ((LPC_UART0->LSR & (1 << 5)) == 0) { ; }

        // Write current buffer data
        LPC_UART0->THR = *buf;

        // Increment buffer to the next
        buf++;
        length--;
    }
}
