/*
 * master_utils.h
 *
 *  Created on: Jun 12, 2025
 *      Author: tomandrivet
 */

#ifndef MASTER_UTILS_H_
#define MASTER_UTILS_H_

#include "obj_dict.h"
#include <stdint.h>

// Configuration des satellites à envoyer au receiver
typedef struct {
    double x, y;
    uint32_t trigger, echo;
} satellite_config_t;

typedef struct {
    uint16_t freq;
    satellite_config_t satellites[6];
} master_config_t;

// État de la configuration SDO
typedef enum {
    CONFIG_IDLE,
    CONFIG_FREQ,
    CONFIG_SAT0_X, CONFIG_SAT0_Y,
    CONFIG_SAT1_X, CONFIG_SAT1_Y,
    CONFIG_SAT2_X, CONFIG_SAT2_Y,
    CONFIG_SAT3_X, CONFIG_SAT3_Y,
    CONFIG_SAT4_X, CONFIG_SAT4_Y,
    CONFIG_SAT5_X, CONFIG_SAT5_Y,
	CONFIG_SAT0_TRIG, CONFIG_SAT0_ECHO,
	CONFIG_SAT1_TRIG, CONFIG_SAT1_ECHO,
	CONFIG_SAT2_TRIG, CONFIG_SAT2_ECHO,
	CONFIG_SAT3_TRIG, CONFIG_SAT3_ECHO,
	CONFIG_SAT4_TRIG, CONFIG_SAT4_ECHO,
	CONFIG_SAT5_TRIG, CONFIG_SAT5_ECHO,
    CONFIG_COMPLETE
} config_state_t;


#define TO_Q14_1(x) ((int16_t)((x) * 100.0))

void send_next_sdo_config(master_config_t config, config_state_t state);

#endif /* MASTER_UTILS_H_ */
