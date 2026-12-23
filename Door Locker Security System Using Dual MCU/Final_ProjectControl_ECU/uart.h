/*
 * uart.h
 *
 *  Created on: Oct 15, 2024
 *      Author: Hamed
 */

#ifndef UART_H_
#define UART_H_
#include "std_types.h"


typedef enum
{
	DATA_5_BITS,DATA_6_BITS,DATA_7_BITS,DATA_8_BITS

}UART_BitDataType;

typedef enum
{
	DISABLE_PARITY,EVEN_PARITY = 2,ODD_PARITY

}UART_ParityType;

typedef enum
{
	ONE_BIT ,TWO_BIT

}UART_StopBitType;



typedef struct
{
	UART_BitDataType bit_data;
	UART_ParityType parity;
	UART_StopBitType stop_bit;
	uint16 baud_rate;
}UART_ConfigType;

void UART_init(const UART_ConfigType * Config_Ptr);

void UART_sendByte( const uint8 data);

uint8 UART_reciveByte(void);

void UART_sendString(const uint8 *str);

void UART_receiveString( uint8 *str);




#endif /* UART_H_ */
