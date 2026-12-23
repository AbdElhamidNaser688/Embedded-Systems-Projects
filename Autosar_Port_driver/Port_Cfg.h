/*
 * Port_Cfg.h
 *
 *  Created on: Jan 28, 2025
 *      Author: Hamed
 */

#ifndef PORT_CFG_H_
#define PORT_CFG_H_

/*
 * Module Version 1.0.0
 */
#define PORT_CFG_SW_MAJOR_VERSION              (1U)
#define PORT_CFG_SW_MINOR_VERSION              (0U)
#define PORT_CFG_SW_PATCH_VERSION              (0U)

/*
 * AUTOSAR Version 4.0.3
 */
#define PORT_CFG_AR_RELEASE_MAJOR_VERSION     (4U)
#define PORT_CFG_AR_RELEASE_MINOR_VERSION     (0U)
#define PORT_CFG_AR_RELEASE_PATCH_VERSION     (3U)


/* Pre-compile option for Development Error Detect */
#define PORT_DEV_ERROR_DETECT                    (STD_ON)

/* Pre-compile option for Version Info API */
#define PORT_VERSION_INFO_API                    (STD_ON)

#define PORT_SET_PIN_DIRECTION_API               (STD_ON)

#define PORT_SET_PIN_MODE_API                    (STD_ON)

/* Number of PORTS */
#define NUMBER_OF_PORTS                          (6U)

/* Number of Pins Per Port */
#define NUMBER_OF_PINS_PER_PORT                  (8U)

/* Number of PINS */
#define PORT_CONFIGURED_PINS                     (34U)


/* Tiva-c Ports */
#define PORTA_ID                  (uint8)(0U)
#define PORTB_ID                  (uint8)(1U)
#define PORTC_ID                  (uint8)(2U)
#define PORTD_ID                  (uint8)(3U)
#define PORTE_ID                  (uint8)(4U)
#define PORTF_ID                  (uint8)(5U)

/* Tiva-c Pins */
#define PIN0_ID                   (uint8)(0U)
#define PIN1_ID                   (uint8)(1U)
#define PIN2_ID                   (uint8)(2U)
#define PIN3_ID                   (uint8)(3U)
#define PIN4_ID                   (uint8)(4U)
#define PIN5_ID                   (uint8)(5U)
#define PIN6_ID                   (uint8)(6U)
#define PIN7_ID                   (uint8)(7U)

/* Config pins */
#define PORT_A_PIN_0              (uint8)(0U)
#define PORT_A_PIN_1              (uint8)(1U)
#define PORT_A_PIN_2              (uint8)(2U)
#define PORT_A_PIN_3              (uint8)(3U)
#define PORT_A_PIN_4              (uint8)(4U)
#define PORT_A_PIN_5              (uint8)(5U)
#define PORT_A_PIN_6              (uint8)(6U)
#define PORT_A_PIN_7              (uint8)(7U)

#define PORT_B_PIN_0              (uint8)(8U)
#define PORT_B_PIN_1              (uint8)(9U)
#define PORT_B_PIN_2              (uint8)(10U)
#define PORT_B_PIN_3              (uint8)(11U)
#define PORT_B_PIN_4              (uint8)(12U)
#define PORT_B_PIN_5              (uint8)(13U)
#define PORT_B_PIN_6              (uint8)(14U)
#define PORT_B_PIN_7              (uint8)(15U)

/*
#define PORT_C_PIN_0              (uint8)(20U)
#define PORT_C_PIN_1              (uint8)(20U)
#define PORT_C_PIN_2              (uint8)(20U)         JTAG PINS
#define PORT_C_PIN_3              (uint8)(20U)
*/
#define PORT_C_PIN_4              (uint8)(20U)
#define PORT_C_PIN_5              (uint8)(21U)
#define PORT_C_PIN_6              (uint8)(22U)
#define PORT_C_PIN_7              (uint8)(23U)

#define PORT_D_PIN_0              (uint8)(24U)
#define PORT_D_PIN_1              (uint8)(25U)
#define PORT_D_PIN_2              (uint8)(26U)
#define PORT_D_PIN_3              (uint8)(27U)
#define PORT_D_PIN_4              (uint8)(28U)
#define PORT_D_PIN_5              (uint8)(29U)
#define PORT_D_PIN_6              (uint8)(30U)
#define PORT_D_PIN_7              (uint8)(31U)

