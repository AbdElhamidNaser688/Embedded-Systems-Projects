/*
 * application.c
 *
 *  Created on: Oct 14, 2024
 *      Author: Hamed
 */


                                        /*simple car parking sensor system*/


				/*The aim of this project is to design a simple car parking sensor system that
				helps drivers detect obstacles and avoid collisions while parking. The system
				measures the distance between the car and an obstacle using an ultrasonic
				sensor and displays the distance on an LCD screen. LEDs and a buzzer
				provide visual and auditory warnings based on the proximity of the object   */

				/*                        The Project Component
				 * ATmega32 Microcontroller
			   	• HC-SR04 Ultrasonic Sensor
				• 16x2 LCD Display
				• Red, Green, and Blue LEDs
				• Buzzer */
				/*                       Pin Connections
				 * ATmega32:
				o Port A (PA1): Connected to LCD RS Pin
				o Port A (PA2): Connected to LCD E Pin
				o Port A (PA3 to PA6): Connected to LCD pins for data (D4-D7).
				o Port B (PC0 to PC2): Connected to Red, Green, and Blue LEDs
				respectively.
				o Port C (PC5): Connected to the transistor controlling the buzzer.
				o Port D (PD6): Echo pin for Ultrasonic sensor.
				o Port D (PD7): Trigger pin for Ultrasonic sensor.
				• Ultrasonic Sensor:
				o Echo: PD6.
				o Trigger: PD7.
				• LCD Display:
				o 4 bits mode.
				o RS: PA1.
				o RW: Ground.
				o E: PA2.
				o D4, D5, D6, D7: PA3, PA4, PA5 and PA6.
				• LEDs:
				o Red LED: PC0.
				o Green LED: PC1.
				o Blue LED: PC2.
				• Buzzer:
				o Connected to PC5.
				 * */

						/*Operation Description
						 *
						 *
						 * • The ultrasonic sensor emits an ultrasonic wave and listens for its reflection
						from a nearby object.
						• The ATmega32 microcontroller calculates the distance by measuring the
						time taken for the wave to return to the sensor.
						• The measured distance is displayed on the LCD in centimeters.
						• The system continuously updates and recalculates the distance, providing
						real-time feedback to the driver.
						• Distance to LED and Buzzer Mapping:
						o Distance <= 5 cm: All LEDs are flashing (Red, Green, Blue), Buzzer
						sounds, LCD shows "Stop."
						o 6 cm <= Distance <= 10 cm: All LEDs ON (Red, Green, Blue), No
						buzzer.
						o 11 cm <= Distance <= 15 cm: Red and Green LEDs ON, Blue LED OFF.
						o 16 cm <= Distance <= 20 cm: Only Red LED ON, others OFF.
						o Distance > 20 cm: All LEDs OFF, Buzzer OFF.*/

#include "application.h"
#include "ultrasonic.h"
#include <avr/io.h>
#include"lcd.h"
#include "buzzer.h"
#include "led.h"
#include <util/delay.h>
#include "icu.h"

uint16 measuredDistance ;
uint8 clearScreenFlag = 0;



int main(void)
{
	SREG |= (1 << 7);
	LCD_init();
	BUZZER_init();
	LEDS_init();
	Ultrasonic_init();






	while(1)
	{

		measuredDistance = Ultrasonic_readDistance();
		DisplayDistance();


		LEDS_ALARM_Notification();


	}
}

void DisplayDistance(void)
{
	LCD_displayStringRowColumn(0,0,"Distance =");

	LCD_moveCursor(0,10);

	if(measuredDistance >= 100)
	{
		LCD_intgerToString(measuredDistance);
	}
	else
	{
		LCD_intgerToString(measuredDistance);
		LCD_displayCharacter(' ');


	}
	LCD_displayStringRowColumn(0,14,"cm");




}


void LEDS_ALARM_Notification(void)
{
	if((clearScreenFlag == 1) && (measuredDistance > 5))
	{
		LCD_clearScreen();
		clearScreenFlag = 0;

	}




		if(measuredDistance > 20)
		{
			LED_off(RED_LED);
			LED_off(GREEN_LED);
			LED_off(BLUE_LED);

		}
		else if((measuredDistance <= 20) && (measuredDistance >= 16))
		{
			LED_on(RED_LED);
			LED_off(GREEN_LED);
			LED_off(BLUE_LED);

		}
		else if((measuredDistance <= 15) && (measuredDistance >= 11))
		{
			LED_on(RED_LED);
			LED_on(GREEN_LED);
			LED_off(BLUE_LED);

		}
		else if((measuredDistance <= 10) && (measuredDistance >= 6))
		{
			LED_on(RED_LED);
			LED_on(GREEN_LED);
			LED_on(BLUE_LED);


		}
		else if(measuredDistance <= 5)
		{
			clearScreenFlag = 1;
			LCD_displayStringRowColumn(1,5,"STOP!!!");

			LED_on(RED_LED);
			LED_on(GREEN_LED);
			LED_on(BLUE_LED);
			BUZZER_on();
			_delay_ms(500);
			LED_off(RED_LED);
			LED_off(GREEN_LED);
			LED_off(BLUE_LED);
			BUZZER_off();
			_delay_ms(500);


		}
		else
		{

		}



}
