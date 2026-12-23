/*
 * led.c
 *
 *  Created on: Oct 6, 2024
 *      Author: Hamed
 */


#include "led.h"
#include "gpio.h"

void LEDS_init(void)
{
	GPIO_setupPinDirection(LEDS_PORT_ID,RED_LED,PIN_OUTPUT);
	GPIO_setupPinDirection(LEDS_PORT_ID,GREEN_LED,PIN_OUTPUT);
	GPIO_setupPinDirection(LEDS_PORT_ID,BLUE_LED,PIN_OUTPUT);


}

void LED_on(LED_ID id)
{

	GPIO_writePin(LEDS_PORT_ID,id,LOGIC_HIGH);

}

void LED_off(LED_ID id)
{

	GPIO_writePin(LEDS_PORT_ID,id,LOGIC_LOW);

}