#define PORT_E_PIN_0              (uint8)(32U)
#define PORT_E_PIN_1              (uint8)(33U)
#define PORT_E_PIN_2              (uint8)(34U)
#define PORT_E_PIN_3              (uint8)(35U)
#define PORT_E_PIN_4              (uint8)(36U)
#define PORT_E_PIN_5              (uint8)(37U)


#define PORT_F_PIN_0              (uint8)(38U)
#define PORT_F_PIN_1              (uint8)(39U)
#define PORT_F_PIN_2              (uint8)(40U)
#define PORT_F_PIN_3              (uint8)(41U)
#define PORT_F_PIN_4              (uint8)(42U)

/* Config of Initial directioin*/
#define PORT_A_PIN_0_INITIAL_DIRECTION     PORT_PIN_IN
#define PORT_A_PIN_1_INITIAL_DIRECTION     PORT_PIN_IN
#define PORT_A_PIN_2_INITIAL_DIRECTION     PORT_PIN_IN
#define PORT_A_PIN_3_INITIAL_DIRECTION     PORT_PIN_IN
#define PORT_A_PIN_4_INITIAL_DIRECTION     PORT_PIN_IN
#define PORT_A_PIN_5_INITIAL_DIRECTION     PORT_PIN_IN
#define PORT_A_PIN_6_INITIAL_DIRECTION     PORT_PIN_IN
#define PORT_A_PIN_7_INITIAL_DIRECTION     PORT_PIN_IN

#define PORT_B_PIN_0_INITIAL_DIRECTION     PORT_PIN_IN
#define PORT_B_PIN_1_INITIAL_DIRECTION     PORT_PIN_IN
#define PORT_B_PIN_2_INITIAL_DIRECTION     PORT_PIN_IN
#define PORT_B_PIN_3_INITIAL_DIRECTION     PORT_PIN_IN
#define PORT_B_PIN_4_INITIAL_DIRECTION     PORT_PIN_IN
#define PORT_B_PIN_5_INITIAL_DIRECTION     PORT_PIN_IN
#define PORT_B_PIN_6_INITIAL_DIRECTION     PORT_PIN_IN
#define PORT_B_PIN_7_INITIAL_DIRECTION     PORT_PIN_IN

/*
#define PORT_C_PIN_0_INITIAL_DIRECTION     PORT_PIN_IN
#define PORT_C_PIN_1_INITIAL_DIRECTION     PORT_PIN_IN     JTAG PINS
#define PORT_C_PIN_2_INITIAL_DIRECTION     PORT_PIN_IN
#define PORT_C_PIN_3_INITIAL_DIRECTION     PORT_PIN_IN
*/
#define PORT_C_PIN_4_INITIAL_DIRECTION     PORT_PIN_IN
#define PORT_C_PIN_5_INITIAL_DIRECTION     PORT_PIN_IN
#define PORT_C_PIN_6_INITIAL_DIRECTION     PORT_PIN_IN
#define PORT_C_PIN_7_INITIAL_DIRECTION     PORT_PIN_IN

#define PORT_D_PIN_0_INITIAL_DIRECTION     PORT_PIN_IN
#define PORT_D_PIN_1_INITIAL_DIRECTION     PORT_PIN_IN
#define PORT_D_PIN_2_INITIAL_DIRECTION     PORT_PIN_IN
#define PORT_D_PIN_3_INITIAL_DIRECTION     PORT_PIN_IN
#define PORT_D_PIN_4_INITIAL_DIRECTION     PORT_PIN_IN
#define PORT_D_PIN_5_INITIAL_DIRECTION     PORT_PIN_IN
#define PORT_D_PIN_6_INITIAL_DIRECTION     PORT_PIN_IN
#define PORT_D_PIN_7_INITIAL_DIRECTION     PORT_PIN_IN

