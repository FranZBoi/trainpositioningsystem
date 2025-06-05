/*
 * SSP.h
 *
 *  Created on: 2025/02/21
 *      Author: Tom Andrivet
 */
#ifndef SSP_H_
#define SSP_H_

#include <stdbool.h>

// Initialize SSP0
// data_size_select: data frame size
// scr: Serial Clock Rate divider
void ssp0_init(uint8_t data_size_select, uint8_t scr);

/**
 * Send buffer data over SSP0 interface
 * @param buf		pointer to data buffer
 * @param length	number of bytes to send
 */
void ssp0_send_buf(uint8_t *buf, uint32_t length);

/**
 * Receive buffer data from SSP0 interface
 * @param buf	 	pointer to buffer where received data will be stored
 * @param length	 number of bytes to receive
 */
void ssp0_receive_buf(uint8_t *buf, uint32_t length);

/**
 * Check if SSP0 transmit FIFO is not full
 * Returns true if transmit FIFO can accept new data
 */
bool ssp0_status_tnf(void);

/**
 * Check if SSP0 is busy
 * Returns true if SSP0 is currently transmitting or receiving
 */
bool ssp0_status_bsy(void);

#endif /* SSP_H */
