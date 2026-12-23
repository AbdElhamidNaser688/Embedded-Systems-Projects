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


#define H_BRIDGE_INPUT_1_PORT_ID    PORTB_ID
#define H_BRIDGE_INPUT_1_PIN_ID     PIN0_ID

#define H_BRIDGE_INPUT_2_PORT_ID    PORTB_ID
#define H_BRIDGE_INPUT_2_PIN_ID     PIN1_ID

#define H_BRIDGE_ENABLE_PORT_ID     PORTB_ID
#define H_BRIDGE_ENABLE_PIN_ID      PIN3_ID

void DcMotor_Init(void);
void DcMotor_Rotate(DcMotor_State state, uint8 speed);






#endif /* FAN_H_ */
