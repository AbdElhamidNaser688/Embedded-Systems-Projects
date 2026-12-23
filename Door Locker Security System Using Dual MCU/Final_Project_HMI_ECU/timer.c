/*
 * timer.c
 *
 *  Created on: Oct 22, 2024
 *      Author: Hamed
 */

#include "timer.h"
#include <avr/io.h>
#include <avr/interrupt.h>



uint8 g_tick2 = 0;

static volatile void (*g_callBackPtr)(void) = NULL_PTR;

ISR(TIMER0_OVF_vect)
{


	if(g_callBackPtr != NULL_PTR)
	{
		/* Call the Call Back function in the application after the edge is detected */
		(*g_callBackPtr)(); /* another method to call the function using pointer to function g_callBackPtr(); */
	}


}

ISR(TIMER0_COMP_vect)
{
	if(g_callBackPtr != NULL_PTR)
	{
		/* Call the Call Back function in the application after the edge is detected */
		(*g_callBackPtr)(); /* another method to call the function using pointer to function g_callBackPtr(); */
	}

}


ISR(TIMER1_OVF_vect)
{
	if(g_callBackPtr != NULL_PTR)
	{
		/* Call the Call Back function in the application after the edge is detected */
		(*g_callBackPtr)(); /* another method to call the function using pointer to function g_callBackPtr(); */
	}

}

ISR(TIMER1_COMPA_vect)
{
	if(g_callBackPtr != NULL_PTR)
	{
		/* Call the Call Back function in the application after the edge is detected */
		(*g_callBackPtr)(); /* another method to call the function using pointer to function g_callBackPtr(); */
	}

}

ISR(TIMER2_OVF_vect)
{
	if(g_callBackPtr != NULL_PTR)
	{
		/* Call the Call Back function in the application after the edge is detected */
		(*g_callBackPtr)(); /* another method to call the function using pointer to function g_callBackPtr(); */
	}

}

ISR(TIMER2_COMP_vect)
{
	if(g_callBackPtr != NULL_PTR)
	{
		/* Call the Call Back function in the application after the edge is detected */
		(*g_callBackPtr)(); /* another method to call the function using pointer to function g_callBackPtr(); */
	}

}





void Timer_init(const Timer_ConfigType * Config_Ptr)
{

	if(Config_Ptr->timer_ID == TIMER0_ID)
	{


		TCNT0 = Config_Ptr->timer_InitialValue;
		TCCR0 |=(1 << FOC0);
		TCCR0 = (TCCR0 & 0xF8) | (Config_Ptr->timer_clock);



		if (Config_Ptr->timer_mode == CTC_MODE)
		{
			OCR0 = Config_Ptr->timer_compare_MatchValue;
			TCCR0 |= (1 << WGM01);
			TIMSK |=(1 << OCIE0);
		}
		else if( Config_Ptr->timer_mode == NORMAL_MODE)
		{
			TCCR0 &=(~(1 << WGM01)) &(~(1 << WGM00));
			TIMSK |=(1 << TOIE0);
		}




	}
	else if (Config_Ptr->timer_ID == TIMER1_ID)
	{


		TCNT1 = Config_Ptr->timer_InitialValue;
		TCCR1A |= (1 << FOC1A) ;
		TCCR1B = (TCCR1B & 0xF8) | (Config_Ptr->timer_clock);


		if (Config_Ptr->timer_mode == CTC_MODE)
		{

			OCR1A = Config_Ptr->timer_compare_MatchValue;
			TCCR1B |= (1 << WGM12);
			TIMSK |= (1 << OCIE1A);
		}
		else if(Config_Ptr->timer_mode == NORMAL_MODE)
		{

			TIMSK |= (1 << TOIE1);
		}




	}
	else if(Config_Ptr->timer_ID == TIMER2_ID)
	{


		TCNT2 = Config_Ptr->timer_InitialValue;
		TCCR2 = (TCCR2 & 0xF8) | (Config_Ptr->timer_clock);
		TCCR2 |=(1 << FOC2);


		if(Config_Ptr->timer_mode == CTC_MODE)
		{

			OCR2 = Config_Ptr->timer_compare_MatchValue;
			TCCR2 |= (1 << WGM21);
			TIMSK |=(1 << OCIE2);
		}
		else if(Config_Ptr->timer_mode == NORMAL_MODE)
		{
			TCCR2 &=(~(1 << WGM21)) &(~(1 << WGM20));
			TIMSK |=(1 << TOIE2);
		}

	}




}

void Timer_deInit(Timer_ID_Type timer_type)
{
	if (timer_type == TIMER0_ID)
	{
		TCNT0 = 0;
		OCR0 = 0;
		TCCR0 = (TCCR0 & 0xF8);
		TIMSK &= ~(1 << TOIE0) & ~(1 << OCIE0);


	}
	else if(timer_type == TIMER1_ID)
	{
		TCNT1 = 0;
		OCR1A = 0;
		TCCR1B = (TCCR1B & 0xF8);
		TIMSK &= ~(1 << TOIE1) & ~(1 << OCIE1A);

	}
	else if(timer_type == TIMER2_ID)
	{
		TCNT2 = 0;
		OCR2 = 0;
		TCCR2 = (TCCR2 & 0xF8);
		TIMSK &= ~(1 << TOIE2) & ~(1 << OCIE2);
	}


}



void Timer_setCallBack(void(*a_ptr)(void), Timer_ID_Type a_timer_ID )
{

	g_callBackPtr = a_ptr;



}
