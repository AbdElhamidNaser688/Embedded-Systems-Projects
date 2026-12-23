/*
 * control_ecu.c
 *
 *  Created on: Oct 26, 2024
 *      Author: Hamed
 */

#include "control_ecu.h"
#include "uart.h"
#include "twi.h"
#include "eeprom.h"
#include "fan.h"
#include "pwm.h"
#include <util/delay.h>
#include "buzzer.h"
#include "pir.h"
#include "timer.h"
#include "avr/io.h"  // enable I-bit


uint8 Intered_password[PASSWORD_SIZE ] = {0};
uint8 Checked_password[PASSWORD_SIZE ] = {0};
uint8 Compare_Password[PASSWORD_SIZE ] = {0};
uint8 Password_In_EEPROM[PASSWORD_SIZE ] = {0};


uint8 tries_number = 0;
uint8 no_equal_flag = 0;
uint8 g_tick0 = 0;
uint8 g_tick1 = 0;
uint8 suspend_15_sec = 0;

uint8 suspend_one_minute = 0;


UART_ConfigType UART_Configurations = {DATA_8_BITS,DISABLE_PARITY,ONE_BIT,9600};
TWI_ConfigType TWI_Configurations = { 0x01,0x02};
Timer_ConfigType TimerConfigrations_15_Sec = {0,0,TIMER1_ID,F_CPU_1024,NORMAL_MODE};
Timer_ConfigType TimerConfigrations_One_MIn = {0,54688,TIMER1_ID,F_CPU_1024,CTC_MODE};




int main(void)
{
	DcMotor_Init();
	BUZZER_init();
	TWI_init(&TWI_Configurations);
	UART_init(&UART_Configurations);
	SREG |= (1 << 7);
	uint8 receive;
	_delay_ms(1200);
	while(1)
	{
		receivePasswordAndCheckIfTrue();
		receive = UART_reciveByte();
		if(receive == 'v')
		{
			getPasswordToCompareItWithSavedPasswordInEEPROM();
		}


		if(receive == 'V')
		{
			StepOneInSubOption();
			receivePasswordAndCheckIfTrue();
			receivePasswordAndCheckIfTrue();
			getPasswordToCompareItWithSavedPasswordInEEPROM();

		}
	}
}






void receivePasswordAndCheckIfTrue(void)
{
	uint8 i,j,k,f;
	uint8 passworIsCorrect = TRUE;

	UART_sendByte('A');
	for(i = 0;i < PASSWORD_SIZE;i++)
	{
		Intered_password[i] = UART_reciveByte();
	}

	for(j = 0;j < PASSWORD_SIZE ;j++)
	{
		Checked_password[j] = UART_reciveByte();
	}

	for(k= 0;k < PASSWORD_SIZE ;k++)
	{
		if(Intered_password[k] != Checked_password[k])
		{
			passworIsCorrect = FALSE;
			break;
		}
	}

	if(passworIsCorrect == TRUE)
	{
		for(f = 0;f < PASSWORD_SIZE;f++)
		{
			EEPROM_writeByte(EEPROM_PASSWORD_LOCATION1 + f,Intered_password[f]);
			_delay_ms(10);
		}

		if(UART_reciveByte() == 'G')
		{
			UART_sendByte(THE_PASSWORD_IS_CORRECT);
		}
	}
	else
	{
		if(UART_reciveByte() == 'G')
		{
			UART_sendByte(THE_PASSWORD_NOT_CORRECT);
		}
	}
}


/*The function that execute when call back it will turn off the door and deinit the timer 0 after
 * 15 second */
void ExecutionCallBackFunctionForMotor(void)
{
	g_tick1++;
	if(g_tick1 == 2)
	{
		UART_sendByte('F');
		DcMotor_Rotate(STOP,0);
		Timer_deInit(TIMER1_ID);
		g_tick1 = 0;
		suspend_15_sec = 1;
	}
}

void ExecutionCallBackFunctionForBuzzer(void)
{
	g_tick1++;
	if(g_tick1 == 8)
	{
		BUZZER_off();
		Timer_deInit(TIMER1_ID);
		suspend_one_minute = 1;
		g_tick1 = 0;
	}
}


void StepOneInSubOption(void)
{
	uint8 i=0,j=0,k=0 ,status=0;

		UART_sendByte('P');
		for(i = 0;i < PASSWORD_SIZE;i++) /*receive old password from user HML_ECU */
		{
			Compare_Password[i] = UART_reciveByte();
		}


		/* get password in eeprom and stor it in Password_In_EEPROM
		 * array to compare it with the old password  */
		for(k = 0;k < PASSWORD_SIZE;k++)
		{
		//	status = EEPROM_readByte(((uint16)EEPROM_PASSWORD_LOCATION1 + k ),(Password_In_EEPROM + k)) ;
		}

		for(j = 0;j < PASSWORD_SIZE;j++)
		{
			if(Compare_Password[j] != Intered_password[j])
			{
				no_equal_flag = 1;
				break;
			}
			else
			{
				no_equal_flag = 0;
			}
		}

		/*if entered password not equal in eeprom and number of tries less than 3
					                               CONTROL_ECU will send to HML_ECU to ask user to enter password if
					                               number of tries eaual 3 the buzzer will opened and CONTROL_ECU will

					                               send to HML_ECU to display error message*/



}

