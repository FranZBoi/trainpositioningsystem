/*
 * UART.h
 *
 *  Created on: Feb 21, 2025
 *      Author: Tom Andrivet
 */

#ifndef UART_H_
#define UART_H_

#include "LPC17xx.h"

#include "circular_buffer.h"

#define CALLBACK_UART0 1
#define CALLBACK_UART1 2
#define CALLBACK_UART2 3
#define CALLBACK_UART3 4

// UART instance structure containing UART configuration and buffer context
typedef struct {
	LPC_UART_TypeDef *port;

	// Routing configuration for TX/RX pins (PINSEL0)
	uint32_t tx_rx_routing_0;

	// Routing configuration for TX/RX pins (PINSEL1)
	uint32_t tx_rx_routing_1;
	volatile struct circbuf *buf;
} uart_instance_t;

// Type definition for UART receive callback function
typedef void (*uart_callback_t)(uint8_t received);

/**
 * Initialize the UART peripheral with specified baud rate and callback
 * @param inst				UART instance configuration
 * @param baudrate			Communication baud rate
 */
void uart_init(uart_instance_t *inst, uint32_t baudrate);

/**
 * Trigger sending data from UART buffer (non-blocking)
 * @param inst	UART instance configuration
 */
void uart_send(uart_instance_t *inst);

#endif /* UART_H_ */
