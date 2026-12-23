/*
 * twi.c
 *
 *  Created on: Oct 25, 2024
 *      Author: Hamed
 */

#include "twi.h"
#include <avr/io.h>
#include "common_macros.h"



void TWI_init(const TWI_ConfigType * Config_Ptr)
{
	TWBR = (TWBR & 0X00) | (Config_Ptr->bit_rate);
	TWSR = 0X00;

	TWAR = ((Config_Ptr->address) << 1);   // my address is 0x01
	TWCR = (1 << TWEN);


}

void TWI_start(void)
{
	TWCR = (1 << TWINT) | (1 << TWSTA) | (1 << TWEN);  // Clear TWINT Flag , Send Start Bit ,Enable TWI

	while(BIT_IS_CLEAR(TWCR,TWINT)){}   //  Wait until Start Bit Is Sent

}

void TWI_stop(void)
{
	TWCR = (1 << TWINT) | (1 << TWSTO) | (1 << TWEN); // Clear TWINT flag , send stop Bit, Enable TWI
}

void TWI_writeByte(uint8 data)
{
	TWDR = data;

	TWCR = (1 << TWINT) | (1 << TWEN);

	while(BIT_IS_CLEAR(TWCR,TWINT));

}


uint8 TWI_readByteWithACK(void)
{
	TWCR = (1 << TWINT) | (1 << TWEA) | (1 << TWEN);  // Clear TWINT Flag , Enable Ack , Enable TWI Module


	while(BIT_IS_CLEAR(TWCR,TWINT));  // Wait Until Flag Is Set

	return TWDR;  // Return Data

}

uint8 TWI_readByteWithNACK(void)
{
	TWCR = (1 << TWINT) | (1 << TWEN);  // Clear TWINT Flag  , Enable TWI Module


	while(BIT_IS_CLEAR(TWCR,TWINT));  // Wait Until Flag Is Set

	return TWDR;  // Return Data

}

uint8 TWI_getStatus(void)
{
	uint8 status ;

	status = (TWSR & 0XF8);  // get the last five bits in the TWSR

	return status;
}

