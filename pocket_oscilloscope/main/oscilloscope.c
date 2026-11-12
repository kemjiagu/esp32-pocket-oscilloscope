/*
 * oscilloscope.c
 *
 *  Created on: Oct 4, 2026
 *      Author: aguke
 */


#include "oscilloscope.h"
#include "esp_adc/adc_continuous.h"
#include <stdint.h>
static adc_continuous_handle_t adc_handle;
static uint8_t adc_data[256];
static uint32_t adc_data_size;
static uint32_t period_num = 0;

void  oscillo_adc_init(void)
{
	
		adc_continuous_handle_cfg_t adc_handle_cfg = 
		{
			.max_store_buf_size = 1024,
			.conv_frame_size = 256
		};
		adc_continuous_new_handle(&adc_handle_cfg, &adc_handle);
		
		adc_digi_pattern_config_t adc_pattern = 
			{
				.atten = ADC_ATTEN_DB_12,
				.unit = ADC_UNIT_1,
				.channel = ADC_CHANNEL_0,
				.bit_width = ADC_BITWIDTH_12
			};
			
		adc_continuous_config_t adc_config = 
		{
			.pattern_num = 1,
			.adc_pattern = &adc_pattern,
			.conv_mode =  ADC_CONV_SINGLE_UNIT_1,
			.sample_freq_hz = 40000,
		};
		adc_continuous_config(adc_handle, &adc_config);
		
		adc_continuous_start(adc_handle);
		
}

void oscillo_adc_read(void)
{
	esp_err_t read_state =
			adc_continuous_read(
			adc_handle, 
			adc_data, 
			sizeof(adc_data),
			&adc_data_size,
			50);
			
			if(read_state == ESP_OK)
			{
				uint32_t num_parsed_samples;
				adc_continuous_data_t adc_parsed_data[adc_data_size / SOC_ADC_DIGI_RESULT_BYTES];
				
				adc_continuous_parse_data(
					adc_handle, 
					adc_data,
					adc_data_size, 
					adc_parsed_data,
					 &num_parsed_samples);

				for(uint32_t i = 0; i < num_parsed_samples; i++)
				{
					if( adc_parsed_data[i].valid)
					{
						if(period_num % 4000 == 0)
						{
							float input_voltage = adc_to_voltage(adc_parsed_data[i].raw_data, 1000, 1000);
							float voltage_time = get_volt_time(40000,period_num);
							printf("Input voltage: %.2f V | Time: %.2f ms\r\n", input_voltage, voltage_time);
											
						}
					}
					period_num++;
				}	
				
			}
		
		}
	  
		
		  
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

#if 0 //TODO: finish function
static point oscillo_points[100];

void oscillo_set_points(float time_div_ms, float volt_div)
{
	static uint64_t period_num = 0;
	uint32_t size_of_array = sizeof(oscillo_points) / sizeof(oscillo_points[0]);
	
	float volt_time = get_volt_time(40000, period_num);
	float input_voltage = adc_to_voltage(uint16_t raw_adc, uint16_t R1, uint16_t R2)
	
	
	
	for(int i = 0; i < size_of_array; i++)
	{
		oscillo_points[i].x = (volt_time/time_div_ms) * 32;
		oscillo_points[i].y = 
	}
}

#endif