#define PORT_E_PIN_0_INITIAL_DIRECTION     PORT_PIN_IN
#define PORT_E_PIN_1_INITIAL_DIRECTION     PORT_PIN_OUT   /*Output pin for led*/
#define PORT_E_PIN_2_INITIAL_DIRECTION     PORT_PIN_IN
#define PORT_E_PIN_3_INITIAL_DIRECTION     PORT_PIN_IN
#define PORT_E_PIN_4_INITIAL_DIRECTION     PORT_PIN_IN   /*Input pin for Sw*/
#define PORT_E_PIN_5_INITIAL_DIRECTION     PORT_PIN_IN

#define PORT_F_PIN_0_INITIAL_DIRECTION     PORT_PIN_IN
#define PORT_F_PIN_1_INITIAL_DIRECTION     PORT_PIN_IN
#define PORT_F_PIN_2_INITIAL_DIRECTION     PORT_PIN_IN
#define PORT_F_PIN_3_INITIAL_DIRECTION     PORT_PIN_IN
#define PORT_F_PIN_4_INITIAL_DIRECTION     PORT_PIN_IN

/*Config of initial value */
#define PORT_A_PIN_0_INITIAL_VALUE         PORT_PIN_LEVEL_LOW
#define PORT_A_PIN_1_INITIAL_VALUE         PORT_PIN_LEVEL_LOW
#define PORT_A_PIN_2_INITIAL_VALUE         PORT_PIN_LEVEL_LOW
#define PORT_A_PIN_3_INITIAL_VALUE         PORT_PIN_LEVEL_LOW
#define PORT_A_PIN_4_INITIAL_VALUE         PORT_PIN_LEVEL_LOW
#define PORT_A_PIN_5_INITIAL_VALUE         PORT_PIN_LEVEL_LOW
#define PORT_A_PIN_6_INITIAL_VALUE         PORT_PIN_LEVEL_LOW
#define PORT_A_PIN_7_INITIAL_VALUE         PORT_PIN_LEVEL_LOW

#define PORT_B_PIN_0_INITIAL_VALUE         PORT_PIN_LEVEL_LOW
#define PORT_B_PIN_1_INITIAL_VALUE         PORT_PIN_LEVEL_LOW
#define PORT_B_PIN_2_INITIAL_VALUE         PORT_PIN_LEVEL_LOW
#define PORT_B_PIN_3_INITIAL_VALUE         PORT_PIN_LEVEL_LOW
#define PORT_B_PIN_4_INITIAL_VALUE         PORT_PIN_LEVEL_LOW
#define PORT_B_PIN_5_INITIAL_VALUE         PORT_PIN_LEVEL_LOW
#define PORT_B_PIN_6_INITIAL_VALUE         PORT_PIN_LEVEL_LOW
#define PORT_B_PIN_7_INITIAL_VALUE         PORT_PIN_LEVEL_LOW

/*
#define PORT_C_PIN_0_INITIAL_VALUE         PORT_PIN_LEVEL_LOW
#define PORT_C_PIN_1_INITIAL_VALUE         PORT_PIN_LEVEL_LOW
#define PORT_C_PIN_2_INITIAL_VALUE         PORT_PIN_LEVEL_LOW    JTAG PINS
#define PORT_C_PIN_3_INITIAL_VALUE         PORT_PIN_LEVEL_LOW
*/
#define PORT_C_PIN_4_INITIAL_VALUE         PORT_PIN_LEVEL_LOW
#define PORT_C_PIN_5_INITIAL_VALUE         PORT_PIN_LEVEL_LOW
#define PORT_C_PIN_6_INITIAL_VALUE         PORT_PIN_LEVEL_LOW
#define PORT_C_PIN_7_INITIAL_VALUE         PORT_PIN_LEVEL_LOW

#define PORT_D_PIN_0_INITIAL_VALUE         PORT_PIN_LEVEL_LOW
#define PORT_D_PIN_1_INITIAL_VALUE         PORT_PIN_LEVEL_LOW
#define PORT_D_PIN_2_INITIAL_VALUE         PORT_PIN_LEVEL_LOW
#define PORT_D_PIN_3_INITIAL_VALUE         PORT_PIN_LEVEL_LOW
#define PORT_D_PIN_4_INITIAL_VALUE         PORT_PIN_LEVEL_LOW
#define PORT_D_PIN_5_INITIAL_VALUE         PORT_PIN_LEVEL_LOW
#define PORT_D_PIN_6_INITIAL_VALUE         PORT_PIN_LEVEL_LOW
#define PORT_D_PIN_7_INITIAL_VALUE         PORT_PIN_LEVEL_LOW

