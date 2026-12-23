/*
 * pwm.c
 *
 *  Created on: Oct 7, 2024
 *      Author: Hamed
 */

#include "pwm.h"
#include "avr/io.h"
#include "gpio.h"

void PWM_init_Oco_pin(void)
{
	GPIO_setupPinDirection(PORTB_ID,PIN3_ID,PIN_OUTPUT);

}

void PWM_Timer0_Start(uint16 duty_cycle)
{




	TCNT0 = 0;


	TCCR0 = (1 << WGM00) | (1 << WGM01) | (1 << COM01) | (1 << CS00)  | (1 << CS02);


	OCR0 = duty_cycle;
}



