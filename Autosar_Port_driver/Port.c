 /******************************************************************************
 *
 * Module: Port
 *
 * File Name: Port.c
 *
 * Description: Source file for TM4C123GH6PM Microcontroller - Port Driver.
 *
 * Author: Mohamed Tarek
 ******************************************************************************/

#include "Port.h"
#include "tm4c123gh6pm_registers.h"
STATIC const Port_ConfigPins * Port_ConfigurationChannels = NULL_PTR;
STATIC uint8 PORT_Status = PORT_NOT_INITIALIZED;

#if (PORT_DEV_ERROR_DETECT == STD_ON)

#include "Det.h"
/* AUTOSAR Version checking between Det and Port Modules */
#if ((DET_AR_MAJOR_VERSION != PORT_AR_RELEASE_MAJOR_VERSION)\
 || (DET_AR_MINOR_VERSION != PORT_AR_RELEASE_MINOR_VERSION)\
 || (DET_AR_PATCH_VERSION != PORT_AR_RELEASE_PATCH_VERSION))
  #error "The  AR version of Det.h does not match the expected version"
#endif

#endif

/************************************************************************************
* Service Name: Port_Init
* Sync/Async: Synchronous
* Reentrancy: reentrant
* Parameters (in): ConfigPtr - Pointer to post-build configuration data
* Parameters (inout): None
* Parameters (out): None
* Return value: None
* Description: Function to Setup the pin configuration:
*              - Setup the pin as Digital GPIO pin
*              - Setup the direction of the GPIO pin
*              - Provide initial value for o/p pin
*              - Setup the internal resistor for i/p pin
************************************************************************************/
void Port_Init(const Port_ConfigType * ConfigPtr )
{
    volatile uint32 * PortGpio_Ptr = NULL_PTR; /* point to the required Port Registers base address */
    boolean error = FALSE;
    uint8 i = 0;
    uint8 j = 0;


#if (PORT_DEV_ERROR_DETECT == STD_ON)
    /* check if the input configuration pointer is not a NULL_PTR */
    if (NULL_PTR == ConfigPtr)
    {
        Det_ReportError(PORT_MODULE_ID, PORT_INSTANCE_ID, PORT_INIT_SID,
             PORT_E_PARAM_CONFIG);
    }
    else
#endif
    {
        /*
         * Set the module state to initialized and point to the PB configuration structure using a global pointer.
         * This global pointer is global to be used by other functions to read the PB configuration structures
         */
        PORT_Status       = PORT_INITIALIZED;
        Port_ConfigurationChannels = ConfigPtr->Port_Configurations; /* address of the first Channels structure --> Port_Configuration[0] */
    }
    
    
    for(i == 0 ;i < NUMBER_OF_PORTS;i++)
    {
        for(j == 0;j < NUMBER_OF_PINS_PER_PORT;j++)
        {
            switch(Port_ConfigurationChannels[i].PortID)
           {
               case  0: PortGpio_Ptr = (volatile uint32 *)GPIO_PORTA_BASE_ADDRESS; /* PORTA Base Address */
                        break;
               case  1: PortGpio_Ptr = (volatile uint32 *)GPIO_PORTB_BASE_ADDRESS; /* PORTB Base Address */
                        break;
               case  2: PortGpio_Ptr = (volatile uint32 *)GPIO_PORTC_BASE_ADDRESS; /* PORTC Base Address */
                        break;
               case  3: PortGpio_Ptr = (volatile uint32 *)GPIO_PORTD_BASE_ADDRESS; /* PORTD Base Address */
                        break;
               case  4: PortGpio_Ptr = (volatile uint32 *)GPIO_PORTE_BASE_ADDRESS; /* PORTE Base Address */
                        break;
               case  5: PortGpio_Ptr = (volatile uint32 *)GPIO_PORTF_BASE_ADDRESS; /* PORTF Base Address */
                        break;
           }

           if( ((Port_ConfigurationChannels[i].PortID == PORTD_ID) && (Port_ConfigurationChannels[j].PinID == PIN7_ID)) || ((Port_ConfigurationChannels[i].PortID == PORTF_ID) && (Port_ConfigurationChannels[j].PinID == PIN0_ID)) ) /* PD7 or PF0 */
           {
               *(volatile uint32 *)((volatile uint8 *)PortGpio_Ptr + PORT_LOCK_REG_OFFSET) = MAGIC_KEY_FOR_COMMIT_REG;                     /* Unlock the GPIOCR register */
               SET_BIT(*(volatile uint32 *)((volatile uint8 *)PortGpio_Ptr + PORT_COMMIT_REG_OFFSET) ,Port_ConfigurationChannels[j].PinID);  /* Set the corresponding bit in GPIOCR register to allow changes on this pin */
           }
           else if( (Port_ConfigurationChannels[i].PortID == PORTC_ID) && (Port_ConfigurationChannels[j].PinID <= PIN3_ID) ) /* PC0 to PC3 */
           {
               /* Do Nothing ...  this is the JTAG pins */
           }
           else
           {
               /* Do Nothing ... No need to unlock the commit register for this pin */
           }

           if(Port_ConfigurationChannels[j].direction == PORT_PIN_OUT)
           {
               SET_BIT(*(volatile uint32 *)((volatile uint8 *)PortGpio_Ptr + PORT_DIR_REG_OFFSET) , Port_ConfigurationChannels[j].PinID);               /* Set the corresponding bit in the GPIODIR register to configure it as output pin */

               if(Port_ConfigurationChannels[j].initial_value == STD_HIGH)
               {
                   SET_BIT(*(volatile uint32 *)((volatile uint8 *)PortGpio_Ptr + PORT_DATA_REG_OFFSET) ,Port_ConfigurationChannels[j].PinID);          /* Set the corresponding bit in the GPIODATA register to provide initial value 1 */
               }
               else
               {
                   CLEAR_BIT(*(volatile uint32 *)((volatile uint8 *)PortGpio_Ptr + PORT_DATA_REG_OFFSET), Port_ConfigurationChannels[j].PinID);        /* Clear the corresponding bit in the GPIODATA register to provide initial value 0 */
               }
           }
           else if(Port_ConfigurationChannels[j].direction == PORT_PIN_IN)
           {
               CLEAR_BIT(*(volatile uint32 *)((volatile uint8 *)PortGpio_Ptr + PORT_DIR_REG_OFFSET) ,Port_ConfigurationChannels[j].PinID);             /* Clear the corresponding bit in the GPIODIR register to configure it as input pin */

               if(Port_ConfigurationChannels[j].resistor == PULL_UP)
               {
                   SET_BIT(*(volatile uint32 *)((volatile uint8 *)PortGpio_Ptr + PORT_PULL_UP_REG_OFFSET) ,Port_ConfigurationChannels[j].PinID);       /* Set the corresponding bit in the GPIOPUR register to enable the internal pull up pin */
               }
               else if(Port_ConfigurationChannels[j].resistor == PULL_DOWN)
               {
                   SET_BIT(*(volatile uint32 *)((volatile uint8 *)PortGpio_Ptr + PORT_PULL_DOWN_REG_OFFSET) ,Port_ConfigurationChannels[j].PinID);     /* Set the corresponding bit in the GPIOPDR register to enable the internal pull down pin */
               }
               else
               {
                   CLEAR_BIT(*(volatile uint32 *)((volatile uint8 *)PortGpio_Ptr + PORT_PULL_UP_REG_OFFSET) ,Port_ConfigurationChannels[j].PinID);     /* Clear the corresponding bit in the GPIOPUR register to disable the internal pull up pin */
                   CLEAR_BIT(*(volatile uint32 *)((volatile uint8 *)PortGpio_Ptr + PORT_PULL_DOWN_REG_OFFSET) ,Port_ConfigurationChannels[j].PinID);   /* Clear the corresponding bit in the GPIOPDR register to disable the internal pull down pin */
               }
           }
           else
           {
               /* Do Nothing */
           }

           /* In-case there are no errors */
           if(FALSE == error)
           {
               switch(Port_ConfigurationChannels[j].mode)
               {
               case PORT_PIN_MODE_DIO: /* All Pins Can use as input or Output */
                   CLEAR_BIT(*(volatile uint32 *)((volatile uint8 *)PortGpio_Ptr + PORT_ALT_FUNC_REG_OFFSET) ,Port_ConfigurationChannels[j].PinID);             /* Disable Alternative function for this pin by clear the corresponding bit in GPIOAFSEL register */
                   CLEAR_BIT(*(volatile uint32 *)((volatile uint8 *)PortGpio_Ptr + PORT_ANALOG_MODE_SEL_REG_OFFSET) ,Port_ConfigurationChannels[j].PinID);      /* Clear the corresponding bit in the GPIOAMSEL register to disable analog functionality on this pin */
                   SET_BIT(*(volatile uint32 *)((volatile uint8 *)PortGpio_Ptr + PORT_DIGITAL_ENABLE_REG_OFFSET) ,Port_ConfigurationChannels[j].PinID);         /* Set the corresponding bit in the GPIODEN register to enable digital functionality on this pin */
                   break;
               case PORT_PIN_MODE_ADC: /*Analog Pins in Tiva_C ==> PE0 - PE1 - PE2 - PE3 - PE4 - PE5 - PD0 - PD1 - PD2 - PD3 - PB4 - PB5*/

                   if(((Port_ConfigurationChannels[i].PortID == PORTE_ID) && (Port_ConfigurationChannels[j].PinID != PIN6_ID || Port_ConfigurationChannels[j].PinID != PIN7_ID )) ||
                      ((Port_ConfigurationChannels[i].PortID == PORTD_ID) && (Port_ConfigurationChannels[j].PinID == PIN0_ID || Port_ConfigurationChannels[j].PinID == PIN1_ID  || Port_ConfigurationChannels[j].PinID == PIN3_ID)) ||
                      ((Port_ConfigurationChannels[i].PortID == PORTB_ID) && (Port_ConfigurationChannels[j].PinID == PIN4_ID || Port_ConfigurationChannels[j].PinID == PIN5_ID)))


                   {
                       CLEAR_BIT(*(volatile uint32 *)((volatile uint8 *)PortGpio_Ptr + PORT_ALT_FUNC_REG_OFFSET) ,Port_ConfigurationChannels[j].PinID);             /* Disable Alternative function for this pin by clear the corresponding bit in GPIOAFSEL register */
                       SET_BIT(*(volatile uint32 *)((volatile uint8 *)PortGpio_Ptr + PORT_ANALOG_MODE_SEL_REG_OFFSET) ,Port_ConfigurationChannels[j].PinID);      /* Clear the corresponding bit in the GPIOAMSEL register to disable analog functionality on this pin */
                       CLEAR_BIT(*(volatile uint32 *)((volatile uint8 *)PortGpio_Ptr + PORT_DIGITAL_ENABLE_REG_OFFSET) ,Port_ConfigurationChannels[j].PinID);         /* Set the corresponding bit in the GPIODEN register to enable digital functionality on this pin */
                   }
                   else
                   {
#if(PORT_DEV_ERROR_DETECT == STD_ON)
                       Det_ReportError(PORT_MODULE_ID, PORT_INSTANCE_ID, PORT_INIT_SID,
                                       PORT_E_PARAM_INVALID_MODE);
#endif
                   }
                   break;
               case PORT_PIN_MODE_UART:
                   if(((Port_ConfigurationChannels[i].PortID == PORTA_ID) && (Port_ConfigurationChannels[j].PinID == PIN0_ID || Port_ConfigurationChannels[j].PinID == PIN1_ID )) ||
                      ((Port_ConfigurationChannels[i].PortID == PORTD_ID) && (Port_ConfigurationChannels[j].PinID == PIN4_ID || Port_ConfigurationChannels[j].PinID == PIN5_ID    || Port_ConfigurationChannels[j].PinID == PIN7_ID)) ||
                      ((Port_ConfigurationChannels[i].PortID == PORTB_ID) && (Port_ConfigurationChannels[j].PinID == PIN0_ID || Port_ConfigurationChannels[j].PinID == PIN1_ID))  ||
                      ((Port_ConfigurationChannels[i].PortID == PORTE_ID) && (Port_ConfigurationChannels[j].PinID == PIN0_ID || Port_ConfigurationChannels[j].PinID == PIN1_ID    || Port_ConfigurationChannels[j].PinID == PIN4_ID  ||  Port_ConfigurationChannels[j].PinID == PIN5_ID))  ||
                      ((Port_ConfigurationChannels[i].PortID == PORTC_ID) && (Port_ConfigurationChannels[j].PinID == PIN6_ID || Port_ConfigurationChannels[j].PinID == PIN7_ID)))
                   {
                       SET_BIT(*(volatile uint32 *)((volatile uint8 *)PortGpio_Ptr + PORT_ALT_FUNC_REG_OFFSET) ,Port_ConfigurationChannels[j].PinID);             /* Disable Alternative function for this pin by clear the corresponding bit in GPIOAFSEL register */
                       *(volatile uint32 *)((volatile uint8 *)PortGpio_Ptr + PORT_CTL_REG_OFFSET) &= ~(0x0000000F << (Port_ConfigurationChannels[j].PinID * 4));     /* Clear the PMCx bits for this pin */
                       SET_BIT(*(volatile uint32 *)((volatile uint8 *)PortGpio_Ptr + PORT_DIGITAL_ENABLE_REG_OFFSET) ,Port_ConfigurationChannels[j].PinID);         /* Set the corresponding bit in the GPIODEN register to enable digital functionality on this pin */
                   }
                   else
                   {
#if(PORT_DEV_ERROR_DETECT == STD_ON)
                       Det_ReportError(PORT_MODULE_ID, PORT_INSTANCE_ID, PORT_INIT_SID,
                                       PORT_E_PARAM_INVALID_MODE);
#endif
                   }
                   break;
               case PORT_PIN_MODE_SPI:/*SPI Pins in Tiva_C ==> PA2 - PA3 - PA4 - PA5 - PB4 - PB5 - PB6 - PB7 - PD0 - PD1 - PD2 - PD3 - PC4 - PC5 - PD0 - PD1*/

                   if(((Port_ConfigurationChannels[i].PortID == PORTA_ID) && (Port_ConfigurationChannels[j].PinID == PIN2_ID || Port_ConfigurationChannels[j].PinID == PIN3_ID  || Port_ConfigurationChannels[j].PinID == PIN4_ID || Port_ConfigurationChannels[j].PinID == PIN5_ID)) ||
                      ((Port_ConfigurationChannels[i].PortID == PORTB_ID) && (Port_ConfigurationChannels[j].PinID == PIN4_ID || Port_ConfigurationChannels[j].PinID == PIN5_ID  || Port_ConfigurationChannels[j].PinID == PIN6_ID || Port_ConfigurationChannels[j].PinID == PIN7_ID)) ||
                      ((Port_ConfigurationChannels[i].PortID == PORTF_ID) && (Port_ConfigurationChannels[j].PinID == PIN0_ID || Port_ConfigurationChannels[j].PinID == PIN1_ID  || Port_ConfigurationChannels[j].PinID == PIN2_ID || Port_ConfigurationChannels[j].PinID == PIN3_ID)))

                   {
                       SET_BIT(*(volatile uint32 *)((volatile uint8 *)PortGpio_Ptr + PORT_ALT_FUNC_REG_OFFSET) ,Port_ConfigurationChannels[j].PinID);             /* Disable Alternative function for this pin by clear the corresponding bit in GPIOAFSEL register */
                       *(volatile uint32 *)((volatile uint8 *)PortGpio_Ptr + PORT_CTL_REG_OFFSET) &= ~(0x0000000F << (Port_ConfigurationChannels[j].PinID * 4));     /* Clear the PMCx bits for this pin */
                       SET_BIT(*(volatile uint32 *)((volatile uint8 *)PortGpio_Ptr + PORT_DIGITAL_ENABLE_REG_OFFSET) ,Port_ConfigurationChannels[j].PinID);         /* Set the corresponding bit in the GPIODEN register to enable digital functionality on this pin */
                   }
                   else
                   {
#if(PORT_DEV_ERROR_DETECT == STD_ON)
                       Det_ReportError(PORT_MODULE_ID, PORT_INSTANCE_ID, PORT_INIT_SID,
                                       PORT_E_PARAM_INVALID_MODE);
#endif
                   }
                   break;
               case PORT_PIN_MODE_PWM:/*PWM Pins in Tiva_C ==> PB4 - PB5 - PB6 - PB7 - PC4 - PC5 - PD0 - PD1*/
                   if(((Port_ConfigurationChannels[i].PortID == PORTB_ID) && (Port_ConfigurationChannels[j].PinID == PIN4_ID || Port_ConfigurationChannels[j].PinID == PIN5_ID  || Port_ConfigurationChannels[j].PinID == PIN6_ID || Port_ConfigurationChannels[j].PinID == PIN7_ID)) ||
                      ((Port_ConfigurationChannels[i].PortID == PORTC_ID) && (Port_ConfigurationChannels[j].PinID == PIN4_ID || Port_ConfigurationChannels[j].PinID == PIN5_ID)) ||
                      ((Port_ConfigurationChannels[i].PortID == PORTD_ID) && (Port_ConfigurationChannels[j].PinID == PIN0_ID || Port_ConfigurationChannels[j].PinID == PIN1_ID)))
                   {
                       SET_BIT(*(volatile uint32 *)((volatile uint8 *)PortGpio_Ptr + PORT_ALT_FUNC_REG_OFFSET) ,Port_ConfigurationChannels[j].PinID);             /* Disable Alternative function for this pin by clear the corresponding bit in GPIOAFSEL register */
                       *(volatile uint32 *)((volatile uint8 *)PortGpio_Ptr + PORT_CTL_REG_OFFSET) &= ~(0x0000000F << (Port_ConfigurationChannels[j].PinID * 4));     /* Clear the PMCx bits for this pin */
                   }
                   else
                   {
#if(PORT_DEV_ERROR_DETECT == STD_ON)
                       Det_ReportError(PORT_MODULE_ID, PORT_INSTANCE_ID, PORT_INIT_SID,
                                       PORT_E_PARAM_INVALID_MODE);
#endif
                   }
                   break;
               case PORT_PIN_MODE_CAN:  /*CAN Pins in Tiva_C ==> PA0 - PA1 - PB4 - PB5 - PE4 - PE5 - PF0 - PF3*/
                   if(((Port_ConfigurationChannels[i].PortID == PORTA_ID) && (Port_ConfigurationChannels[j].PinID == PIN0_ID || Port_ConfigurationChannels[j].PinID == PIN1_ID))  ||
                      ((Port_ConfigurationChannels[i].PortID == PORTB_ID) && (Port_ConfigurationChannels[j].PinID == PIN4_ID || Port_ConfigurationChannels[j].PinID == PIN5_ID))  ||
                      ((Port_ConfigurationChannels[i].PortID == PORTE_ID) && (Port_ConfigurationChannels[j].PinID == PIN4_ID || Port_ConfigurationChannels[j].PinID == PIN5_ID)))
                   {
                       SET_BIT(*(volatile uint32 *)((volatile uint8 *)PortGpio_Ptr + PORT_ALT_FUNC_REG_OFFSET) ,Port_ConfigurationChannels[j].PinID);             /* Disable Alternative function for this pin by clear the corresponding bit in GPIOAFSEL register */
                       *(volatile uint32 *)((volatile uint8 *)PortGpio_Ptr + PORT_CTL_REG_OFFSET) &= ~(0x0000000F << (Port_ConfigurationChannels[j].PinID * 4));     /* Clear the PMCx bits for this pin */
                       SET_BIT(*(volatile uint32 *)((volatile uint8 *)PortGpio_Ptr + PORT_DIGITAL_ENABLE_REG_OFFSET) ,Port_ConfigurationChannels[j].PinID);         /* Set the corresponding bit in the GPIODEN register to enable digital functionality on this pin */
                   }
                   else
                   {
#if(PORT_DEV_ERROR_DETECT == STD_ON)
                       Det_ReportError(PORT_MODULE_ID, PORT_INSTANCE_ID, PORT_INIT_SID,
                                       PORT_E_PARAM_INVALID_MODE);
#endif
                   }
                   break;

               case PORT_PIN_MODE_DIO_GPT:
                   if((Port_ConfigurationChannels[i].PortID == PORTA_ID) ||
                      (Port_ConfigurationChannels[i].PortID == PORTB_ID) ||
                      (Port_ConfigurationChannels[i].PortID == PORTA_ID) ||
                      (Port_ConfigurationChannels[i].PortID == PORTE_ID))
                   {
                       *(volatile uint32 *)((volatile uint8 *)PortGpio_Ptr + PORT_CTL_REG_OFFSET) &= ~(0x00000008 << (Port_ConfigurationChannels[j].PinID * 4));

                   }
                   else
                   {
#if(PORT_DEV_ERROR_DETECT == STD_ON)
                       Det_ReportError(PORT_MODULE_ID, PORT_INSTANCE_ID, PORT_INIT_SID,
                                       PORT_E_PARAM_INVALID_MODE);
#endif

                   }
                   break;
               case PORT_PIN_MODE_DIO_WDG:

                       /* Clear the PMCx bits for this pin */
                       *(volatile uint32 *)((volatile uint8 *)PortGpio_Ptr + PORT_CTL_REG_OFFSET) &= ~(0x0000000F << (Port_ConfigurationChannels[j].PinID * 4));

                   break;
               default:
#if(PORT_DEV_ERROR_DETECT == STD_ON)
                   Det_ReportError(PORT_MODULE_ID, PORT_INSTANCE_ID, PORT_INIT_SID,
                                   PORT_E_PARAM_INVALID_MODE);
                   error = TRUE;
#endif
                   break;
               }
           }
        }

    }


}