#define PORT_E_PIN_0_INITIAL_VALUE         PORT_PIN_LEVEL_LOW
#define PORT_E_PIN_1_INITIAL_VALUE         PORT_PIN_LEVEL_LOW
#define PORT_E_PIN_2_INITIAL_VALUE         PORT_PIN_LEVEL_LOW
#define PORT_E_PIN_3_INITIAL_VALUE         PORT_PIN_LEVEL_LOW
#define PORT_E_PIN_4_INITIAL_VALUE         PORT_PIN_LEVEL_LOW
#define PORT_E_PIN_5_INITIAL_VALUE         PORT_PIN_LEVEL_LOW

#define PORT_F_PIN_0_INITIAL_VALUE         PORT_PIN_LEVEL_LOW
#define PORT_F_PIN_1_INITIAL_VALUE         PORT_PIN_LEVEL_LOW
#define PORT_F_PIN_2_INITIAL_VALUE         PORT_PIN_LEVEL_LOW
#define PORT_F_PIN_3_INITIAL_VALUE         PORT_PIN_LEVEL_LOW
#define PORT_F_PIN_4_INITIAL_VALUE         PORT_PIN_LEVEL_LOW

/*Config of initial mode */
#define PORT_A_PIN_0_INITIAL_MODE          PORT_PIN_MODE_DIO
#define PORT_A_PIN_1_INITIAL_MODE          PORT_PIN_MODE_DIO
#define PORT_A_PIN_2_INITIAL_MODE          PORT_PIN_MODE_DIO
#define PORT_A_PIN_3_INITIAL_MODE          PORT_PIN_MODE_DIO
#define PORT_A_PIN_4_INITIAL_MODE          PORT_PIN_MODE_DIO
#define PORT_A_PIN_5_INITIAL_MODE          PORT_PIN_MODE_DIO
#define PORT_A_PIN_6_INITIAL_MODE          PORT_PIN_MODE_DIO
#define PORT_A_PIN_7_INITIAL_MODE          PORT_PIN_MODE_DIO

#define PORT_B_PIN_0_INITIAL_MODE          PORT_PIN_MODE_DIO
#define PORT_B_PIN_1_INITIAL_MODE          PORT_PIN_MODE_DIO
#define PORT_B_PIN_2_INITIAL_MODE          PORT_PIN_MODE_DIO
#define PORT_B_PIN_3_INITIAL_MODE          PORT_PIN_MODE_DIO
#define PORT_B_PIN_4_INITIAL_MODE          PORT_PIN_MODE_DIO
#define PORT_B_PIN_5_INITIAL_MODE          PORT_PIN_MODE_DIO
#define PORT_B_PIN_6_INITIAL_MODE          PORT_PIN_MODE_DIO
#define PORT_B_PIN_7_INITIAL_MODE          PORT_PIN_MODE_DIO

/*
#define PORT_C_PIN_0_INITIAL_MODE          PORT_PIN_MODE_DIO
#define PORT_C_PIN_1_INITIAL_MODE          PORT_PIN_MODE_DIO
#define PORT_C_PIN_2_INITIAL_MODE          PORT_PIN_MODE_DIO      JTAG PINS
#define PORT_C_PIN_3_INITIAL_MODE          PORT_PIN_MODE_DIO
*/
#define PORT_C_PIN_4_INITIAL_MODE          PORT_PIN_MODE_DIO
#define PORT_C_PIN_5_INITIAL_MODE          PORT_PIN_MODE_DIO
#define PORT_C_PIN_6_INITIAL_MODE          PORT_PIN_MODE_DIO
#define PORT_C_PIN_7_INITIAL_MODE          PORT_PIN_MODE_DIO

