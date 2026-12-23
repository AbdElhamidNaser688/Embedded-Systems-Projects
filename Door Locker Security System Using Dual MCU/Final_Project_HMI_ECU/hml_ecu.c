/*
 * hml_ecu.c
 *
 *  Created on: Oct 26, 2024
 *      Author: Hamed
 */
#include "hml_ecu.h"
#include "lcd.h"
#include <util/delay.h>
#include "keypad.h"
#include "uart.h"
#include "timer.h"
#include <avr/io.h>




#define PASSWORD_SIZE 5
#define NO_KEY_PRESSED 0XFF
#define ENTER_KEY 13



uint8 Intered_password[PASSWORD_SIZE + 1] ={0};
uint8 Second_Intered_password[PASSWORD_SIZE + 1] ={0};
uint8 Checked_password[PASSWORD_SIZE + 1] = {0};


uint8 flag = THE_PASSWORD_NOT_CORRECT;
uint8 open_door;
uint8 change_password;
uint8 g_tick1 = 0;
uint8 suspend_15_sec = 0;
uint8 suspend_One_Min = 0;

Timer_ConfigType TimerConfigrations_15_Sec = {0,0,TIMER1_ID,F_CPU_1024,NORMAL_MODE};
Timer_ConfigType TimerConfigrations_One_MIn = {0,54688,TIMER1_ID,F_CPU_1024,CTC_MODE};
UART_ConfigType UART_Configurations = {DATA_8_BITS,DISABLE_PARITY,ONE_BIT,9600};






int main(void)
{

	LCD_init();
	UART_init(&UART_Configurations);
	//UART_init(9600);


	SREG |= (1 << 7);


	LCD_displayStringRowColumn(0,1,"Hello In Your");
	LCD_displayStringRowColumn(1,0,"Door Lock System");
	_delay_ms(1000);
	LCD_clearScreen();

	while(1)
	{
		getPasswordFromUser();
		sendPasswordToControlEcu();
		returnCorrectPasswordState();
		optionsAfterKnowPasswordState();
		optionsOpenDoorAndChangePassword();
		optionsAfterOpenDoor();
	}
	return 0;


}


void getPasswordFromUser(void)
{
	uint8 i,j;
    uint8_t key;

    // First password entry
    LCD_clearScreen();
    LCD_displayStringRowColumn(0,0,"Plz Enter Pass:");
    for ( i = 0; i < PASSWORD_SIZE + 1;i++)
    {
        key = KEYPAD_getPressedKey();
        _delay_ms(30);
        if((key >= 0) || (key <= 9) || (key == ENTER_KEY))
        {
            if ((key == ENTER_KEY) && (i == PASSWORD_SIZE + 1))
            {
                break;
            }
            Intered_password[i] = key;
            LCD_moveCursor(1, i);
            if(key != ENTER_KEY)
            {
            	 LCD_displayCharacter('*');  // Display '*' instead of actual number
            }
            _delay_ms(500);
        }
    }



    // Prompt user to re-enter the same password
    LCD_clearScreen();
    LCD_displayStringRowColumn(0,0,"Plz Re-enter the");
    LCD_displayStringRowColumn(1,0,"same pass:");
    for (j = 0; j < PASSWORD_SIZE + 1;j++)
    {
    	key = KEYPAD_getPressedKey();
		_delay_ms(30);
		if((key >= 0) || (key <= 9) || (key == ENTER_KEY))
		{
			if ((key == ENTER_KEY) && (i == PASSWORD_SIZE + 1))
			{
				break;
			}
            Checked_password[j] = key;
            LCD_moveCursor(1, j + 10);

            if(key != ENTER_KEY)
		   {
            	 LCD_displayCharacter('*');  // Display '*' instead of actual number
		   }
            _delay_ms(500);
        }
    }
}


void sendPasswordToControlEcu(void)
{
	uint8 i,j;          /* Send password to CONTROL_ECU via uart protocol which taken from user and stored in
	                                                 Intered_password array */
	if(UART_reciveByte() == 'A')
	{
		for(i = 0; i < PASSWORD_SIZE;i++ )
		{
			UART_sendByte( Intered_password[i]);
		}
	/* Send password to CONTROL_ECU via uart protocol which taken from user and stored in Checked_password array */
		for(j = 0; j < PASSWORD_SIZE;j++ )
		{
			UART_sendByte( Checked_password[j]);
		}
	}
}


/* Receive flag from CONTROL_ECU to know if the entered password
             equal or not*/

void returnCorrectPasswordState(void)
{
	UART_sendByte('G');
	flag = UART_reciveByte();         /* Receive flag state via uart protocol */
}



/* Options depend on state of flag that which indicate if the password equal or not */


void optionsAfterKnowPasswordState(void)
{
	if(flag == THE_PASSWORD_IS_CORRECT)  /* if the flag value indicate to equal password */
	{
		LCD_clearScreen();
		LCD_displayStringRowColumn(0,1,"+ : Open Door");   /* Open door option if you pressed + button in keypad*/
		LCD_displayStringRowColumn(1,1,"- : Change Pass"); /* change password option if you pressed + button in keypad*/

	}
	else
	{     /* if the flag value indicate to  not equal password */
		LCD_clearScreen();
		getPasswordFromUser();  /* Ask user to enter password again */
		sendPasswordToControlEcu();  /* Send password to CONTROL_ECU via uart protocol*/
		returnCorrectPasswordState();
		optionsAfterKnowPasswordState();
								/* Receive the state of flag which indicate to equal password or not
								  and then return to options of open door or change password if
								  password is correct and if not ask user again to enter pass etc....*/

	}
}