/************************************************************************************
 * Service Name: Port_SetPinDirection
 * Service id : 0x01
 * Sync/Async: Synchronous
 * Reentrancy: reentrant
 * Parameters (in): Pin --Port Pin ID number & Direction
 * Parameters (inout): None
 * Parameters (out): None
 * Return value: None
 * Description:Sets the port pin direction
 ************************************************************************************/
#if(PORT_SET_PIN_DIRECTION_API == STD_ON )
void Port_SetPinDirection(Port_PinType Pin,Port_PinDirectionType Direction)
{
    volatile uint32 * PortGpio_Ptr = NULL_PTR; /* point to the required Port Registers base address */
    boolean error = FALSE;
    uint8 Port = Pin/8;
    uint8 PinIndex = Pin % 8;

#if (PORT_DEV_ERROR_DETECT == STD_ON)
    /* Check if the Driver is initialized before using this function */
    if (PORT_NOT_INITIALIZED == PORT_Status)
    {
        Det_ReportError(PORT_MODULE_ID, PORT_INSTANCE_ID,
                        PORT_SET_PIN_DIRECTION_SID, PORT_E_UNINIT);
        error = TRUE;
    }
    else
    {
        /* No Action Required */
    }
#endif
    switch(Port)
   {
       case  0: PortGpio_Ptr = (volatile uint32 *)GPIO_PORTA_BASE_ADDRESS; /* PORTA Base Address */
                break;
       case  1: PortGpio_Ptr = (volatile uint32 *)GPIO_PORTB_BASE_ADDRESS; /* PORTB Base Address */
                break;
       case  2: PortGpio_Ptr = (volatile uint32 *)GPIO_PORTC_BASE_ADDRESS; /* PORTC Base Address */
                break;
       case  3: PortGpio_Ptr = (volatile uint32 *)GPIO_PORTD_BASE_ADDRESS; /* PORTD Base Address */
                break;
       case  4: PortGpio_Ptr = (volatile uint32 *)GPIO_PORTE_BASE_ADDRESS; /* PORTE Base Address */
                break;
       case  5: PortGpio_Ptr = (volatile uint32 *)GPIO_PORTF_BASE_ADDRESS; /* PORTF Base Address */
                break;
   }

    if(FALSE == error)
    {
       if(Port_ConfigurationChannels[PinIndex].changeable_direction == STD_ON)
       {
           if(Direction == PORT_PIN_OUT)
             {
                 SET_BIT(*(volatile uint32 *)((volatile uint8 *)PortGpio_Ptr + PORT_DIR_REG_OFFSET) , PinIndex);               /* Set the corresponding bit in the GPIODIR register to configure it as output pin */
             }
             else if(Direction == PORT_PIN_IN)
             {
                 CLEAR_BIT(*(volatile uint32 *)((volatile uint8 *)PortGpio_Ptr + PORT_DIR_REG_OFFSET) , PinIndex);             /* Clear the corresponding bit in the GPIODIR register to configure it as input pin */
             }
             else
             {
                 /* Do Nothing */
             }
       }
       else
       {
#if(PORT_DEV_ERROR_DETECT == STD_ON)
           Det_ReportError(PORT_MODULE_ID, PORT_INSTANCE_ID,
                           PORT_SET_PIN_DIRECTION_SID, PORT_E_DIRECTION_UNCHANGEABLE);

#endif

       }
    }

}
#endif

