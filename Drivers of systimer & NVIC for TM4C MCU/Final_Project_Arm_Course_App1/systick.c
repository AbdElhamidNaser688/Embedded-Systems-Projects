/*
 * systick.c
 *
 *  Created on: Dec 3, 2024
 *      Author: Hamed
 */
#include "tm4c123gh6pm_registers.h"
#include "common_macros.h"
#include "systick.h"

static volatile void (*g_callBackPtr)(void) = NULL_PTR;


/*********************************************************************
 * Service Name: SysTick_Init
 * Sync/Async: Synchronous
 * Reentrancy: reentrant
 * Parameters (in): a_TimeInMilliSeconds - The time you need for a speceific task
 * Parameters (inout): None
 * Parameters (out): None
 * Return value: None
 * Description: Function to initialize systick timer using interrupt technique
**********************************************************************/
void SysTick_Init(uint16 a_TimeInMilliSeconds)
{
    SYSTICK_CTRL_REG = ZERO_VALUE;     /* Clear Control Register When init systick timer*/
    SYSTICK_CURRENT_REG = ZERO_VALUE;     /* Clear current register */
    SYSTICK_RELOAD_REG = (uint32)((a_TimeInMilliSeconds )* (15999999/1000));  /* load needed time in load reg*/
    SYSTICK_CTRL_REG = SYSTICK_START_ENABLE;  /*enable systick ,systick interrupt and set system clock*/
}

/*********************************************************************
 * Service Name: SysTick_StartBusyWait
 * Sync/Async: Synchronous
 * Reentrancy: reentrant
 * Parameters (in): a_TimeInMilliSeconds - The time you need for a speceific task
 * Parameters (inout): None
 * Parameters (out): None
 * Return value: None
 * Description: Function to initialize systick timer using polling technique
**********************************************************************/
void SysTick_StartBusyWait(uint16 a_TimeInMilliSeconds)
{
    SYSTICK_CTRL_REG = ZERO_VALUE; /* Clear Control Register When init systick timer*/
    SYSTICK_CURRENT_REG = ZERO_VALUE;   /* Clear current register */
    SYSTICK_RELOAD_REG = (uint32)((a_TimeInMilliSeconds * 15999999UL) / 1000UL);  /* load needed time in load reg*/
    SYSTICK_CTRL_REG = SYSTICK_POLLING_ENABLE ;   /*enable systick  and set system clock*/
    while(BIT_IS_CLEAR(SYSTICK_CTRL_REG ,SYSTICK_FLAG_BIT_POS));     /* Wait until systick flag high*/
    SysTick_DeInit();     /* Deinit systick timer*/
}

/*********************************************************************
 * Service Name: SysTick_Handler
 * Sync/Async: Synchronous
 * Reentrancy: reentrant
 * Parameters (in): None
 * Parameters (inout): None
 * Parameters (out): None
 * Return value: None
 * Description: This is the handler of systick timer when cause interrupt
**********************************************************************/
void SysTick_Handler(void)
{
    if(g_callBackPtr != NULL_PTR)
    {
        /* Call the Call Back function in the application after the edge is detected */
        (*g_callBackPtr)(); /* another method to call the function using pointer to function g_callBackPtr(); */
    }
}

/*********************************************************************
 * Service Name: SysTick_SetCallBack
 * Sync/Async: Synchronous
 * Reentrancy: reentrant
 * Parameters (in): volatile void (*Ptr2Func) (void) - pointer to function
 * Parameters (inout): None
 * Parameters (out): None
 * Return value: None
 * Description: The function is the call back function this function call
 * a specific task when systick time out
**********************************************************************/
void SysTick_SetCallBack(volatile void (*Ptr2Func) (void))
{
    g_callBackPtr = Ptr2Func;    /* load The call back function on the global pointer */
}

/*********************************************************************
 * Service Name: SysTick_Stop
 * Sync/Async: Synchronous
 * Reentrancy: reentrant
 * Parameters (in): None
 * Parameters (inout): None
 * Parameters (out): None
 * Return value: None
 * Description: The function is used to stop systick timer (pause)
 *
**********************************************************************/
void SysTick_Stop(void)
{
    SYSTICK_CTRL_REG = SYSTICK_STOP_ENABLE;   /*Disable systick timer to stop it */
}

/*********************************************************************
 * Service Name: SysTick_Start
 * Sync/Async: Synchronous
 * Reentrancy: reentrant
 * Parameters (in): None
 * Parameters (inout): None
 * Parameters (out): None
 * Return value: None
 * Description: The function is used to start systick timer (resume)
 *
**********************************************************************/
void SysTick_Start(void)
{
    SYSTICK_CTRL_REG = SYSTICK_START_ENABLE;   /*Enable Systick timer to start count after stop*/
}

/*********************************************************************
 * Service Name: SysTick_DeInit
 * Sync/Async: Synchronous
 * Reentrancy: reentrant
 * Parameters (in): None
 * Parameters (inout): None
 * Parameters (out): None
 * Return value: None
 * Description: The function is used to Deinit systick timer
 *
**********************************************************************/
void SysTick_DeInit(void)
{
    SYSTICK_CTRL_REG = ZERO_VALUE;     /* Clear Control Register When Deinit systick timer*/
    SYSTICK_RELOAD_REG = ZERO_VALUE;    /*Clear Load register as deinit*/
    SYSTICK_CURRENT_REG = ZERO_VALUE;   /*clear current register as deinit*/
}
