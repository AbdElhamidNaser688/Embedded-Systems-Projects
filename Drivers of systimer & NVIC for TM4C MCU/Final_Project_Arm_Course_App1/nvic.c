/*
 * nvic.c
 *
 *  Created on: Dec 3, 2024
 *      Author: Hamed
 */
#include "nvic.h"
#include "tm4c123gh6pm_registers.h"
#include "common_macros.h"

/*********************************************************************
 * Service Name: NVIC_EnableIRQ
 * Sync/Async: Synchronous
 * Reentrancy: reentrant
 * Parameters (in): IRQ_Num - Number of the IRQ from the target vector table
 * Parameters (inout): None
 * Parameters (out): None
 * Return value: None
 * Description: Function to enable Interrupt request for specific IRQ
**********************************************************************/
void NVIC_EnableIRQ(NVIC_IRQType IRQ_Num)
{
    if(IRQ_Num <= 31)
    {
        SET_BIT(NVIC_EN0_REG,IRQ_Num);
    }
    else if((IRQ_Num >= 32) && (IRQ_Num <= 63 ))
    {
        SET_BIT(NVIC_EN1_REG,(IRQ_Num - 32));
    }
    else if((IRQ_Num >= 64) && (IRQ_Num <= 95 ))
    {
        SET_BIT(NVIC_EN2_REG,(IRQ_Num - 64));
    }
    else if((IRQ_Num >= 96) && (IRQ_Num <= 127 ))
    {
        SET_BIT(NVIC_EN3_REG,(IRQ_Num - 96));
    }
    else if((IRQ_Num >= 128) && (IRQ_Num <= 138 ))
    {
        SET_BIT(NVIC_EN4_REG,(IRQ_Num - 128));
    }
    else
    {
        /* do nothing */
    }
}

/*********************************************************************
 * Service Name: NVIC_DisableIRQ
 * Sync/Async: Synchronous
 * Reentrancy: reentrant
 * Parameters (in): IRQ_Num - Number of the IRQ from the target vector table
 * Parameters (inout): None
 * Parameters (out): None
 * Return value: None
 * Description: Function to disenable Interrupt request for specific IRQ
**********************************************************************/
void NVIC_DisableIRQ(NVIC_IRQType IRQ_Num)
{
    if(IRQ_Num <= 31)
    {
        SET_BIT(NVIC_DIS0_REG,IRQ_Num);
    }
    else if((IRQ_Num >= 32) && (IRQ_Num <= 63 ))
    {
        SET_BIT(NVIC_DIS1_REG,(IRQ_Num - 32));
    }
    else if((IRQ_Num >= 64) && (IRQ_Num <= 95 ))
    {
        SET_BIT(NVIC_DIS2_REG,(IRQ_Num - 64));
    }
    else if((IRQ_Num >= 96) && (IRQ_Num <= 127 ))
    {
        SET_BIT(NVIC_DIS3_REG,(IRQ_Num - 96));
    }
    else if((IRQ_Num >= 128) && (IRQ_Num <= 138 ))
    {
        SET_BIT(NVIC_DIS4_REG,(IRQ_Num - 128));
    }
    else
    {
        /* do nothing */
    }

}

/*********************************************************************
 * Service Name: NVIC_SetPriorityIRQ
 * Sync/Async: Synchronous
 * Reentrancy: reentrant
 * Parameters (in): IRQ_Num,IRQ_Priority - Number of the IRQ from the target vector table and the priority
 * Parameters (inout): None
 * Parameters (out): None
 * Return value: None
 * Description: Function to set priority for  specific IRQ
**********************************************************************/
void NVIC_SetPriorityIRQ(NVIC_IRQType IRQ_Num,NVIC_IRQPriorityType IRQ_Priority)
{
    uint8 index;
    uint8 bit_pos;
    uint32 *ptr = (uint32 *)0xE000E400;
    index = (IRQ_Num /4);
    bit_pos = ((IRQ_Num % 4) * 8 + 5);

    if(bit_pos == 5)
    {
        *(ptr + index) = ((*(ptr + index)) & BIT_5_PRIORITY_MASK) | (IRQ_Priority & BIT_5_SET_PRIORITY_MASK << bit_pos);
    }
    else if(bit_pos == 13)
    {
        *(ptr + index) = ((*(ptr + index)) & BIT_13_PRIORITY_MASK) | (IRQ_Priority & BIT_13_SET_PRIORITY_MASK << bit_pos);
    }
    else if(bit_pos == 21)
    {
        *(ptr + index) = ((*(ptr + index)) & BIT_21_PRIORITY_MASK) | (IRQ_Priority & BIT_21_SET_PRIORITY_MASK << bit_pos);
    }
    else if(bit_pos == 29)
    {
        *(ptr + index) = ((*(ptr + index)) & BIT_29_PRIORITY_MASK) | (IRQ_Priority & BIT_29_SET_PRIORITY_MASK << bit_pos);
    }
    else
    {
        /* do nothing */
    }
}

