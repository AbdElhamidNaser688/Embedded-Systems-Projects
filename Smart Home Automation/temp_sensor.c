/*
 * temp_sensor.c
 *
 *  Created on: Oct 6, 2024
 *      Author: Hamed
 */

#include "temp_sensor.h"
#include "adc.h"
#include "gpio.h"

void LM35_Sensor_init(void)
{
	GPIO_setupPinDirection(LM35_SENSOR_PORT_ID,LM35_SENSOR_PIN_ID,PIN_INPUT);


}

uint8 LM35_getTemperature(void)
{
	uint8 temp_value = 0;

	uint16 adc_value = 0;

	adc_value = ADC_readChannel(SENSOR_CHANNEL_ID);

	temp_value = (uint8)(((uint32)adc_value*SENSOR_MAX_TEMPERATURE*ADC_REF_VOLT_VALUE)/(ADC_MAXIMUM_VALUE*SENSOR_MAX_VOLT_VALUE));

	return temp_value;

}

