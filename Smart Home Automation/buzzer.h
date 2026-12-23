/*
 * buzzer.h
 *
 *  Created on: Oct 7, 2024
 *      Author: Hamed
 */

#ifndef BUZZER_H_
#define BUZZER_H_



#define BUZZER_PORT_ID  PORTD_ID
#define BUZZER_PIN_ID   PIN3_ID

#define BUZZER_ON       LOGIC_HIGH
#define BUZZER_OFF      LOGIC_LOW

void BUZZER_init(void);

void BUZZER_on(void);

void BUZZER_off(void);




#endif /* BUZZER_H_ */
