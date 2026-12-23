/*
 * icu.c
 *
 *  Created on: Oct 11, 2024
 *      Author: Hamed
 *
 */


#include "icu.h"
#include <avr/io.h>
#include <avr/interrupt.h>
#include "common_macros.h"

static volatile void (*g_callBackPtr)(void) = NULL_PTR;

ISR(TIMER1_CAPT_vect)
{
	if(g_callBackPtr != NULL_PTR)
	{
		(*g_callBackPtr)();
	}
}



void ICU_init(const ICU_ConfigType * Config_Ptr)
{
	DDRD  &= ~(1 << PD6);
	TCNT1  = 0;
	ICR1   = 0;
	TCCR1A = (1 << FOC1A) | (1 << FOC1B);
	TCCR1B = (TCCR1B & 0xf8) | (Config_Ptr ->clock);
	TCCR1B = (TCCR1B & 0xBF) | ((Config_Ptr ->edge) << 6);
	TIMSK |= (1 << TICIE1);
}

void ICU_setCallBack(void(*a_ptr)(void))
{
	g_callBackPtr = a_ptr;
}

void ICU_setEdgeDetectionType(const ICU_EdgeType edgeType)
{
	TCCR1B = (TCCR1B & 0xBF) | ((edgeType) << 6);
}

uint16 ICU_getInputCaptureValue(void)
{
	return ICR1 ;
}

void ICU_clearTimerValue(void)
{
	TCNT1  = 0;
}

void ICU_deInit(void)
{
	TCNT1 = 0;
	TCCR1A = 0;
	TCCR1B = 0;
	ICR1 = 0;
	TIMSK &= ~(1 << TICIE1);
	g_callBackPtr = NULL_PTR;
}



