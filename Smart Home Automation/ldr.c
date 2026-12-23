/*
 * ldr.c
 *
 *  Created on: Oct 7, 2024
 *      Author: Hamed
 */

#include "ldr.h"
#include "adc.h"
#include "gpio.h"


void LDR_init(void)
{
	GPIO_setupPinDirection(LDR_SENSOR_PORT_ID,LDR_SENSOR_PIN_ID,PIN_INPUT);


}


uint16 LDR_getLightIntensity(void)
{
	uint16 intensity_value = 0;
	uint16 adc_value = 0;

	adc_value = ADC_readChannel(LDR_SENSOR_CHANNEL_ID);
	intensity_value = (uint16)(((uint32)adc_value*LDR_SENSOR_MAX_LIGHT_INTENSITY*ADC_REF_VOLT_VALUE)/(ADC_MAXIMUM_VALUE*LDR_SENSOR_MAX_VOLT_VALUE));

	return intensity_value;


}
