#ifdef __USE_CMSIS
#include "LPC17xx.h"
#endif
#include <stdio.h>
#include <string.h>
#include "UART.h"

#define MODE 2

void receive_hello_callback(uint8_t received) {
	printf("Received: %c\n", received);
}

void receive_RCWL_callback(uint8_t received) {
	printf("Received: %d\n", received);
}

int main(void) {

	switch (MODE) {
	case 1: // Mode for testing UART with MyLab2

		uart0_init(115200, &receive_hello_callback);

		char *str = "Hello World!";

		uart0_send((uint8_t *)str, strlen(str));
		break;

	case 2: // Mode for testing UART with Hypersonic captor only

		uart0_init(9600, &receive_RCWL_callback);

		uint8_t buf[1];

		buf[0] = 0xC1;

		uart0_send(buf, 1);

		printf("Send command %d\n", buf[0]);
	}

    return 0;
}
