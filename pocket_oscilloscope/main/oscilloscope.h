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


#endif /* MAIN_OSCILLOSCOPE_H_ */