/*********************************************************************
 * Service Name: NVIC_EnableException
 * Sync/Async: Synchronous
 * Reentrancy: reentrant
 * Parameters (in): Exception_Num - Number of the Exception from the target vector table
 * Parameters (inout): None
 * Parameters (out): None
 * Return value: None
 * Description: Function to enable Exception request for specific Exception
**********************************************************************/
void NVIC_EnableException(NVIC_ExceptionType Exception_Num)
{
    if(Exception_Num == EXCEPTION_MEM_FAULT_TYPE)
    {
        SET_BIT(NVIC_SYSTEM_SYSHNDCTRL,Exception_Num + 13);
    }
    else if(Exception_Num == EXCEPTION_BUS_FAULT_TYPE)
    {
        SET_BIT(NVIC_SYSTEM_SYSHNDCTRL,Exception_Num + 13);
    }
    else if(Exception_Num == EXCEPTION_USAGE_FAULT_TYPE)
    {
        SET_BIT(NVIC_SYSTEM_SYSHNDCTRL,Exception_Num + 13);
    }
    else
    {
        /* do nothing */
    }
}

/*********************************************************************
 * Service Name: NVIC_DisableException
 * Sync/Async: Synchronous
 * Reentrancy: reentrant
 * Parameters (in): Exception_Num - Number of the Exception from the target vector table
 * Parameters (inout): None
 * Parameters (out): None
 * Return value: None
 * Description: Function to disenable Exception request for specific Exception
**********************************************************************/
void NVIC_DisableException(NVIC_ExceptionType Exception_Num)
{
    if(Exception_Num == EXCEPTION_MEM_FAULT_TYPE)
   {
       CLEAR_BIT(NVIC_SYSTEM_SYSHNDCTRL,Exception_Num + 13);
   }
   else if(Exception_Num == EXCEPTION_BUS_FAULT_TYPE)
   {
       CLEAR_BIT(NVIC_SYSTEM_SYSHNDCTRL,Exception_Num + 13);
   }
   else if(Exception_Num == EXCEPTION_USAGE_FAULT_TYPE)
   {
       CLEAR_BIT(NVIC_SYSTEM_SYSHNDCTRL,Exception_Num + 13);
   }
   else
   {
       /* do nothing */
   }
}

/*********************************************************************
 * Service Name: NVIC_SetPriorityException
 * Sync/Async: Synchronous
 * Reentrancy: reentrant
 * Parameters (in): Exception_Num,Exception_Priority - Number of the Exception from the target vector table and the priority
 * Parameters (inout): None
 * Parameters (out): None
 * Return value: None
 * Description: Function to set priority for  specific Exception
**********************************************************************/
void NVIC_SetPriorityException(NVIC_ExceptionType Exception_Num, NVIC_ExceptionPriorityType Exception_Priority)
{
    switch(Exception_Num)
    {
    case EXCEPTION_DEBUG_MONITOR_TYPE:
        NVIC_SYSTEM_PRI3_REG = (NVIC_SYSTEM_PRI3_REG & DEBUG_MONITOR_MASK) |  (Exception_Priority << DEBUG_MONITOR_PRIORITY_BITS_POS);
        break;
    case EXCEPTION_PEND_SV_TYPE:
        NVIC_SYSTEM_PRI3_REG = (NVIC_SYSTEM_PRI3_REG & PENDSV_MASK) | (Exception_Priority << PENDSV_PRIORITY_BITS_POS);
        break;
    case EXCEPTION_SYSTICK_TYPE:
        NVIC_SYSTEM_PRI3_REG = (NVIC_SYSTEM_PRI3_REG & SYSTICK_MASK) | (Exception_Priority  << SYSTICK_PRIORITY_BITS_POS);
        break;
    case EXCEPTION_SVC_TYPE:
        NVIC_SYSTEM_PRI2_REG = (NVIC_SYSTEM_PRI2_REG & SVC_MASK) | (Exception_Priority  << SVC_PRIORITY_BITS_POS);
        break;
    case EXCEPTION_MEM_FAULT_TYPE:
        NVIC_SYSTEM_PRI1_REG = (NVIC_SYSTEM_PRI1_REG & MEM_FAULT_MASK) | (Exception_Priority  << MEM_FAULT_PRIORITY_BITS_POS);
        break;
    case EXCEPTION_BUS_FAULT_TYPE:
        NVIC_SYSTEM_PRI1_REG = (NVIC_SYSTEM_PRI1_REG & BUS_FAULT_MASK) | (Exception_Priority  << BUS_FAULT_PRIORITY_BITS_POS);
        break;
    case EXCEPTION_USAGE_FAULT_TYPE:
        NVIC_SYSTEM_PRI1_REG = (NVIC_SYSTEM_PRI1_REG & USAGE_FAULT_MASK) | (Exception_Priority << USAGE_FAULT_PRIORITY_BITS_POS);
        break;
  }

}



