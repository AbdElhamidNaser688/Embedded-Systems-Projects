/*
 * hml_ecu.h
 *
 *  Created on: Oct 26, 2024
 *      Author: Hamed
 */

#ifndef HML_ECU_H_
#define HML_ECU_H_
#include "std_types.h"

#define THE_PASSWORD_IS_CORRECT  TRUE
#define THE_PASSWORD_NOT_CORRECT FALSE

#define PIR_SENSOR_DETECT_MOTION     0xEE
#define PIR_SENSOR_DETECT_NO_MOTION  0XDD

#define MC2_READY 0x10
#define  FINISH 0xFF
#define  RETURN_TO_OPEN_DOOR_AND_CHANGE_PASSWORD_OPTION  0XAA
#define  DISPLAY_ERROR_MESSAGE  0X00



void getPasswordFromUser(void);
void sendPasswordToControlEcu(void);
void returnCorrectPasswordState(void);
void optionsAfterKnowPasswordState(void);
void enterPasswordToCompareWithSavedPassword(void);
void optionsOpenDoorAndChangePassword(void);
void sendPasswordToConpareItWithPasswordInEEPROM(void);
void optionsAfterOpenDoor(void);
void TimeForUnlockingDoor(void);
void ExecutionCallBackFunctionForError(void);
void ExecutionCallBackFunctionForDisplay(void);



#endif /* HML_ECU_H_ */
