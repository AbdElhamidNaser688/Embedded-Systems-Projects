/*
 * Mini_Progect_2.c
 *
 *  Created on: Sep 11, 2024
 *      Author: Hamed
 */

/* This Application Is A Stop Watch Can Count Up And Down With Using A Push Button Connected in PB7 And YOu Can Pause
 * Counting Using A Push Button Connected In PD3 And You Can Resume Counting Using A Push Button Connected In PB2
 * And You Can Reset The Stop Watch Connected In PD2 And The Time Is Displaying On A 6 Seven Segment Using Decoder
 * 7447 Using Multiplexing The Decoder Connect On First Four Pins In Port C And The Enable Of Six Seven Segment
 * Connect On First Six Pins On Port A . When Count Up Mode (Default) A Red Led On  And When Count Down Mode A
 * Yellow Led Is On , And In Count Down Mode You Can Set Your Stop Watch From Some Push Buttons PB1 -> Increment Hours
 * , PB0 -> Decrement Hours , PB4 Increment Minutes ,PB3 -> Decrement Minutes ,PB6 -> Increment Seconds , PB5 ->
 * Decrement Seconds To Determinate A Specific Time And After  Finishing A Green Led Will On As Indicator To Time
 *  Finishing
 *   */


#include <avr/io.h>
#include <avr/interrupt.h>
#include <util/delay.h>

unsigned char SEC_L    = 0;  // variable to increment or decrement low value of second
unsigned char SEC_H    = 0; // variable to increment or decrement high value of second
unsigned char MIN_L    = 0; // variable to increment or decrement low value of minutes
unsigned char MIN_H    = 0; // variable to increment or decrement high value of minutes
unsigned char HOUR_L   = 0; // variable to increment or decrement low value of hours
unsigned char HOUR_H   = 0; // variable to increment or decrement high value of hours
unsigned char COUNT_UP = 1; // variable to make application count up or count down  when 1 up  and when 0 down


           /*function to select the seven segment to enable or disable seven segment as we use multiplexing */

void Display_Number(unsigned char number ,unsigned char Number_7Seg)
{
	switch (Number_7Seg)
	{

	case 1:								/* case one to display second low  */
			PORTC = (PORTC & 0XF0) | ((number) & 0X0F); // write the value that i need to display on 7 segment
			PORTA |= (1 << 5);							// switch on the first 7 segment to display second low
			_delay_ms(5);								// small time for multiplexing between six 7 segment
			PORTA &= ~(1 << 5);							// switch off the 7 segment after displaying number
		break;
	case 2:							   /* case two to display second high  */
		    PORTC = (PORTC & 0XF0) | ((number) & 0X0F);
			PORTA |= (1 << 4);
			_delay_ms(5);
			PORTA &= ~(1 << 4);

			break;
	case 3:								/* case three to display minutes low */
		    PORTC = (PORTC & 0XF0) | ((number) & 0X0F);
			PORTA |= (1 << 3);
			_delay_ms(5);
			PORTA &= ~(1 << 3);

			break;
	case 4:								/* case four to display minutes high  */
			PORTC = (PORTC & 0XF0) | ((number) & 0X0F);
			PORTA |= (1 << 2);
			_delay_ms(5);
			PORTA &= ~(1 << 2);

			break;
	case 5:								/* case five to display hours low */
		    PORTC = (PORTC & 0XF0) | ((number) & 0X0F);
			PORTA |= (1 << 1);
			_delay_ms(5);
			PORTA &= ~(1 << 1);

			break;
	case 6:								/* case six to display hours high  */
		    PORTC = (PORTC & 0XF0) | ((number) & 0X0F);
			PORTA |= (1 << 0);
			_delay_ms(5);
			PORTA &= ~(1 << 0);

			break;
	}
	 PORTA &= ~(0x3F);
}

            /* ISR of interrupt 0 that will reset the application it will set all variables to 0 and set count up  */

ISR(INT0_vect)
{
	TCNT1  = 0;
	SEC_L  = 0;
	SEC_H  = 0;
	MIN_L  = 0;
	MIN_H  = 0;
	HOUR_L = 0;
	HOUR_H = 0;
	COUNT_UP=1;


}

          /*ISR of interrupt 1 it will pause the stop watch by stop timer clock     */

ISR(INT1_vect)
{
	TCCR1B &= ~(1 << CS12) ;


}
          /* ISR of interrupt 2 it will resume the stop watch from its stop value by set the timer clock  */

ISR(INT2_vect)
{
	TCCR1B |= (1 << CS12) ;   /* Set Timer Clock Fcpu / 64   */

}

         /* ISR of timer 1 it will increment or decrement stop watch  each second according to the type of mode  */


