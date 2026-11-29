/*
 * oscilloscope.h
 *
 *  Created on: Oct 4, 2026
 *      Author: aguke
 */

#ifndef MAIN_OSCILLOSCOPE_H_
#define MAIN_OSCILLOSCOPE_H_
#include <stdint.h>

extern uint16_t oscillo_points[320];
 
//convert raw ADC value to a voltage value
 float adc_to_voltage(uint16_t raw_adc);
 float get_volt_time(uint32_t period_num);
 void  oscillo_adc_init(void);
 void oscillo_adc_read(void);
 void oscillo_set_points(float time_div_s, float volt_div);

#endif /* MAIN_OSCILLOSCOPE_H_ */
