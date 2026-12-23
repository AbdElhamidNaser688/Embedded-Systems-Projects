/*
 * nvic.h
 *
 *  Created on: Dec 3, 2024
 *      Author: Hamed
 */

#ifndef NVIC_H_
#define NVIC_H_
/*******************************************************************************
 *                                Inclusions                                   *
 *******************************************************************************/
#include "std_types.h"

/*******************************************************************************
 *                           Preprocessor Definitions                          *
 *******************************************************************************/
#define MEM_FAULT_MASK                       0XFFFFFF1F
#define MEM_FAULT_PRIORITY_MASK              0x000000E0
#define MEM_FAULT_PRIORITY_BITS_POS          5

#define BUS_FAULT_MASK                       0XFFFF1FFF
#define BUS_FAULT_PRIORITY_MASK              0x0000E000
#define BUS_FAULT_PRIORITY_BITS_POS          13

#define USAGE_FAULT_MASK                     0XFF1FFFFF
#define USAGE_FAULT_PRIORITY_MASK            0x00E00000
#define USAGE_FAULT_PRIORITY_BITS_POS        21

#define SVC_MASK                             0X1FFFFFFF
#define SVC_PRIORITY_MASK                    0xE0000000
#define SVC_PRIORITY_BITS_POS                29

#define DEBUG_MONITOR_MASK                   0XFFFFFF1F
#define DEBUG_MONITOR_PRIORITY_MASK          0x000000E0
#define DEBUG_MONITOR_PRIORITY_BITS_POS      5

#define PENDSV_MASK                          0XFF1FFFFF
#define PENDSV_PRIORITY_MASK                 0x00E00000
#define PENDSV_PRIORITY_BITS_POS             21

#define SYSTICK_MASK                         0X1FFFFFFF
#define SYSTICK_PRIORITY_MASK                0xE0000000
#define SYSTICK_PRIORITY_BITS_POS            29

#define MEM_FAULT_ENABLE_MASK                0x00010000
#define BUS_FAULT_ENABLE_MASK                0x00020000
#define USAGE_FAULT_ENABLE_MASK              0x00040000


#define BIT_5_PRIORITY_MASK        0XFFFFFF1F
#define BIT_5_SET_PRIORITY_MASK    0x000000E0

#define BIT_13_PRIORITY_MASK       0XFFFF1FFF
#define BIT_13_SET_PRIORITY_MASK   0x0000E000

#define BIT_21_PRIORITY_MASK       0XFF1FFFFF
#define BIT_21_SET_PRIORITY_MASK   0x00E00000

#define BIT_29_PRIORITY_MASK       0X1FFFFFFF
#define BIT_29_SET_PRIORITY_MASK   0xE0000000

/* Enable Exceptions ... This Macro enable IRQ interrupts, Programmable Systems Exceptions and Faults by clearing the I-bit in the PRIMASK. */
#define Enable_Exceptions()    __asm(" CPSIE I ")

/* Disable Exceptions ... This Macro disable IRQ interrupts, Programmable Systems Exceptions and Faults by setting the I-bit in the PRIMASK. */
#define Disable_Exceptions()   __asm(" CPSID I ")

/* Enable Faults ... This Macro enable Faults by clearing the F-bit in the FAULTMASK */
#define Enable_Faults()        __asm(" CPSIE F ")

/* Disable Faults ... This Macro disable Faults by setting the F-bit in the FAULTMASK */
#define Disable_Faults()       __asm(" CPSID F ")

/*******************************************************************************
 *                           Data Types Declarations                           *
 *******************************************************************************/

typedef enum
{
    EXCEPTION_RESET_TYPE,
    EXCEPTION_NMI_TYPE,
    EXCEPTION_HARD_FAULT_TYPE,
    EXCEPTION_MEM_FAULT_TYPE,
    EXCEPTION_BUS_FAULT_TYPE,
    EXCEPTION_USAGE_FAULT_TYPE,
    EXCEPTION_SVC_TYPE,
    EXCEPTION_DEBUG_MONITOR_TYPE,
    EXCEPTION_PEND_SV_TYPE,
    EXCEPTION_SYSTICK_TYPE
}NVIC_ExceptionType;

typedef uint8 NVIC_IRQPriorityType;