ISR(TIMER1_COMPA_vect)
{
	if(COUNT_UP == 1)   /* if the count up button pressed it will set count up variable and stop watch start count
	                     up and this is the default mode it will set when you start the application */
	{



		PORTD &= ~(1 << PD0);   /* led off when start count up as the time not finish */
		SEC_L++;

		if(SEC_L > 9)  /*if second low reached 9 this will increment second high and second low star from 0 */
		{
			SEC_L = 0;

			SEC_H++;

			if(SEC_H > 5)  /*if second high reached to 5 this will increment minute low
							 and second high and second low start from 0   */
			{
				SEC_H = 0;
				SEC_L = 0;
				MIN_L++;


				if(MIN_L > 9)  /* if minute low reached to 9 this will increment minutes high
								  and minutes low , second low ,second high will start from 0 */
				{
					MIN_L = 0;
					SEC_H = 0;
					SEC_L = 0;

					MIN_H++;

					if(MIN_H > 5)  /* if minutes high reached to  5 this mean 1 hour and hour low
									   will increment and start to count a new hour*/
					{
						HOUR_L++;
						MIN_H = 0;
						MIN_L = 0;
						SEC_H = 0;
						SEC_L = 0;

						if(HOUR_L > 9) /* if hour low reached 9 hour high increment and second and minutes
										  and hour low will return to zero */
						{
							HOUR_L =0;
							MIN_H = 0;
							MIN_L = 0;
							SEC_H = 0;
							SEC_L = 0;

							HOUR_H++;

							if((HOUR_H == 2) && (HOUR_L > 3) )
							{
								HOUR_L = 0;  /* in our stop watch we use 24 hour  mode not 12 hour mode
												so when hour high reached to 2 and hour low reached to 3
												our stop watch will start from 00:00:00 as indicator to
												12 AM  */
								HOUR_H = 0;
								MIN_H = 0;
								MIN_L = 0;
								SEC_H = 0;
								SEC_L = 0;
							}
						}


					}
				}



			}
		}

	}
	else if(COUNT_UP == 0)   /* if the count down set the stop watch start to count down after you select the
	                             wanted time after which it will set the buzzer or set green led as indicator to
	                             time is finished and when the stop watch to count up the buzzer and green led
	                             will off   */
	{
		COUNT_UP = 1;


		if (SEC_L != 0)  //  decrement SEC_L if it is not 0
		{
		    SEC_L--;
		}
		else
		{
		    if (SEC_H != 0)  /* if second high not zero and second low is zero we need to decrement second
		                        high and return second low to 9  */
		    {
		        SEC_H--;
		        SEC_L = 9;
		    }

		    else
		    {              /* if second high is zero and minutes low not 0 we need to decrement minutes low
		                      and return second high to 5 and second low to 9  */
		        if (MIN_L != 0)
		        {
		            MIN_L--;
		            SEC_H = 5;
		            SEC_L = 9;
		        }
		        else if (MIN_H != 0)
		        {               /* if second high is zero and minutes high not 0 we need to decrement minutes high
		            MIN_H--;       and return minutes low to 9 , second high to 5 and second low to 9  */
		            MIN_L = 9;
		            SEC_H = 5;
		            SEC_L = 9;
		        }
		        else
		        {          /* if second high is zero and minutes high not 0 and hours low not zero we need to decrement hours low
		                       and return minutes high to 5 ,minutes low to 9, second high to 5 and second low to 9  */
		            if (HOUR_L != 0)
		            {
		                HOUR_L--;
		                MIN_H = 5;
		                MIN_L = 9;
		                SEC_H = 5;
		                SEC_L = 9;
		            }              /* if second high is zero , second low is 0,minutes low is zero ,minutes high is 0
                                      ,hours low is 0 and hours high not zero we need to decrement hours high
                                      and return hours low to 9 , minutes high to 5 ,minutes low to 9,
                                       second high to 5 and second low to 9  */

		            else if (HOUR_H != 0)
		            {
		                HOUR_H--;
		                HOUR_L = 9;
		                MIN_H = 5;
		                MIN_L = 9;
		                SEC_H = 5;
		                SEC_L = 9;
		            }
		            else   /* if all variables SEC_H , SEC_L , MIN_H ,MIN_L ,HOUR_H ,HOUR_L is 0 this mean that
		                      the stop watch finished the desired time and will generate buzzer sound and turn on
		                      the green led as indicator to time is finished          */
		            {
		            	if((SEC_L == 0) && (SEC_H == 0) && (MIN_L== 0) && (MIN_H == 0) && (HOUR_L==0) && (HOUR_H == 0))
						{
							PORTD |= (1 << PD0);  /* when the stop watch finish the desired time buzzer
													 and green led will set */


						}
		            }
		        }
		    }
		}




	}


}
           /* Function to Set Interrupt 0 Initialization by make PD2 as input and use its internal pull up resistor
            * by set PD2 in port register and set INT0 in global interrupt control register and set ISC01 in MCUCR
            * to set the interrupt with the falling edge of PD2    */

