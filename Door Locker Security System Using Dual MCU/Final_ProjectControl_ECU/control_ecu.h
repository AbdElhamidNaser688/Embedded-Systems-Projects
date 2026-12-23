/*
 * control_ecu.h
 *
 *  Created on: Oct 26, 2024
 *      Author: Hamed
 */

#ifndef CONTROL_ECU_H_
#define CONTROL_ECU_H_
#include "std_types.h"
#include "gpio.h"

#define THE_PASSWORD_IS_CORRECT  TRUE
#define THE_PASSWORD_NOT_CORRECT FALSE

#define ERROR 0
#define SUCCESS 1



#define PASSWORD_SIZE 5
#define MAX_TRIES  3
#define  EEPROM_PASSWORD_LOCATION1 0x0000

#define  RETURN_TO_OPEN_DOOR_AND_CHANGE_PASSWORD_OPTION  0XAA
#define  DISPLAY_ERROR_MESSAGE  0X00

#define MC2_READY 0x10

#define PIR_SENSOR_DETECT_MOTION_CON    0xEE
#define PIR_SENSOR_DETECT_NO_MOTION_CON 0XDD
#define  FINISH 0xFF



uint8 i;

void receivePasswordAndCheckIfTrue(void);
void getPasswordToCompareItWithSavedPasswordInEEPROM(void);
void ExecutionCallBackFunctionForMotor(void);
void ExecutionCallBackFunctionForBuzzer(void);
void StepOneInSubOption(void);




#endif /* CONTROL_ECU_H_ */
