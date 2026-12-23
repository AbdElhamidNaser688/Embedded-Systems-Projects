/*
 * ultrasonic.h
 *
 *  Created on: Oct 14, 2024
 *      Author: Hamed
 */

#ifndef ULTRASONIC_H_
#define ULTRASONIC_H_

#include "std_types.h"

#define ULTRASONIC_TRIGGER_PORT_ID  PORTD_ID
#define ULTRASONIC_TRIGGER_PIN_ID   PIN7_ID




#define SPEED_SOUND_INSTRUCTION_TIME  117.6


void Ultrasonic_init(void);
void Ultrasonic_Trigger(void);
uint16 Ultrasonic_readDistance(void);
void Ultrasonic_edgeProcessing(void);






#endif /* ULTRASONIC_H_ */