void INT0_INT(void)
{
	DDRD &= ~(1 << PD2);
	PORTD |= (1 << PD2);
	GICR |= (1 << INT0);
	MCUCR |= (1 << ISC01);

}

           /* Function to Set Interrupt 1 Initialization by make PD3 as input and set INT1 in global interrupt
            * control register and set ISC11 and ISC10 in MCUCR to set the interrupt with the rising edge of PD3 */


void INT1_INT(void)
{
	DDRD &= ~(1 << PD3);
	GICR |= (1 << INT1);
	MCUCR |= (1 << ISC10) | (1 << ISC11);

}

           /* Function to Set Interrupt 2 Initialization by make PB2 as input and use its internal pull up resistor
            * by set PB2 in port register and set INT2 in global interrupt control register and set ISC2 in MCUCSR
            * to set the interrupt with the falling edge of PB2    */

void INT2_INT(void)
{
	DDRB &= ~(1 << PB2);
	PORTB |= (1 << PB2);
	GICR |= (1 << INT2);
	MCUCSR &= ~(1 << ISC2);

}
            /*Function to initialize TIMER1 CTC MODE to can handle increment or decrement time   */

void TIMER1_CTC_INT(void)
{
	TCNT1 = 0;              /* clear timer counter register to make timer start count from 0    */
	OCR1A = 62500;           /*put maximum value in compare register that make matched and timer start from 0
	                           62500 this value that when timer reach to it means one second and timer generate
	                           interrupt to increment second  */
	TCCR1A |= (1 << FOC1A);  /* set force output compare as compare mode  in TCCR1A*/
	TCCR1B = (1 << WGM12) | (1 << CS12) ; /* select CTC mode by set WGM12  and presacaler 64 by set CS12 in TCCR1B */
	TIMSK |= (1 << OCIE1A);    /* set output compare  interrupt OCIE1A in TIMSK register  */

}