#define PORT_D_PIN_0_INITIAL_MODE          PORT_PIN_MODE_DIO
#define PORT_D_PIN_1_INITIAL_MODE          PORT_PIN_MODE_DIO
#define PORT_D_PIN_2_INITIAL_MODE          PORT_PIN_MODE_DIO
#define PORT_D_PIN_3_INITIAL_MODE          PORT_PIN_MODE_DIO
#define PORT_D_PIN_4_INITIAL_MODE          PORT_PIN_MODE_DIO
#define PORT_D_PIN_5_INITIAL_MODE          PORT_PIN_MODE_DIO
#define PORT_D_PIN_6_INITIAL_MODE          PORT_PIN_MODE_DIO
#define PORT_D_PIN_7_INITIAL_MODE          PORT_PIN_MODE_DIO

#define PORT_E_PIN_0_INITIAL_MODE          PORT_PIN_MODE_DIO
#define PORT_E_PIN_1_INITIAL_MODE          PORT_PIN_MODE_DIO
#define PORT_E_PIN_2_INITIAL_MODE          PORT_PIN_MODE_DIO
#define PORT_E_PIN_3_INITIAL_MODE          PORT_PIN_MODE_DIO
#define PORT_E_PIN_4_INITIAL_MODE          PORT_PIN_MODE_DIO
#define PORT_E_PIN_5_INITIAL_MODE          PORT_PIN_MODE_DIO

#define PORT_F_PIN_0_INITIAL_MODE          PORT_PIN_MODE_DIO
#define PORT_F_PIN_1_INITIAL_MODE          PORT_PIN_MODE_DIO
#define PORT_F_PIN_2_INITIAL_MODE          PORT_PIN_MODE_DIO
#define PORT_F_PIN_3_INITIAL_MODE          PORT_PIN_MODE_DIO
#define PORT_F_PIN_4_INITIAL_MODE          PORT_PIN_MODE_DIO

/*Config of pull Resistor */
#define PORT_A_PIN_0_PULL_RES              OFF
#define PORT_A_PIN_1_PULL_RES              OFF
#define PORT_A_PIN_2_PULL_RES              OFF
#define PORT_A_PIN_3_PULL_RES              OFF
#define PORT_A_PIN_4_PULL_RES              OFF
#define PORT_A_PIN_5_PULL_RES              OFF
#define PORT_A_PIN_6_PULL_RES              OFF
#define PORT_A_PIN_7_PULL_RES              OFF

#define PORT_B_PIN_0_PULL_RES              OFF
#define PORT_B_PIN_1_PULL_RES              OFF
#define PORT_B_PIN_2_PULL_RES              OFF
#define PORT_B_PIN_3_PULL_RES              OFF
#define PORT_B_PIN_4_PULL_RES              OFF
#define PORT_B_PIN_5_PULL_RES              OFF
#define PORT_B_PIN_6_PULL_RES              OFF
#define PORT_B_PIN_7_PULL_RES              OFF

/*
#define PORT_C_PIN_0_PULL_RES              OFF
#define PORT_C_PIN_1_PULL_RES              OFF  JTAG PINS
#define PORT_C_PIN_2_PULL_RES              OFF
#define PORT_C_PIN_3_PULL_RES              OFF
*/
#define PORT_C_PIN_4_PULL_RES              OFF
#define PORT_C_PIN_5_PULL_RES              OFF
#define PORT_C_PIN_6_PULL_RES              OFF
#define PORT_C_PIN_7_PULL_RES              OFF

#define PORT_D_PIN_0_PULL_RES              OFF
#define PORT_D_PIN_1_PULL_RES              OFF
#define PORT_D_PIN_2_PULL_RES              OFF
#define PORT_D_PIN_3_PULL_RES              OFF
#define PORT_D_PIN_4_PULL_RES              OFF
#define PORT_D_PIN_5_PULL_RES              OFF
#define PORT_D_PIN_6_PULL_RES              OFF
#define PORT_D_PIN_7_PULL_RES              OFF

#define PORT_E_PIN_0_PULL_RES              OFF
#define PORT_E_PIN_1_PULL_RES              OFF
#define PORT_E_PIN_2_PULL_RES              OFF
#define PORT_E_PIN_3_PULL_RES              OFF
#define PORT_E_PIN_4_PULL_RES              OFF
#define PORT_E_PIN_5_PULL_RES              OFF