typedef enum
{
    GPIO_PORTA_IRQ_NUM = 16,
    GPIO_PORTB_IRQ_NUM,
    GPIO_PORTC_IRQ_NUM,
    GPIO_PORTD_IRQ_NUM,
    GPIO_PORTE_IRQ_NUM,
    UART0_RX_TX_IRQ_NUM,
    UART1_RX_TX_IRQ_NUM,
    SSI0_RX_TX_IRQ_NUM,
    I2C0_MASTER_SLAVE_IRQ_NUM,
    PWM_FAULT_IRQ_NUM,
    PWM_GENERATOR_0_IRQ_NUM,
    PWM_GENERATOR_1_IRQ_NUM,
    PWM_GENERATOR_2_IRQ_NUM,
    QUADRATURE_ENCODER_0_IRQ_NUM,
    ADC_SEQUENCE_0_IRQ_NUM,
    ADC_SEQUENCE_1_IRQ_NUM,
    ADC_SEQUENCE_2_IRQ_NUM,
    ADC_SEQUENCE_3_IRQ_NUM,
    WATCHDOG_TIMER_IRQ_NUM,
    TIMER_0_SUBTIMER_A_IRQ_NUM,
    TIMER_0_SUBTIMER_B_IRQ_NUM,
    TIMER_1_SUBTIMER_A_IRQ_NUM,
    TIMER_1_SUBTIMER_B_IRQ_NUM,
    TIMER_2_SUBTIMER_A_IRQ_NUM,
    TIMER_2_SUBTIMER_B_IRQ_NUM,
    ANALOG_COMPARATOR_0_IRQ_NUM,
    ANALOG_COMPARATOR_1_IRQ_NUM,
    ANALOG_COMPARATOR_2_IRQ_NUM,
    SYSTEM_CONTROL_PLL_OSC_BO_IRQ_NUM,
    FLASH_CONTROL_IRQ_NUM,
    GPIO_PORTF_IRQ_NUM,
    GPIO_PORTG_IRQ_NUM,
    GPIO_PORTH_IRQ_NUM,
    UART2_RX_TX_IRQ_NUM,
    SSI1_RX_TX_IRQ_NUM,
    TIMER_3_SUBTIMER_A_IRQ_NUM,
    TIMER_3_SUBTIMER_B_IRQ_NUM,
    I2C1_MASTER_SLAVE_IRQ_NUM,
    QUADRATURE_ENCODER_1_IRQ_NUM,
    CAN0_IRQ_NUM,
    CAN1_IRQ_NUM,
    RESERVED_5_IRQ_NUM,
    RESERVED_6_IRQ_NUM,
    HIBERNATE_IRQ_NUM,
    USB0_IRQ_NUM,
    PWM_GENERATOR_3_IRQ_NUM,
    UDMA_SOFTWARE_TRANSFER_IRQ_NUM,
    UDMA_ERROR_IRQ_NUM,
    ADC1_SEQUENCE_0_IRQ_NUM,
    ADC1_SEQUENCE_1_IRQ_NUM,
    ADC1_SEQUENCE_2_IRQ_NUM,
    ADC1_SEQUENCE_3_IRQ_NUM,
    RESERVED_7_IRQ_NUM,
    RESERVED_8_IRQ_NUM,
    GPIO_PORTJ_IRQ_NUM,
    GPIO_PORTK_IRQ_NUM,
    GPIO_PORTL_IRQ_NUM,
    SSI2_RX_TX_IRQ_NUM,
    SSI3_RX_TX_IRQ_NUM,
    UART3_RX_TX_IRQ_NUM,
    UART4_RX_TX_IRQ_NUM,
    UART5_RX_TX_IRQ_NUM,
    UART6_RX_TX_IRQ_NUM,
    UART7_RX_TX_IRQ_NUM,
    RESERVED_9_IRQ_NUM,
    RESERVED_10_IRQ_NUM,
    RESERVED_11_IRQ_NUM,
    RESERVED_12_IRQ_NUM,
    I2C2_MASTER_SLAVE_IRQ_NUM,
    I2C3_MASTER_SLAVE_IRQ_NUM,
    TIMER_4_SUBTIMER_A_IRQ_NUM,
    TIMER_4_SUBTIMER_B_IRQ_NUM,
    RESERVED_13_IRQ_NUM,
    RESERVED_14_IRQ_NUM,
    RESERVED_15_IRQ_NUM,
    RESERVED_16_IRQ_NUM,
    RESERVED_17_IRQ_NUM,
    RESERVED_18_IRQ_NUM,
    RESERVED_19_IRQ_NUM,
    RESERVED_20_IRQ_NUM,
    RESERVED_21_IRQ_NUM,
    RESERVED_22_IRQ_NUM,
    RESERVED_23_IRQ_NUM,
    RESERVED_24_IRQ_NUM,
    RESERVED_25_IRQ_NUM,
    RESERVED_26_IRQ_NUM,
    RESERVED_27_IRQ_NUM,
    RESERVED_28_IRQ_NUM,
    RESERVED_29_IRQ_NUM,
    RESERVED_30_IRQ_NUM,
    RESERVED_31_IRQ_NUM,
    RESERVED_32_IRQ_NUM,
    RESERVED_33_IRQ_NUM,
    RESERVED_34_IRQ_NUM,
    TIMER_5_SUBTIMER_A_IRQ_NUM,
    TIMER_5_SUBTIMER_B_IRQ_NUM,
    WIDE_TIMER_0_SUBTIMER_A_IRQ_NUM,
    WIDE_TIMER_0_SUBTIMER_B_IRQ_NUM,
    WIDE_TIMER_1_SUBTIMER_A_IRQ_NUM,
    WIDE_TIMER_1_SUBTIMER_B_IRQ_NUM,
    WIDE_TIMER_2_SUBTIMER_A_IRQ_NUM,
    WIDE_TIMER_2_SUBTIMER_B_IRQ_NUM,
    WIDE_TIMER_3_SUBTIMER_A_IRQ_NUM,
    WIDE_TIMER_3_SUBTIMER_B_IRQ_NUM,
    WIDE_TIMER_4_SUBTIMER_A_IRQ_NUM,
    WIDE_TIMER_4_SUBTIMER_B_IRQ_NUM,
    WIDE_TIMER_5_SUBTIMER_A_IRQ_NUM,
    WIDE_TIMER_5_SUBTIMER_B_IRQ_NUM,
    FPU_IRQ_NUM,
    RESERVED_35_IRQ_NUM,
    RESERVED_36_IRQ_NUM,
    I2C4_MASTER_SLAVE_IRQ_NUM,
    I2C5_MASTER_SLAVE_IRQ_NUM,
    GPIO_PORTM_IRQ_NUM,
    GPIO_PORTN_IRQ_NUM,
    QUADRATURE_ENCODER_2_IRQ_NUM,
    RESERVED_37_IRQ_NUM,
    RESERVED_38_IRQ_NUM,
    GPIO_PORTP_SUMMARY_OR_P0_IRQ_NUM,
    GPIO_PORTP1_IRQ_NUM,
    GPIO_PORTP2_IRQ_NUM,
    GPIO_PORTP3_IRQ_NUM,
    GPIO_PORTP4_IRQ_NUM,
    GPIO_PORTP5_IRQ_NUM,
    GPIO_PORTP6_IRQ_NUM,
    GPIO_PORTP7_IRQ_NUM,
    GPIO_PORTQ_SUMMARY_OR_Q0_IRQ_NUM,
    GPIO_PORTQ1_IRQ_NUM,
    GPIO_PORTQ2_IRQ_NUM,
    GPIO_PORTQ3_IRQ_NUM,
    GPIO_PORTQ4_IRQ_NUM,
    GPIO_PORTQ5_IRQ_NUM,
    GPIO_PORTQ6_IRQ_NUM,
    GPIO_PORTQ7_IRQ_NUM,
    GPIO_PORTR_IRQ_NUM,
    GPIO_PORTS_IRQ_NUM,
    PWM_1_GENERATOR_0_IRQ_NUM,
    PWM_1_GENERATOR_1_IRQ_NUM,
    PWM_1_GENERATOR_2_IRQ_NUM,
    PWM_1_GENERATOR_3_IRQ_NUM,
    PWM_1_FAULT_IRQ_NUM
} NVIC_IRQType;



typedef uint8 NVIC_ExceptionPriorityType;

/************************************************************************************
 *                                 Functions Prototypes                             *
 ************************************************************************************/


void NVIC_EnableIRQ(NVIC_IRQType IRQ_Num);
void NVIC_DisableIRQ(NVIC_IRQType IRQ_Num);
void NVIC_SetPriorityIRQ(NVIC_IRQType IRQ_Num,NVIC_IRQPriorityType IRQ_Priority);
void NVIC_EnableException(NVIC_ExceptionType Exception_Num);
void NVIC_DisableException(NVIC_ExceptionType Exception_Num);
void NVIC_SetPriorityException(NVIC_ExceptionType Exception_Num, NVIC_ExceptionPriorityType Exception_Priority);

/************************************************************************************
 *                                 End of File                                      *
 ************************************************************************************/


#endif /* NVIC_H_ */