/************************************************************************************
* Service Name: Port_GetVersionInfo
* Service ID[hex]: 0x03
* Sync/Async: Synchronous
* Reentrancy: Reentrant
* Parameters (in): None
* Parameters (inout): None
* Parameters (out): VersionInfo - Pointer to where to store the version information of this module.
* Return value: None
* Description: Function to get the version information of this module.
************************************************************************************/
#if(PORT_VERSION_INFO_API == STD_ON)
void Port_GetVersionInfo(Std_VersionInfoType* versioninfo)
{
#if (PORT_DEV_ERROR_DETECT == STD_ON)
    /* Check if input pointer is not Null pointer */
    if(NULL_PTR == versioninfo)
    {
        /* Report to DET  */
       // Det_ReportError(PORT_MODULE_ID, PORT_INSTANCE_ID,PORT_GET_VERSION_INFO_SID, PORT_E_PARAM_POINTER);

    }
    else
#endif /* (PORT_DEV_ERROR_DETECT == STD_ON) */
    {
        /* Copy the vendor Id */
        versioninfo->vendorID = (uint16)PORT_VENDOR_ID;
        /* Copy the module Id */
        versioninfo->moduleID = (uint16)PORT_MODULE_ID;
        /* Copy Software Major Version */
        versioninfo->sw_major_version = (uint8)PORT_SW_MAJOR_VERSION;
        /* Copy Software Minor Version */
        versioninfo->sw_minor_version = (uint8)PORT_SW_MINOR_VERSION;
        /* Copy Software Patch Version */
        versioninfo->sw_patch_version = (uint8)PORT_SW_PATCH_VERSION;
    }

}

