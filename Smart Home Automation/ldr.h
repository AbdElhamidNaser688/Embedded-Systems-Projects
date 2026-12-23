/*
 * ldr.h
 *
 *  Created on: Oct 7, 2024
 *      Author: Hamed
 */

#ifndef LDR_H_
#define LDR_H_

#include "std_types.h"

#define LDR_SENSOR_PORT_ID                PORTA_ID
#define LDR_SENSOR_PIN_ID                 PIN1_ID

#define LDR_SENSOR_CHANNEL_ID             0
#define LDR_SENSOR_MAX_VOLT_VALUE         2
#define LDR_SENSOR_MAX_LIGHT_INTENSITY    100


void LDR_init(void);
uint16 LDR_getLightIntensity(void);

#endif /* LDR_H_ */
