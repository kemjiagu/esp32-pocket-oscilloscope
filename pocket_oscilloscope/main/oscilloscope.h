/*
 * oscilloscope.h
 *
 *  Created on: Oct 4, 2026
 *      Author: aguke
 */

#ifndef MAIN_OSCILLOSCOPE_H_
#define MAIN_OSCILLOSCOPE_H_
#include <stdint.h>
 
//convert raw ADC value to a voltage value
 float adc_to_voltage(uint16_t raw_adc,uint16_t R1, uint16_t R2);
 float get_volt_time(uint16_t frequency, uint32_t period_num);
 void  oscillo_adc_init(void);
 void oscillo_adc_read(void);

typedef struct
{
	uint16_t x;
	uint16_t y;
}point;

#endif /* MAIN_OSCILLOSCOPE_H_ */
