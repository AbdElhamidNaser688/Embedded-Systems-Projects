/*
 * application.c
 *
 *  Created on: Oct 6, 2024
 *      Author: Hamed
 */
#include "application.h"
#include "lcd.h"
#include "fan.h"
#include "temp_sensor.h"
#include "pwm.h"
#include "flme_sensor.h"
#include "led.h"
#include "adc.h"
#include "buzzer.h"
#include "ldr.h"
#include "gpio.h"
#include "flme_sensor.h"
#include <util/delay.h>
#include "std_types.h"


uint32 temp = 0 ;
uint16 intensity = 0 ;
uint16 duty = 0 ;
uint8 flameValue  = 0;



int main(void)
{


	LCD_init();
	ADC_init();
	LM35_Sensor_init();
	DcMotor_Init();
	BUZZER_init();
	LDR_init();
	PWM_init_Oco_pin();
	FlameSensor_init();
	BUZZER_init();







	while(1)
	{

		 temp = LM35_getTemperature();
		 intensity = LDR_getLightIntensity();
		 flameValue = FlameSensor_getValue();




		 if(flameValue != FLAME_SENSOR_DETECT_FIRE)
		{
			 do
			{

				 LCD_displayStringRowColumn(0,4,"FAN IS");
				 LCD_displayStringRowColumn(1,0,"Temp=");
				 LCD_displayStringRowColumn(1,9,"LDR=");

			}while(flameValue == FLAME_SENSOR_DETECT_FIRE);


			DisplayIntensityOnLcd();
			DisplayTemperatureOnLcd();
			LM35_controlFan();
			LDR_controlLeds();

		}
		else
		{
			 FLAME_alrmHandler();

		 }





	}
}

void DisplayTemperatureOnLcd(void)
{





		LCD_moveCursor(1,5);
		if(temp >= 100)
		{
			LCD_intgerToString(temp);
		}
		else
		{
			LCD_intgerToString(temp);
			LCD_displayCharacter(' ');
		}







}

void DisplayIntensityOnLcd(void)
{

	LCD_moveCursor(1,13);

	if(temp >= 100)
	{
		LCD_intgerToString(intensity);
	}
	else
	{
		LCD_intgerToString(intensity);
		LCD_displayCharacter(' ');
	}


}

void FLAME_alrmHandler(void)
{


	if(FlameSensor_getValue() == FLAME_SENSOR_DETECT_FIRE)
	{
		LCD_clearScreen();
		LCD_displayStringRowColumn(0,0,"Critical alert!");
		BUZZER_on();
		while(FlameSensor_getValue() == FLAME_SENSOR_DETECT_FIRE);



	}
	LCD_clearScreen();
	BUZZER_off();



}



void LDR_controlLeds(void)
{
	if((intensity) > 70)
	{
		LED_off(RED_LED);
		LED_off(GREEN_LED);
		LED_off(BLUE_LED);
	}
	else if((intensity < 70) && (intensity >= 51))
	{
		LED_on(RED_LED);
	}
	else if((intensity < 50) && (intensity >= 16))
	{
		LED_on(RED_LED);
		LED_on(GREEN_LED);
	}
	else if((intensity < 15))
	{
		LED_on(RED_LED);
		LED_on(GREEN_LED);
		LED_on(BLUE_LED);
	}

}



void LM35_controlFan(void)
{
	if(temp >= 40)
	{
		duty = 255;
		PWM_Timer0_Start(duty);
		DcMotor_Rotate(CW,duty);
		LCD_displayStringRowColumn(0,11," ON ");
		LCD_displayCharacter(' ');


	}
	else if((temp < 40) && (temp >= 35))
	{
		duty = 192;
		PWM_Timer0_Start(duty);
		DcMotor_Rotate(CW,duty);
		LCD_displayStringRowColumn(0,11," ON ");
		LCD_displayCharacter(' ');


	}
	else if((temp < 35) && (temp >= 30))
	{
		duty = 128;
		PWM_Timer0_Start(duty);
		DcMotor_Rotate(CW,duty);
		LCD_displayStringRowColumn(0,11," ON ");
		LCD_displayCharacter(' ');


	}
	else if((temp < 30) && (temp >= 25))
	{
		duty = 64;
		PWM_Timer0_Start(duty);
		DcMotor_Rotate(CW,duty);
		LCD_displayStringRowColumn(0,11," ON ");
		LCD_displayCharacter(' ');


	}
	else if((temp < 25))
	{
		duty = 0;

		PWM_Timer0_Start(duty);
		DcMotor_Rotate(STOP,duty);
		LCD_displayStringRowColumn(0,11," OFF ");

	}


}