/*********************************************************************/

void getPasswordToCompareItWithSavedPasswordInEEPROM(void)
{
	uint8 i=0,j=0,k=0 ,status=0;

	UART_sendByte('P');
	for(i = 0;i < PASSWORD_SIZE;i++) /*receive old password from user HML_ECU */
	{
		Compare_Password[i] = UART_reciveByte();
	}

	            /* get password in eeprom and stor it in Password_In_EEPROM
	               array to compare it with the old password  */
	for(k = 0;k < PASSWORD_SIZE;k++)
	{
	//	status = EEPROM_readByte(((uint16)EEPROM_PASSWORD_LOCATION1 + k ),&Password_In_EEPROM[k]) ;
	}

	for(j = 0;j < PASSWORD_SIZE;j++)
	{
		if(Compare_Password[j] != Intered_password[j])
		{
			no_equal_flag = 1;
			break;
		}
		else
		{
			no_equal_flag = 0;
		}
	}

			/*if entered password not equal in eeprom and number of tries less than 3
	          CONTROL_ECU will send to HML_ECU to ask user to enter password if
	          number of tries eaual 3 the buzzer will opened and CONTROL_ECU will
	         send to HML_ECU to display error message*/






		if(no_equal_flag == 1)
		{
			no_equal_flag = 0;
			tries_number++;
			UART_sendByte(THE_PASSWORD_NOT_CORRECT);
			if(tries_number < MAX_TRIES)
			{
				UART_sendByte('Y');
				getPasswordToCompareItWithSavedPasswordInEEPROM();
			}
			else if(tries_number == MAX_TRIES)
			{

				/*if user entered password not equal old password in eeprom for three times
				 * the buzzer will opened to a minute and the CONTROL_ECU will send to
				 * HML_ECU to display ERROR MESSAGE */


				UART_sendByte(DISPLAY_ERROR_MESSAGE);
				BUZZER_on();
				Timer_init(&TimerConfigrations_One_MIn);
				Timer_setCallBack(ExecutionCallBackFunctionForBuzzer,TIMER1_ID);
				while(suspend_one_minute != 1);
				receivePasswordAndCheckIfTrue();
				getPasswordToCompareItWithSavedPasswordInEEPROM();
			}
		}
		else
		{
			tries_number = 0;
			UART_sendByte(THE_PASSWORD_IS_CORRECT);
			DcMotor_Rotate(CW,100);
			Timer_init(& TimerConfigrations_15_Sec);
			Timer_setCallBack(ExecutionCallBackFunctionForMotor,TIMER1_ID);
			while(suspend_15_sec != 1);
			UART_sendByte(FINISH);
			if(PIR_getState() == PIR_SENSOR_DETECT_MOTION)
			{
				UART_sendByte(PIR_SENSOR_DETECT_MOTION_CON);
				while(PIR_getState() != PIR_SENSOR_DETECT_NO_MOTION);
				UART_sendByte(PIR_SENSOR_DETECT_NO_MOTION_CON);
				DcMotor_Rotate(ACW,100);
				Timer_init(&TimerConfigrations_15_Sec);
				Timer_setCallBack(ExecutionCallBackFunctionForMotor,TIMER1_ID);
				while(suspend_15_sec != 1);
				UART_sendByte(FINISH);
			}
			UART_sendByte(PIR_SENSOR_DETECT_NO_MOTION);
			DcMotor_Rotate(ACW,100);
			Timer_init(&TimerConfigrations_15_Sec);
			Timer_setCallBack(ExecutionCallBackFunctionForMotor,TIMER1_ID);
			while(suspend_15_sec != 1);
			UART_sendByte(FINISH);
		}

}


/*
 *


						if(PIR_getState() == PIR_SENSOR_DETECT_MOTION_CON)
						{
							_delay_ms(100);
							UART_sendByte(PIR_SENSOR_DETECT_MOTION_CON);
							while(PIR_getState() != PIR_SENSOR_DETECT_NO_MOTION_CON);
							UART_sendByte(PIR_SENSOR_DETECT_NO_MOTION_CON);
							//_delay_ms(100);
							DcMotor_Rotate(ACW,100);
							Timer_init(&TimerConfigrations_15_Sec);
							Timer_setCallBack(ExecutionCallBackFunctionForMotor,TIMER1_ID);
							suspend_one_minute = 1;
							UART_sendByte(PIR_SENSOR_DETECT_NO_MOTION_CON);

						}
						else
						{

							UART_sendByte(PIR_SENSOR_DETECT_NO_MOTION_CON);
							DcMotor_Rotate(ACW,100);
							Timer_init(&TimerConfigrations_15_Sec);
							Timer_setCallBack(ExecutionCallBackFunctionForMotor,TIMER1_ID);
							suspend_one_minute = 1;


						}

				}


 * */










