/*
 * uart.c
 *
 *  Created on: Oct 15, 2024
 *      Author: Hamed
 */

#include "uart.h"
#include <avr/io.h>
#include "common_macros.h"



void UART_init(const UART_ConfigType * Config_Ptr)
{

	uint16 ubrr_value = 0;
	UCSRA |=(1 << U2X);

	UCSRB = (1 << RXEN) | (1<< TXEN);

	UCSRC |= (1 << URSEL) ;
	UCSRC = (UCSRC & 0xCF) | ((Config_Ptr->parity)<<4);
	UCSRC = (UCSRC & 0xF7) | ((Config_Ptr->stop_bit) << 3);
	UCSRC = (UCSRC & 0xF9) | ((Config_Ptr->bit_data)<<1);

	ubrr_value = (uint16)(((F_CPU / (Config_Ptr->baud_rate * 8UL))) - 1);

	UBRRL = ubrr_value;
	UBRRH = (ubrr_value >> 8);




}

void UART_sendByte( const uint8 data)
{
	while(BIT_IS_CLEAR(UCSRA,UDRE)){}

	UDR = data;
}

uint8 UART_reciveByte(void)
{
	while(BIT_IS_CLEAR(UCSRA,RXC)){}

	return UDR;
}

void UART_sendString(const uint8 *str)
{
	uint8 i;

	while(str[i] != '\0')
	{
		UART_sendByte(str[i] );
		i++;

	}
}


void UART_receiveString( uint8 *str)
{
	uint8 i = 0;

	str[i] = UART_reciveByte();

	while(str[i] != '#')
	{
		i++;
		str[i] = UART_reciveByte();

	}
	str[i] = '\0';
}



