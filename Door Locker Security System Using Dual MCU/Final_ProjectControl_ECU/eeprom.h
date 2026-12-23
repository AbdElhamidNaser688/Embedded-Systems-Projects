/*
 * eeprom.h
 *
 *  Created on: Oct 25, 2024
 *      Author: Hamed
 */

#ifndef EEPROM_H_
#define EEPROM_H_

#include "std_types.h"

#define ERROR 0
#define SUCCESS 1



uint8 EEPROM_writeByte(uint16 addr,uint8 data);
uint8 EEPROM_readByte(uint16 addr,uint8 *data);


#endif /* EEPROM_H_ */
