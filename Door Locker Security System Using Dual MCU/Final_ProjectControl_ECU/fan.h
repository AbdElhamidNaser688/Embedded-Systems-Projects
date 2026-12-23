/*
 * fan.h
 *
 *  Created on: Oct 6, 2024
 *      Author: Hamed
 */

#ifndef FAN_H_
#define FAN_H_

#include "std_types.h"

typedef enum
{
	CW,ACW,STOP
}DcMotor_State;


#define IN1_PORT_ID    PORTD_ID
#define IN1_PIN_ID     PIN6_ID

#define IN2_PORT_ID    PORTD_ID
#define IN2_PIN_ID     PIN7_ID

#define ENABLE_PORT_ID     PORTB_ID
#define ENABLE_PIN_ID      PIN3_ID

void DcMotor_Init(void);
void DcMotor_Rotate(DcMotor_State state, uint8 speed);






#endif /* FAN_H_ */
