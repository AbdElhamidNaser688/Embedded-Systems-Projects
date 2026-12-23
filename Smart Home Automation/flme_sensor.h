/*
 * flme_sensor.h
 *
 *  Created on: Oct 6, 2024
 *      Author: Hamed
 */

#ifndef FLME_SENSOR_H_
#define FLME_SENSOR_H_

#include "std_types.h"
#include "common_macros.h"

#define FLAME_SENSOR_OUTPUT_PORT_ID  PORTD_ID
#define FLAME_SENSOR_OUTPUT_PIN_ID   PIN2_ID

#define FLAME_SENSOR_DETECT_FIRE     LOGIC_HIGH
#define FLAME_SENSOR_DETECT_NO_FIRE  LOGIC_LOW

void FlameSensor_init(void);
uint8 FlameSensor_getValue(void);




#endif /* FLME_SENSOR_H_ */
