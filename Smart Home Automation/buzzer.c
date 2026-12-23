/*
 * buzzer.c
 *
 *  Created on: Oct 7, 2024
 *      Author: Hamed
 */


#include "buzzer.h"
#include "gpio.h"


void BUZZER_init(void)
{
	GPIO_setupPinDirection(BUZZER_PORT_ID,BUZZER_PIN_ID,PIN_OUTPUT);
	GPIO_writePin(BUZZER_PORT_ID,BUZZER_PIN_ID,BUZZER_OFF);

}

void BUZZER_on(void)
{
	GPIO_writePin(BUZZER_PORT_ID,BUZZER_PIN_ID,BUZZER_ON);


}
void BUZZER_off(void)
{
	GPIO_writePin(BUZZER_PORT_ID,BUZZER_PIN_ID,BUZZER_OFF);


}
