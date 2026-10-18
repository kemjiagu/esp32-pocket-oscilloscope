/*
 * oscilloscope.c
 *
 *  Created on: Oct 4, 2026
 *      Author: aguke
 */


#include "oscilloscope.h"
#include <stdint.h>
  
 float adc_to_voltage(uint16_t raw_adc,uint16_t R1, uint16_t R2)
 {
	float in_voltage;
	float adc_voltage;
	adc_voltage = (raw_adc / 4096.0f) * 3.3f; //multiply esp32 max voltage by ADC range used
	in_voltage = adc_voltage *((float)R1 + R2 )/ R1; //undo voltage divider
	
	return in_voltage;
 }
 
 
 float get_volt_time(uint16_t frequency,uint32_t period_num)
{
	float period = 1000.0/frequency; //1000.0 for ms instead of seconds
	float time = period*period_num; // gets the time for a specific period num
	return time;
}

