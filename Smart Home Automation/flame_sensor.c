/*
 * flame_sensor.c
 *
 *  Created on: Oct 6, 2024
 *      Author: Hamed
 */
#include "flme_sensor.h"
#include "gpio.h"



void FlameSensor_init(void)
{
	GPIO_setupPinDirection(FLAME_SENSOR_OUTPUT_PORT_ID,FLAME_SENSOR_OUTPUT_PIN_ID,PIN_INPUT);

}



uint8 FlameSensor_getValue(void)
{

	uint8 value = LOGIC_LOW;





	value = GPIO_readPin(FLAME_SENSOR_OUTPUT_PORT_ID,FLAME_SENSOR_OUTPUT_PIN_ID);


	return value;

}