#define PORT_F_PIN_0_PULL_RES              OFF
#define PORT_F_PIN_1_PULL_RES              OFF
#define PORT_F_PIN_2_PULL_RES              OFF
#define PORT_F_PIN_3_PULL_RES              PULL_UP   /* Pull up Resistor for Sw*/
#define PORT_F_PIN_4_PULL_RES              OFF

/* Config of direction changeable */
#define PORT_A_PIN_0_DIRECTION_CHANGEABLE   (STD_ON)
#define PORT_A_PIN_1_DIRECTION_CHANGEABLE   (STD_ON)
#define PORT_A_PIN_2_DIRECTION_CHANGEABLE   (STD_ON)
#define PORT_A_PIN_3_DIRECTION_CHANGEABLE   (STD_ON)
#define PORT_A_PIN_4_DIRECTION_CHANGEABLE   (STD_ON)
#define PORT_A_PIN_5_DIRECTION_CHANGEABLE   (STD_ON)
#define PORT_A_PIN_6_DIRECTION_CHANGEABLE   (STD_ON)
#define PORT_A_PIN_7_DIRECTION_CHANGEABLE   (STD_ON)

#define PORT_B_PIN_0_DIRECTION_CHANGEABLE   (STD_ON)
#define PORT_B_PIN_1_DIRECTION_CHANGEABLE   (STD_ON)
#define PORT_B_PIN_2_DIRECTION_CHANGEABLE   (STD_ON)
#define PORT_B_PIN_3_DIRECTION_CHANGEABLE   (STD_ON)
#define PORT_B_PIN_4_DIRECTION_CHANGEABLE   (STD_ON)
#define PORT_B_PIN_5_DIRECTION_CHANGEABLE   (STD_ON)
#define PORT_B_PIN_6_DIRECTION_CHANGEABLE   (STD_ON)
#define PORT_B_PIN_7_DIRECTION_CHANGEABLE   (STD_ON)

/*
#define PORT_C_PIN_0_DIRECTION_CHANGEABLE   (STD_ON)
#define PORT_C_PIN_1_DIRECTION_CHANGEABLE   (STD_ON)  JTAG PINS
#define PORT_C_PIN_2_DIRECTION_CHANGEABLE   (STD_ON)
#define PORT_C_PIN_3_DIRECTION_CHANGEABLE   (STD_ON)
*/
#define PORT_C_PIN_4_DIRECTION_CHANGEABLE   (STD_ON)
#define PORT_C_PIN_5_DIRECTION_CHANGEABLE   (STD_ON)
#define PORT_C_PIN_6_DIRECTION_CHANGEABLE   (STD_ON)
#define PORT_C_PIN_7_DIRECTION_CHANGEABLE   (STD_ON)

#define PORT_D_PIN_0_DIRECTION_CHANGEABLE   (STD_ON)
#define PORT_D_PIN_1_DIRECTION_CHANGEABLE   (STD_ON)
#define PORT_D_PIN_2_DIRECTION_CHANGEABLE   (STD_ON)
#define PORT_D_PIN_3_DIRECTION_CHANGEABLE   (STD_ON)
#define PORT_D_PIN_4_DIRECTION_CHANGEABLE   (STD_ON)
#define PORT_D_PIN_5_DIRECTION_CHANGEABLE   (STD_ON)
#define PORT_D_PIN_6_DIRECTION_CHANGEABLE   (STD_ON)
#define PORT_D_PIN_7_DIRECTION_CHANGEABLE   (STD_ON)

#define PORT_E_PIN_0_DIRECTION_CHANGEABLE   (STD_ON)
#define PORT_E_PIN_1_DIRECTION_CHANGEABLE   (STD_ON)
#define PORT_E_PIN_2_DIRECTION_CHANGEABLE   (STD_ON)
#define PORT_E_PIN_3_DIRECTION_CHANGEABLE   (STD_ON)
#define PORT_E_PIN_4_DIRECTION_CHANGEABLE   (STD_ON)
#define PORT_E_PIN_5_DIRECTION_CHANGEABLE   (STD_ON)

