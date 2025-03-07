/*
 * Example_UART.c
 *
 *  Created on: Feb 22, 2025
 *      Author: Tom Andrivet
 */
#ifdef __USE_CMSIS
#include "LPC17xx.h"
#endif
#include "UART.h"
#include <stdio.h>
#include <string.h>

void receive_hello_callback(uint8_t received) {
	printf("Received: %c\n", received);
}

int main_uart(void) {

	uart0_init(115200, &receive_hello_callback);

	char *str = "Hello World!";

	uart0_send((uint8_t *)str, strlen(str));


	while (1) { ; }

    return 0;
}