#endif


/************************************************************************************
 * Service Name: Port_SetPinMode
 * Service id : 0x04
 * Sync/Async: Synchronous
 * Reentrancy: reentrant
 * Parameters (in): Pin --Port Pin ID number  &Mode New Port Pin mode to be set on port pin.
 * Parameters (inout): None
 * Parameters (out): None
 * Return value: None
 * Description:Sets the port pin mode.
 ************************************************************************************/
#if(PORT_SET_PIN_MODE_API == STD_ON)
void Port_SetPinMode(Port_PinType Pin,Port_PinModeType Mode)
{
    volatile uint32 * PortGpio_Ptr = NULL_PTR; /* point to the required Port Registers base address */
       boolean error = FALSE;
      uint8 Port = Pin/8;
      uint8 PinIndex = Pin % 8;


#if (PORT_DEV_ERROR_DETECT == STD_ON)
    /* Check if the Driver is initialized before using this function */
    if (PORT_NOT_INITIALIZED == PORT_Status)
    {
        Det_ReportError(PORT_MODULE_ID, PORT_INSTANCE_ID,
                        PORT_SET_PIN_MODE_SID, PORT_E_UNINIT);
        error = TRUE;
    }
    else
    {
        /* No Action Required */
    }
#endif

    switch(Port)
   {
       case  0: PortGpio_Ptr = (volatile uint32 *)GPIO_PORTA_BASE_ADDRESS; /* PORTA Base Address */
                break;
       case  1: PortGpio_Ptr = (volatile uint32 *)GPIO_PORTB_BASE_ADDRESS; /* PORTB Base Address */
                break;
       case  2: PortGpio_Ptr = (volatile uint32 *)GPIO_PORTC_BASE_ADDRESS; /* PORTC Base Address */
                break;
       case  3: PortGpio_Ptr = (volatile uint32 *)GPIO_PORTD_BASE_ADDRESS; /* PORTD Base Address */
                break;
       case  4: PortGpio_Ptr = (volatile uint32 *)GPIO_PORTE_BASE_ADDRESS; /* PORTE Base Address */
                break;
       case  5: PortGpio_Ptr = (volatile uint32 *)GPIO_PORTF_BASE_ADDRESS; /* PORTF Base Address */
                break;
   }

    if(Port_ConfigurationChannels[PinIndex].changeable_mode == STD_ON)
    {
        /* In-case there are no errors */
       if(FALSE == error)
       {
           switch(Mode)
           {
           case PORT_PIN_MODE_DIO: /* All Pins Can use as input or Output */
               CLEAR_BIT(*(volatile uint32 *)((volatile uint8 *)PortGpio_Ptr + PORT_ALT_FUNC_REG_OFFSET) ,PinIndex);             /* Disable Alternative function for this pin by clear the corresponding bit in GPIOAFSEL register */
               CLEAR_BIT(*(volatile uint32 *)((volatile uint8 *)PortGpio_Ptr + PORT_ANALOG_MODE_SEL_REG_OFFSET) ,PinIndex);      /* Clear the corresponding bit in the GPIOAMSEL register to disable analog functionality on this pin */
               SET_BIT(*(volatile uint32 *)((volatile uint8 *)PortGpio_Ptr + PORT_DIGITAL_ENABLE_REG_OFFSET) ,PinIndex);         /* Set the corresponding bit in the GPIODEN register to enable digital functionality on this pin */
               break;
           case PORT_PIN_MODE_ADC: /*Analog Pins in Tiva_C ==> PE0 - PE1 - PE2 - PE3 - PE4 - PE5 - PD0 - PD1 - PD2 - PD3 - PB4 - PB5*/

               if(((Port == PORTE_ID) && (PinIndex != PIN6_ID || PinIndex != PIN7_ID )) ||
                  ((Port == PORTD_ID) && (PinIndex == PIN0_ID || PinIndex == PIN1_ID    || PinIndex == PIN3_ID)) ||
                  ((Port == PORTB_ID) && (PinIndex == PIN4_ID || PinIndex == PIN5_ID)))


               {
                   CLEAR_BIT(*(volatile uint32 *)((volatile uint8 *)PortGpio_Ptr + PORT_ALT_FUNC_REG_OFFSET) ,PinIndex);             /* Disable Alternative function for this pin by clear the corresponding bit in GPIOAFSEL register */
                   SET_BIT(*(volatile uint32 *)((volatile uint8 *)PortGpio_Ptr + PORT_ANALOG_MODE_SEL_REG_OFFSET) ,PinIndex);      /* Clear the corresponding bit in the GPIOAMSEL register to disable analog functionality on this pin */
                   CLEAR_BIT(*(volatile uint32 *)((volatile uint8 *)PortGpio_Ptr + PORT_DIGITAL_ENABLE_REG_OFFSET) ,PinIndex);         /* Set the corresponding bit in the GPIODEN register to enable digital functionality on this pin */
               }
               else
               {
#if(PORT_DEV_ERROR_DETECT == STD_ON)
                   Det_ReportError(PORT_MODULE_ID, PORT_INSTANCE_ID, PORT_INIT_SID,
                                   PORT_E_PARAM_INVALID_MODE);
#endif
               }
               break;
           case PORT_PIN_MODE_UART:
               if(((Port == PORTA_ID) && (PinIndex == PIN0_ID || PinIndex == PIN1_ID )) ||
                  ((Port == PORTD_ID) && (PinIndex == PIN4_ID || PinIndex == PIN5_ID    || PinIndex == PIN7_ID)) ||
                  ((Port == PORTB_ID) && (PinIndex == PIN0_ID || PinIndex == PIN1_ID))  ||
                  ((Port == PORTE_ID) && (PinIndex == PIN0_ID || PinIndex == PIN1_ID    || PinIndex == PIN4_ID  ||  PinIndex == PIN5_ID))  ||
                  ((Port == PORTC_ID) && (PinIndex == PIN6_ID || PinIndex == PIN7_ID)))
               {
                   SET_BIT(*(volatile uint32 *)((volatile uint8 *)PortGpio_Ptr + PORT_ALT_FUNC_REG_OFFSET) ,PinIndex);             /* Disable Alternative function for this pin by clear the corresponding bit in GPIOAFSEL register */
                   *(volatile uint32 *)((volatile uint8 *)PortGpio_Ptr + PORT_CTL_REG_OFFSET) &= ~(0x0000000F << (PinIndex * 4));     /* Clear the PMCx bits for this pin */
                   SET_BIT(*(volatile uint32 *)((volatile uint8 *)PortGpio_Ptr + PORT_DIGITAL_ENABLE_REG_OFFSET) ,PinIndex);         /* Set the corresponding bit in the GPIODEN register to enable digital functionality on this pin */
               }
               else
               {
#if(PORT_DEV_ERROR_DETECT == STD_ON)
                   Det_ReportError(PORT_MODULE_ID, PORT_INSTANCE_ID, PORT_INIT_SID,
                                   PORT_E_PARAM_INVALID_MODE);
#endif
               }
               break;
           case PORT_PIN_MODE_SPI:/*SPI Pins in Tiva_C ==> PA2 - PA3 - PA4 - PA5 - PB4 - PB5 - PB6 - PB7 - PD0 - PD1 - PD2 - PD3 - PC4 - PC5 - PD0 - PD1*/

               if(((Port == PORTA_ID) && (PinIndex == PIN2_ID || PinIndex == PIN3_ID  || PinIndex == PIN4_ID || PinIndex == PIN5_ID)) ||
                  ((Port == PORTB_ID) && (PinIndex == PIN4_ID || PinIndex == PIN5_ID  || PinIndex == PIN6_ID || PinIndex == PIN7_ID)) ||
                  ((Port == PORTF_ID) && (PinIndex == PIN0_ID || PinIndex == PIN1_ID  || PinIndex == PIN2_ID || PinIndex == PIN3_ID)))

               {
                   SET_BIT(*(volatile uint32 *)((volatile uint8 *)PortGpio_Ptr + PORT_ALT_FUNC_REG_OFFSET) ,PinIndex);             /* Disable Alternative function for this pin by clear the corresponding bit in GPIOAFSEL register */
                   *(volatile uint32 *)((volatile uint8 *)PortGpio_Ptr + PORT_CTL_REG_OFFSET) &= ~(0x0000000F << (PinIndex * 4));     /* Clear the PMCx bits for this pin */
                   SET_BIT(*(volatile uint32 *)((volatile uint8 *)PortGpio_Ptr + PORT_DIGITAL_ENABLE_REG_OFFSET) ,PinIndex);         /* Set the corresponding bit in the GPIODEN register to enable digital functionality on this pin */
               }
               else
               {
#if(PORT_DEV_ERROR_DETECT == STD_ON)
                   Det_ReportError(PORT_MODULE_ID, PORT_INSTANCE_ID, PORT_INIT_SID,
                                   PORT_E_PARAM_INVALID_MODE);
#endif
               }
               break;
           case PORT_PIN_MODE_PWM:/*PWM Pins in Tiva_C ==> PB4 - PB5 - PB6 - PB7 - PC4 - PC5 - PD0 - PD1*/
               if(((Port == PORTB_ID) && (PinIndex == PIN4_ID || PinIndex == PIN5_ID  || PinIndex == PIN6_ID || PinIndex == PIN7_ID)) ||
                  ((Port == PORTC_ID) && (PinIndex == PIN4_ID || PinIndex == PIN5_ID)) ||
                  ((Port == PORTD_ID) && (PinIndex == PIN0_ID || PinIndex == PIN1_ID)))
               {
                   SET_BIT(*(volatile uint32 *)((volatile uint8 *)PortGpio_Ptr + PORT_ALT_FUNC_REG_OFFSET) ,PinIndex);             /* Disable Alternative function for this pin by clear the corresponding bit in GPIOAFSEL register */
                   *(volatile uint32 *)((volatile uint8 *)PortGpio_Ptr + PORT_CTL_REG_OFFSET) &= ~(0x0000000F << (PinIndex * 4));     /* Clear the PMCx bits for this pin */
               }
               else
               {
#if(PORT_DEV_ERROR_DETECT == STD_ON)
                   Det_ReportError(PORT_MODULE_ID, PORT_INSTANCE_ID, PORT_INIT_SID,
                                   PORT_E_PARAM_INVALID_MODE);
#endif
               }
               break;
           case PORT_PIN_MODE_CAN:  /*CAN Pins in Tiva_C ==> PA0 - PA1 - PB4 - PB5 - PE4 - PE5 - PF0 - PF3*/
               if(((Port == PORTA_ID) && (PinIndex == PIN0_ID || PinIndex == PIN1_ID))  ||
                  ((Port == PORTB_ID) && (PinIndex == PIN4_ID || PinIndex == PIN5_ID))  ||
                  ((Port == PORTE_ID) && (PinIndex == PIN4_ID || PinIndex == PIN5_ID)))
               {
                   SET_BIT(*(volatile uint32 *)((volatile uint8 *)PortGpio_Ptr + PORT_ALT_FUNC_REG_OFFSET) ,PinIndex);             /* Disable Alternative function for this pin by clear the corresponding bit in GPIOAFSEL register */
                   *(volatile uint32 *)((volatile uint8 *)PortGpio_Ptr + PORT_CTL_REG_OFFSET) &= ~(0x0000000F << (PinIndex * 4));     /* Clear the PMCx bits for this pin */
                   SET_BIT(*(volatile uint32 *)((volatile uint8 *)PortGpio_Ptr + PORT_DIGITAL_ENABLE_REG_OFFSET) ,PinIndex);         /* Set the corresponding bit in the GPIODEN register to enable digital functionality on this pin */
               }
               else
               {
#if(PORT_DEV_ERROR_DETECT == STD_ON)
                   Det_ReportError(PORT_MODULE_ID, PORT_INSTANCE_ID, PORT_INIT_SID,
                                   PORT_E_PARAM_INVALID_MODE);
#endif
               }
               break;

           case PORT_PIN_MODE_DIO_GPT:
               if((Port == PORTA_ID) ||
                  (Port == PORTB_ID) ||
                  (Port == PORTA_ID) ||
                  (Port == PORTE_ID))
               {
                   *(volatile uint32 *)((volatile uint8 *)PortGpio_Ptr + PORT_CTL_REG_OFFSET) &= ~(0x00000008 << (PinIndex * 4));
               }
               else
               {
#if(PORT_DEV_ERROR_DETECT == STD_ON)
                   Det_ReportError(PORT_MODULE_ID, PORT_INSTANCE_ID, PORT_INIT_SID,
                                   PORT_E_PARAM_INVALID_MODE);
#endif
               }
               break;
           case PORT_PIN_MODE_DIO_WDG:

                   /* Clear the PMCx bits for this pin */
                   *(volatile uint32 *)((volatile uint8 *)PortGpio_Ptr + PORT_CTL_REG_OFFSET) &= ~(0x0000000F << (PinIndex * 4));
               break;
           default:
#if(PORT_DEV_ERROR_DETECT == STD_ON)
               Det_ReportError(PORT_MODULE_ID, PORT_INSTANCE_ID, PORT_INIT_SID,
                               PORT_E_PARAM_INVALID_MODE);
               error = TRUE;
#endif
               break;
           }
       }

    }
    else
    {
#if(PORT_DEV_ERROR_DETECT == STD_ON)
           Det_ReportError(PORT_MODULE_ID, PORT_INSTANCE_ID,
                           PORT_SET_PIN_MODE_SID, PORT_E_MODE_UNCHANGEABLE);

#endif

    }
}

#endif