/* if user select option of open door will ask him to enter the old password */

void enterPasswordToCompareWithSavedPassword(void)
{
	uint8 i,key;


	LCD_clearScreen();
	LCD_displayStringRowColumn(0,0,"Plz Enter Old");
	LCD_displayStringRowColumn(1,0,"Pass:");
	for(i = 0;i < PASSWORD_SIZE + 1;i++)
	{
		key = KEYPAD_getPressedKey();
		_delay_ms(30);
		if((key >= 0) || (key <= 9) || (key == ENTER_KEY))
		{
			if ((key == ENTER_KEY) && (i == PASSWORD_SIZE + 1))
			{
				break;
			}
			Second_Intered_password[i] = key;
			LCD_moveCursor(1,i);
			if(key != ENTER_KEY)
			{
				LCD_displayStringRowColumn(1,i + 5,"*");
			}
			 _delay_ms(500);
		}
	}
}



/* Send old password to CONTROL_ECU to compare it with saved password in EEPROM via uart protocol which
 * stored in Second_Intered_password array */


void sendPasswordToConpareItWithPasswordInEEPROM(void)
{
	uint8 i;

	if(UART_reciveByte() == 'P')
	{
		for(i = 0; i < PASSWORD_SIZE;i++ )
		{
			UART_sendByte( Second_Intered_password[i]); /* send password via uart protocol*/
		}
	}
}


/* Function to select which function execute after user press + or - button in keypad*/

void optionsOpenDoorAndChangePassword(void)
{
	uint8 key;

	key = KEYPAD_getPressedKey();
	_delay_ms(500);

	switch(key)
	{
	case '+':
		UART_sendByte('v');
		optionsAfterOpenDoor();
		break;
	case '-':
		UART_sendByte('V');
		enterPasswordToCompareWithSavedPassword();
		sendPasswordToConpareItWithPasswordInEEPROM();
    	getPasswordFromUser();
		sendPasswordToControlEcu();
		returnCorrectPasswordState();
		optionsAfterKnowPasswordState();
		optionsOpenDoorAndChangePassword();
		break;
	}
}




void optionsAfterOpenDoor(void)
{
	uint8 receive_pass;
	uint8 receive_pir;
	uint8 receive;

	enterPasswordToCompareWithSavedPassword();    /*Ask user to enter old password function*/
	sendPasswordToConpareItWithPasswordInEEPROM();/* send password to CONTROL_ECU function*/
	receive_pass = UART_reciveByte();
	_delay_ms(100);
	if(receive_pass == THE_PASSWORD_IS_CORRECT)
	{
		LCD_clearScreen();
		LCD_displayStringRowColumn(0,1,"Door Unlocking"); /* Display on LCD door unlocking please wait */
		LCD_displayStringRowColumn(1,2,"Please Wait");
		while(UART_reciveByte() != FINISH);
		if(UART_reciveByte() != PIR_SENSOR_DETECT_NO_MOTION)
		{
			LCD_clearScreen();
			LCD_displayStringRowColumn(0,1,"Wait For People");
			LCD_displayStringRowColumn(1,2,"To Enter");
			if(UART_reciveByte() == PIR_SENSOR_DETECT_NO_MOTION)
			{
				LCD_clearScreen();
				LCD_displayString("Door Locking");
				Timer_init(&TimerConfigrations_15_Sec);
				Timer_setCallBack(ExecutionCallBackFunctionForDisplay,TIMER1_ID);
				while(suspend_15_sec != 1);
				//_delay_ms(10000);
				//while(UART_reciveByte() != FINISH);
				LCD_clearScreen();
			}


		}
		else
		{
			LCD_clearScreen();
			LCD_displayString("Door Locking");
			while(UART_reciveByte() != FINISH);
			LCD_clearScreen();

		}
	}
	else if(receive_pass == THE_PASSWORD_NOT_CORRECT )
	{
		receive = UART_reciveByte();
		if(receive == 'Y')
		{
			optionsAfterOpenDoor();
		}
		else if(receive == DISPLAY_ERROR_MESSAGE )
		{
			LCD_clearScreen();
			LCD_displayStringRowColumn(0,0,"System Locked");
			LCD_displayStringRowColumn(1,0,"Wait For 1 Min");
			Timer_init(&TimerConfigrations_One_MIn);
			Timer_setCallBack(ExecutionCallBackFunctionForError,TIMER1_ID);
			while(suspend_One_Min != 1);
			LCD_clearScreen();
			LCD_displayStringRowColumn(0,1,"+ : Open Door");   /* Open door option if you pressed + button in keypad*/
			LCD_displayStringRowColumn(1,1,"- : Change Pass"); /* change password option if you pressed + button in keypad*/
			optionsOpenDoorAndChangePassword();
			optionsAfterOpenDoor();
		}
	}
}



void ExecutionCallBackFunctionForError(void)
{
	g_tick1++;
	suspend_One_Min = 0;
	if(g_tick1 == 8)
	{
		Timer_deInit(TIMER1_ID);
		suspend_One_Min = 1;
		g_tick1 = 0;
	}
}


void ExecutionCallBackFunctionForDisplay(void)
{
	g_tick1++;
	suspend_15_sec = 0;
	if(g_tick1 == 2)
	{
		Timer_deInit(TIMER1_ID);
		g_tick1 = 0;
		suspend_15_sec = 1;
	}
}







