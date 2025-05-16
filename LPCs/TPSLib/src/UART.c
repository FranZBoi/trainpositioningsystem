
/*
 * UART.c
 *
 *  Created on: Feb 21, 2025
 *      Author: Tom Andrivet
 */
#ifdef __USE_CMSIS
#include "LPC17xx.h"
#endif
#include <uart.h>
#include <circular_buffer.h>
#include <callback.h>
#include <stdlib.h>

static uart_callback_t receive_callback_global[4];

void check_interrupt(LPC_UART_TypeDef *uart, uart_callback_t receive_callback, uint32_t flag) {
    /*
     * Check which interrupt(s) are pending
     * (get only status bits)
     * Table 276, Page 303
     */
	uint32_t interrupt_status = uart->IIR & 0b1111;

	// Receive Data Available (RDA) OR Character Time-out Indicator (CTI) is flagged
	if (interrupt_status == 0b100 || interrupt_status == 0b1100) {

		// Get value received and quittance the interruption (by reading the registry RBR)
		uint8_t received = uart->RBR;

		callback_trigger(UART_CALLBACK, flag, &received, 1);
	}
}

void UART0_IRQHandler(void) {
	check_interrupt((LPC_UART_TypeDef *)LPC_UART0, receive_callback_global[0], 1);
}


void UART1_IRQHandler(void) {
	check_interrupt((LPC_UART_TypeDef *)LPC_UART1, receive_callback_global[1], 2);
}


void UART2_IRQHandler(void) {
	check_interrupt(LPC_UART2, receive_callback_global[2], 3);
}


void UART3_IRQHandler(void) {
	check_interrupt(LPC_UART3, receive_callback_global[3], 4);
}

void uart_init(uart_instance_t *inst, uint32_t baudrate) {

	if ((LPC_UART0_TypeDef *)inst->port == LPC_UART0) {
		/*
		 * Enable UART0 power/clock control bit
		 * Table 46, Page 63
		 */
		LPC_SC->PCONP |= 1 << 3;

		/*
		 * Peripheral clock selection for UART0 (CCLK / 4)
		 * Table 40, Page 56
		 */
		LPC_SC->PCLKSEL0 |= 0b00 << 6;
	} else if ((LPC_UART1_TypeDef *)inst->port == LPC_UART1) {
		/*
		 * Enable UART1 power/clock control bit
		 * Table 46, Page 63
		 */
		LPC_SC->PCONP |= 1 << 4;

		/*
		 * Peripheral clock selection for UART0 (CCLK / 4)
		 * Table 40, Page 56
		 */
		LPC_SC->PCLKSEL0 |= 0b00 << 8;
	} else if ((LPC_UART_TypeDef *)inst->port == LPC_UART2) {
		/*
		 * Enable UART2 power/clock control bit
		 * Table 46, Page 63
		 */
		LPC_SC->PCONP |= 1 << 24;

		/*
		 * Peripheral clock selection for UART0 (CCLK / 4)
		 * Table 40, Page 56
		 */
		LPC_SC->PCLKSEL1 |= 0b00 << 16;
	} else if ((LPC_UART_TypeDef *)inst->port == LPC_UART3) {
		/*
		 * Enable UART3 power/clock control bit
		 * Table 46, Page 63
		 */
		LPC_SC->PCONP |= 1 << 25;

		/*
		 * Peripheral clock selection for UART0 (CCLK / 4)
		 * Table 40, Page 56
		 */
		LPC_SC->PCLKSEL1 |= 0b00 << 18;
	}

	/*
	 * Enable Tx & Rx routing from/to UART
	 * Table 79, Page 108
	 */
	LPC_PINCON->PINSEL0 |= inst->tx_rx_routing_0;
	LPC_PINCON->PINSEL1 |= inst->tx_rx_routing_1;

	/*
	 * Word Length Select | Set to 8 bits
	 * Table 279, Page 306
	 */
	inst->port->LCR = 0b11;

	/*
	 * Set DLAB = 1 (start configuration of baudrate)
	 * Table 279, Page 306
	 */
	inst->port->LCR |= 1 << 7;

	/*
	 * (CCLK / 4) for the UART speed (see PCLKSEL line)
	 */
	uint32_t baudrate_div = (SystemCoreClock / 4) / (16 * baudrate);


	/*
	 * Set Latch Divider (8 high bits)
	 * Table 274, Page 302
	 */
	inst->port->DLM = (baudrate_div >> 8) & 0xFF;

	/*
	 * Set Latch Divider (8 low bits)
	 * Table 273, Page 302
	 */
	inst->port->DLL = baudrate_div & 0xFF;

	/*
	 * Set DLAB = 0 (finished configuration of baudrate)
	 * Table 279, Page 306
	 */
	inst->port->LCR &= ~(1 << 7);

	/*
	 * Enable FIFO & Reset Tx, Rx
	 * Table 278, Page 305
	 */
	inst->port->FCR = 0b111;

	/*
	 * Enable Rx interruption
	 * Table 275, Page 302
	 */
	inst->port->IER |= 1;

	if ((LPC_UART0_TypeDef *) inst->port == LPC_UART0) NVIC_EnableIRQ(UART0_IRQn);
	else if ((LPC_UART1_TypeDef *) inst->port == LPC_UART1) NVIC_EnableIRQ(UART1_IRQn);
	else if ((LPC_UART_TypeDef *) inst->port == LPC_UART2) NVIC_EnableIRQ(UART2_IRQn);
	else if ((LPC_UART_TypeDef *) inst->port == LPC_UART3) NVIC_EnableIRQ(UART3_IRQn);
}

void uart_send(uart_instance_t *inst) {

    while (circbuf_count(inst->buf)) {
    	/*
    	 * Wait until Transmitter Holding Register Empty received (write is finished)
    	 * Table 280, Page 307
    	 */
        while ((inst->port->LSR & (1 << 5)) == 0) { ; }

        inst->port->THR = circbuf_get(inst->buf);
    }
}
