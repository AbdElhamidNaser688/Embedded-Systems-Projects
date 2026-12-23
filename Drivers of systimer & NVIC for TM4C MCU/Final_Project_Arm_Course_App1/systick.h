/*
 * systick.h
 *
 *  Created on: Dec 3, 2024
 *      Author: Hamed
 */

#ifndef SYSTICK_H_
#define SYSTICK_H_

/*******************************************************************************
 *                                Inclusions                                   *
 *******************************************************************************/
#include "std_types.h"

/*******************************************************************************
 *                           Preprocessor Definitions                          *
 *******************************************************************************/
#define ZERO_VALUE             0     /*Zero value to load it in register to clear it */
#define SYSTICK_FLAG_BIT_POS   16    /*the bit position of systick flag */
#define SYSTICK_DEINIT         0x00  /*the value load in control register in deinit function*/
#define SYSTICK_STOP_ENABLE    0x06  /*the value load in control register to Disable systick*/
#define SYSTICK_START_ENABLE   0x07  /*the value load in control register to start systick after stop*/
#define SYSTICK_POLLING_ENABLE  5    /*the value load in control register to use systick with polling techniqe*/

//*****************************************************************************
//
// Prototypes for the functions .
//
//*****************************************************************************
void SysTick_Init(uint16 a_TimeInMilliSeconds);
void SysTick_StartBusyWait(uint16 a_TimeInMilliSeconds);
void SysTick_Handler(void);
void SysTick_SetCallBack(volatile void (*Ptr2Func) (void)) ;
void SysTick_Stop(void);
void SysTick_Start(void);
void SysTick_DeInit(void);

#endif /* SYSTICK_H_ */