#define PORT_F_PIN_0_DIRECTION_CHANGEABLE   (STD_ON)
#define PORT_F_PIN_1_DIRECTION_CHANGEABLE   (STD_ON)
#define PORT_F_PIN_2_DIRECTION_CHANGEABLE   (STD_ON)
#define PORT_F_PIN_3_DIRECTION_CHANGEABLE   (STD_ON)
#define PORT_F_PIN_4_DIRECTION_CHANGEABLE   (STD_ON)


/* Config of mode changeable */
#define PORT_A_PIN_0_MODE_CHANGEABLE        (STD_ON)
#define PORT_A_PIN_1_MODE_CHANGEABLE        (STD_ON)
#define PORT_A_PIN_2_MODE_CHANGEABLE        (STD_ON)
#define PORT_A_PIN_3_MODE_CHANGEABLE        (STD_ON)
#define PORT_A_PIN_4_MODE_CHANGEABLE        (STD_ON)
#define PORT_A_PIN_5_MODE_CHANGEABLE        (STD_ON)
#define PORT_A_PIN_6_MODE_CHANGEABLE        (STD_ON)
#define PORT_A_PIN_7_MODE_CHANGEABLE        (STD_ON)

#define PORT_B_PIN_0_MODE_CHANGEABLE        (STD_ON)
#define PORT_B_PIN_1_MODE_CHANGEABLE        (STD_ON)
#define PORT_B_PIN_2_MODE_CHANGEABLE        (STD_ON)
#define PORT_B_PIN_3_MODE_CHANGEABLE        (STD_ON)
#define PORT_B_PIN_4_MODE_CHANGEABLE        (STD_ON)
#define PORT_B_PIN_5_MODE_CHANGEABLE        (STD_ON)
#define PORT_B_PIN_6_MODE_CHANGEABLE        (STD_ON)
#define PORT_B_PIN_7_MODE_CHANGEABLE        (STD_ON)

/*
#define PORT_C_PIN_0_MODE_CHANGEABLE        (STD_ON)
#define PORT_C_PIN_1_MODE_CHANGEABLE        (STD_ON)  JTAG PINS
#define PORT_C_PIN_2_MODE_CHANGEABLE        (STD_ON)
#define PORT_C_PIN_3_MODE_CHANGEABLE        (STD_ON)
*/
#define PORT_C_PIN_4_MODE_CHANGEABLE        (STD_ON)
#define PORT_C_PIN_5_MODE_CHANGEABLE        (STD_ON)
#define PORT_C_PIN_6_MODE_CHANGEABLE        (STD_ON)
#define PORT_C_PIN_7_MODE_CHANGEABLE        (STD_ON)

#define PORT_D_PIN_0_MODE_CHANGEABLE        (STD_ON)
#define PORT_D_PIN_1_MODE_CHANGEABLE        (STD_ON)
#define PORT_D_PIN_2_MODE_CHANGEABLE        (STD_ON)
#define PORT_D_PIN_3_MODE_CHANGEABLE        (STD_ON)
#define PORT_D_PIN_4_MODE_CHANGEABLE        (STD_ON)
#define PORT_D_PIN_5_MODE_CHANGEABLE        (STD_ON)
#define PORT_D_PIN_6_MODE_CHANGEABLE        (STD_ON)
#define PORT_D_PIN_7_MODE_CHANGEABLE        (STD_ON)

#define PORT_E_PIN_0_MODE_CHANGEABLE        (STD_ON)
#define PORT_E_PIN_1_MODE_CHANGEABLE        (STD_ON)
#define PORT_E_PIN_2_MODE_CHANGEABLE        (STD_ON)
#define PORT_E_PIN_3_MODE_CHANGEABLE        (STD_ON)
#define PORT_E_PIN_4_MODE_CHANGEABLE        (STD_ON)
#define PORT_E_PIN_5_MODE_CHANGEABLE        (STD_ON)

#define PORT_F_PIN_0_MODE_CHANGEABLE        (STD_ON)
#define PORT_F_PIN_1_MODE_CHANGEABLE        (STD_ON)
#define PORT_F_PIN_2_MODE_CHANGEABLE        (STD_ON)
#define PORT_F_PIN_3_MODE_CHANGEABLE        (STD_ON)
#define PORT_F_PIN_4_MODE_CHANGEABLE        (STD_ON)

#endif /* PORT_CFG_H_ */
