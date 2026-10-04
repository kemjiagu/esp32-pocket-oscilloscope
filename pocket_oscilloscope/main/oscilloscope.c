/*
 * oscilloscope.c
 *
 *  Created on: Oct 4, 2026
 *      Author: aguke
 */


#include <stdint.h>
  
 float adc_to_voltage(uint16_t raw_adc,uint16_t R1, uint16_t R2)
 {
	float in_voltage;
	float adc_voltage;
	adc_voltage = (raw_adc / 4096.0f) * 3.3f;
	in_voltage = adc_voltage *((float)R1 + R2 )/ R1;
	
	return in_voltage;
 }
 