int main(void)
{
	SREG |= (1 << 7);   /* set I-bit to set mask able interrupt  */
	DDRB &= 0X00;       /* set port B as inputs by Clear DDRB register */
	PORTB |= 0XFF;      /* use pull up resistor with all inputs in port B by set port register  */
	DDRA |= 0X7F;       /* set first six bits in port A as output to select one of display 7 segment by set DDRA Reg */
	DDRC |= 0X0F;       /* set first four bits in port c as output to connect decoder 7447 that show number on 7 seg  */
	DDRD |= 0X3D;       /* set pins in port D as inputs to use it in increment or decrement time when use count down    */
	PORTA &= ~(0x3F);   /* clear first six bits in port D to off 7 segment   */
	PORTD &= ~(1 << PD4);  /* clear PD4 to off red led   */
	PORTD &= ~(1 << PD5);  /* clear PD5 to off Yellow led   */
	PORTD &= ~(1 << PD0);  /* clear PD0 to off green led  */
	unsigned char button_pressed_HOUR_INC = 0;  /* variable to prevent continuous increment of HOUR when PB1 press*/
	unsigned char button_pressed_HOUR_DEC = 0;  /* variable to prevent continuous decrement of HOUR when PB0 press */
	unsigned char button_pressed_MIN_INC  = 0;  /* variable to prevent continuous increment of MIN when PB4 press */
	unsigned char button_pressed_MIN_DEC  = 0;  /* variable to prevent continuous decrement of MIN when PB3 press */
	unsigned char button_pressed_SEC_INC  = 0;  /* variable to prevent continuous increment of SEC when PB6 press */
	unsigned char button_pressed_SEC_DEC  = 0;  /* variable to prevent continuous decrement of SEC when PB5 press*/

	INT0_INT();             /* Call function INT0_INT to make initialization of INT0  */
	INT1_INT();             /* Call function INT1_INT to make initialization of INT1 */
	INT2_INT();             /* Call function INT2_INT to make initialization of INT2 */
	TIMER1_CTC_INT();       /* Call function TIMER1_INT to make initialization of TIMER1 */



	while(1)
	{

		Display_Number(SEC_L,1);  /* display SEC_L always  */
		Display_Number(SEC_H,2);  /* display SEC_H always  */
		Display_Number(MIN_L,3);  /* display MIN_L always  */
		Display_Number(MIN_H,4);  /* display MIN_H always  */
		Display_Number(HOUR_L,5); /* display HOUR_L always  */
		Display_Number(HOUR_H,6); /* display HOUR_H always  */








		if((!(PINB & (1 << PB7))))  /* if push button count up and down pressed count down mode will start	                               and if released count up mode will start    */
		{

			PORTD |= (1 << PD5);     /* option of count down this mode turn on the yellow led and turn off the
													 red led if the push button pressed  */
			PORTD &= ~(1 << PD4);
			COUNT_UP = 0;











					/* all buttons PB1 ,PB0,PB3,PB4,PB5,PB6 can only use in count down mode to set with them
					 * a desired time after you pause the stop watch and toggle the mode to count down
					 * after setting time press resume to start count down  */


				   /* first button PB1 with this button you can increment hours  */

			if((PINB & (1 << PB1)))
			{

				if((PINB & (1 << PB1)))
				{
					if(button_pressed_HOUR_INC == 0)
					{


						HOUR_L++;
						if(HOUR_L > 9)
						{
								HOUR_L = 0;
								HOUR_H++;
						}


						if((HOUR_H == 2)  & ( HOUR_L == 4))
						{
								HOUR_L = 0;
								HOUR_H = 0;

						}
						button_pressed_HOUR_INC = 1;

					}


			  }


			}
			else
			{
				button_pressed_HOUR_INC = 0;
			}
						 /* second button is PB0 with this button you can decrement hours */

			if(PINB & (1 << PB0))
			{

				if(button_pressed_HOUR_DEC == 0)
				{
					button_pressed_HOUR_DEC = 1;


					if(HOUR_H == 0)
					{

						if((HOUR_L == 0 ) )
						{
							HOUR_H = 2;
							HOUR_L = 3;
						}
						else
						{
							HOUR_L --;
						}



					}
					else
					{
						if(HOUR_L == 0)
						{
							HOUR_H--;
							HOUR_L = 9;
						}
						else
						{
							HOUR_L--;

						}

					}

				}

			}
			else
			{
				button_pressed_HOUR_DEC = 0;
			}


						   /* third button is PB4 with this button you can increment minutes */
			if(PINB & (1 << PB4))
			{

				if(button_pressed_MIN_INC == 0)
				{
					button_pressed_MIN_INC = 1;



					 MIN_L++;
					 if(MIN_L > 9)
					  {
						   MIN_H++;
						   MIN_L = 0;
						   if(MIN_H > 5)
						   {
								MIN_H = 0;
						   }
					  }

				}

			}
			else
			{
				button_pressed_MIN_INC = 0;
			}

					  /* fourth button is PB3 with this button you can decrement minutes     */
			if(PINB & (1 << PB3))
			{

				if(button_pressed_MIN_DEC == 0)
				{
					 button_pressed_MIN_DEC = 1;



					 if (MIN_L == 0)
					  {
						  if (MIN_H == 0)
						   {
								MIN_H = 5;
								MIN_L = 9;
						   }
						  else
						   {
								MIN_H--;
								MIN_L = 9;
						   }
					   }
					 else
						{
							MIN_L--;
						}

				}

			}
			else
			{
				button_pressed_MIN_DEC = 0;
			}



					   /* fifth button is PB6 with this button you can increment seconds */
			if(PINB & (1 << PB6))
			{

				if(button_pressed_SEC_INC == 0)
				{
					button_pressed_SEC_INC = 1;



					 SEC_L++;
					 if(SEC_L > 9)
					   {
							SEC_L = 0;
							SEC_H++;
							if(SEC_H > 5)
							{
							   SEC_H = 0;
							}
						}

				 }

			}
			else
			{
				button_pressed_SEC_INC = 0;
			}

				 /* six button is PB5 with this button you can decrement seconds */

			if(PINB & (1 << PB5))
			{


				if(button_pressed_SEC_DEC == 0)
				{
					button_pressed_SEC_DEC = 1;


					 if (SEC_L == 0)
					  {
						   if (SEC_H == 0)
							{
								SEC_H = 5;
								SEC_L = 9;
							}
						 else
							{
								SEC_H--;
								SEC_L = 9;
							 }
					   }
					 else
					   {
							SEC_L--;
					   }
				}

			 }
			else
			 {
				button_pressed_SEC_DEC = 0;
			 }




		}
		else
		{              /* option of count up mode this mode while turn on red led and turn off the yellow led
		                * and this the default mode that run once you run the application and operate when
		                * the push button count up and down button is released */


			PORTD |= (1 << PD4);
			PORTD &= ~(1 << PD5);




		}








	}



	  return 0;


}






