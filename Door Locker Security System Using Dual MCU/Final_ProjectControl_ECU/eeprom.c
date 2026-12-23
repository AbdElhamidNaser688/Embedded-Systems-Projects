/*
 * eeprom.c
 *
 *  Created on: Oct 25, 2024
 *      Author: Hamed
 */


#include "eeprom.h"
#include "twi.h"

uint8 EEPROM_writeByte(uint16 addr,uint8 data)
{
	TWI_start();

	if(TWI_getStatus() != TWI_START)
	{
		return ERROR;
	}
	TWI_writeByte((uint8)(0xA0) | ((addr & (0x700))>> 7));

	if(TWI_getStatus() != TWI_MT_SLA_W_ACK)
	{
		return ERROR;

	}
	TWI_writeByte((uint8)(addr));

	if(TWI_getStatus() != TWI_MT_DATA_ACK)
	{
		return ERROR;
	}
	TWI_writeByte(data);

	if(TWI_getStatus() != TWI_MT_DATA_ACK)
	{
		return ERROR;
	}

	TWI_stop();

	return SUCCESS;



}

uint8 EEPROM_readByte(uint16 addr,uint8 *data)
{
	uint8 i;
	TWI_start();

	if(TWI_getStatus() != TWI_START)
	{
		return ERROR;
	}
	TWI_writeByte((uint8)(0xA0) | ((addr & (0x700))>> 7));

	if(TWI_getStatus() != TWI_MT_SLA_W_ACK)
	{
		return ERROR;

	}
	TWI_writeByte((uint8)(addr));

	if(TWI_getStatus() != TWI_MT_SLA_W_ACK)
	{
		return ERROR;

	}

	TWI_start();

	if(TWI_getStatus() != TWI_REP_START)
	{
		return ERROR;
	}
	TWI_writeByte((uint8)(0xA0) | ((addr & (0x700))>> 7));

	if(TWI_getStatus() != TWI_MT_SLA_R_ACK)
	{
		return ERROR;

	}


	data[i] = TWI_readByteWithNACK();

	if(TWI_getStatus() != TWI_MR_DATA_NACK)
	{
		return ERROR;
	}





	TWI_stop();

	return SUCCESS;



}
