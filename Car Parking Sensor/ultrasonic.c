/*
 * ultrasonic.c
 *
 *  Created on: Oct 14, 2024
 *      Author: Hamed
 */
#include "icu.h"
#include "ultrasonic.h"
#include "gpio.h"
#include <util/delay.h>

uint8 g_edgeCount = 0;
uint16 g_timeRisingEdgeEchoPin = 0;
ICU_ConfigType ICU_configurations = {F_CPU_8,RISING};



void Ultrasonic_init(void)
{
	ICU_setCallBack(Ultrasonic_edgeProcessing);
	GPIO_setupPinDirection(ULTRASONIC_TRIGGER_PORT_ID,ULTRASONIC_TRIGGER_PIN_ID,PIN_OUTPUT);
	ICU_init(&ICU_configurations);
}

void Ultrasonic_Trigger(void)
{
	GPIO_writePin(ULTRASONIC_TRIGGER_PORT_ID,ULTRASONIC_TRIGGER_PIN_ID,LOGIC_HIGH);
	_delay_us(10);
	GPIO_writePin(ULTRASONIC_TRIGGER_PORT_ID,ULTRASONIC_TRIGGER_PIN_ID,LOGIC_LOW);
}

uint16 Ultrasonic_readDistance(void)
{
	uint16 distance = 0;
	Ultrasonic_Trigger();
	_delay_ms(100);
	distance = (float)(( g_timeRisingEdgeEchoPin / SPEED_SOUND_INSTRUCTION_TIME)+1);
	return distance;
}



void Ultrasonic_edgeProcessing(void)
{
	g_edgeCount++;
	if(g_edgeCount == 1)
	{
		ICU_clearTimerValue();
		ICU_setEdgeDetectionType(FALLING);
	}
	else if(g_edgeCount == 2)
	{
		g_timeRisingEdgeEchoPin = ICU_getInputCaptureValue();
		ICU_setEdgeDetectionType(RISING);
		g_edgeCount = 0;
		ICU_clearTimerValue();
	}
}







