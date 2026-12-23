/*
 * pwm.c
 *
 *  Created on: Oct 7, 2024
 *      Author: Hamed
 */

#include "pwm.h"
#include "avr/io.h"
#include "gpio.h"



void PWM_Timer0_Start(uint16 duty_cycle)
{
	GPIO_setupPinDirection(PORTB_ID,PIN3_ID,PIN_OUTPUT); // OC0 As Output Pin




	TCNT0 = 0;

    /*Prescaler FCPU/64
     * Non Inverting Mode
     * Fast PWM Mode */
	TCCR0 = (1 << WGM00) | (1 << WGM01) | (1 << COM01) | (1 << CS00)  | (1 << CS01);


	OCR0 = (uint16)((duty_cycle * 255)/100) ;
}



