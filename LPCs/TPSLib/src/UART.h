/*
 * UART.h
 *
 *  Created on: Feb 21, 2025
 *      Author: Tom Andrivet
 */

#ifndef UART_H_
#define UART_H_

typedef void (*uart_callback_t)(uint8_t received);

void uart0_init(uint32_t baudrate, uart_callback_t receive_callback);
void uart0_send(uint8_t *buf, uint32_t length);

#endif /* UART_H_ */
