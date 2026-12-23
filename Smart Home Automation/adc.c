/*
 * adc.c
 *
 *  Created on: Oct 2, 2024
 *      Author: Hamed
 */


#include "adc.h"
#include <avr/io.h>
#include "std_types.h"
#include "common_macros.h"


void ADC_init(void)
{
	ADMUX |=(1 << REFS0) | (1 << REFS1);
	ADCSRA = (1 <<ADEN ) | (1 << ADPS0) | (1 << ADPS1) | (1 << ADPS2);


}


uint16 ADC_readChannel(uint8 channel_num)
{

	ADMUX = (ADMUX & 0xE0 ) | (channel_num & 0X07);

	SET_BIT(ADCSRA,ADSC);
	while (BIT_IS_CLEAR(ADCSRA,ADIF)){}
	SET_BIT(ADCSRA,ADIF);
	return ADC;




}
