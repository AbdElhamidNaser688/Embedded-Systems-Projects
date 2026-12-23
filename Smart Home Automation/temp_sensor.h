/*
 * temp_sensor.h
 *
 *  Created on: Oct 6, 2024
 *      Author: Hamed
 */

#ifndef TEMP_SENSOR_H_
#define TEMP_SENSOR_H_

#include "std_types.h"




#define LM35_SENSOR_PORT_ID   PORTA_ID
#define LM35_SENSOR_PIN_ID    PIN1_ID

#define SENSOR_CHANNEL_ID         1
#define SENSOR_MAX_VOLT_VALUE     1.5
#define SENSOR_MAX_TEMPERATURE    150


void LM35_Sensor_init(void);
uint8 LM35_getTemperature(void);





#endif /* TEMP_SENSOR_H_ */
