/*
 * fan.c
 *
 *  Created on: Oct 6, 2024
 *      Author: Hamed
 */
#include "fan.h"
#include "gpio.h"
#include "pwm.h"

void DcMotor_Init(void)
{
	GPIO_setupPinDirection(IN1_PORT_ID,IN1_PIN_ID,PIN_OUTPUT);
	GPIO_setupPinDirection(IN2_PORT_ID,IN2_PIN_ID,PIN_OUTPUT);
	GPIO_setupPinDirection(ENABLE_PORT_ID,ENABLE_PIN_ID,PIN_OUTPUT);

	GPIO_writePin(IN1_PORT_ID,IN1_PIN_ID,LOGIC_LOW);
	GPIO_writePin(IN2_PORT_ID,IN2_PIN_ID,LOGIC_LOW);
	GPIO_writePin(ENABLE_PORT_ID,ENABLE_PIN_ID,LOGIC_LOW);


}



void DcMotor_Rotate(DcMotor_State state, uint8 speed)
{
	switch(state)
	{
	case CW:
		GPIO_writePin(IN1_PORT_ID,IN1_PIN_ID,LOGIC_HIGH);
		GPIO_writePin(IN2_PORT_ID,IN2_PIN_ID,LOGIC_LOW);
		break;
	case ACW:
		GPIO_writePin(IN1_PORT_ID,IN1_PIN_ID,LOGIC_LOW);
		GPIO_writePin(IN2_PORT_ID,IN2_PIN_ID,LOGIC_HIGH);
		break;
	case STOP:
		GPIO_writePin(IN1_PORT_ID,IN1_PIN_ID,LOGIC_LOW);
		GPIO_writePin(IN2_PORT_ID,IN2_PIN_ID,LOGIC_LOW);
		break;
	}
	PWM_Timer0_Start(speed);
}








