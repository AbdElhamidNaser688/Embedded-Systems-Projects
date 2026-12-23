/*
 * pir.c
 *
 *  Created on: Oct 24, 2024
 *      Author: Hamed
 */

#include "pir.h"
#include "gpio.h"



void PIR_init(void)
{
	GPIO_setupPinDirection(PIR_SENSOR_PORT_ID,PIR_SENSOR_PIN_ID,PIN_INPUT);   /*Set pin 2 in portc as input pin*/

}

uint8 PIR_getState(void)
{
	uint8 pirState = LOGIC_LOW;

	if(GPIO_readPin(PIR_SENSOR_PORT_ID,PIR_SENSOR_PIN_ID) == PIR_SENSOR_DETECT_MOTION)
	{
		pirState = LOGIC_HIGH;


	}
	else
	{
		pirState = LOGIC_LOW;
	}

	return pirState;
}
