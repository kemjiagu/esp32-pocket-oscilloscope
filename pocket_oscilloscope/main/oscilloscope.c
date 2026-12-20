/*
 * oscilloscope.c
 *
 *  Created on: Oct 4, 2026
 *      Author: aguke
 */


#include "oscilloscope.h"
#include "esp_adc/adc_continuous.h"
#include <math.h>
#include <stdint.h>

#define R1_OHMS 1000U
#define R2_OHMS 1000U
#define ADC_SAMPLE_RATE 40000U

static adc_continuous_handle_t adc_handle;
static uint8_t adc_data[256];
static uint32_t adc_data_size;
static uint32_t period_num = 0;
static uint32_t num_parsed_samples = 0;
static adc_continuous_data_t adc_parsed_data[sizeof(adc_data) / SOC_ADC_DIGI_RESULT_BYTES];

uint16_t oscillo_points[320];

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
			.sample_freq_hz = ADC_SAMPLE_RATE,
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
							float input_voltage = adc_to_voltage(adc_parsed_data[i].raw_data);
							float voltage_time = get_volt_time(period_num);
							//printf("Input voltage: %.2f V | Time: %.2f s\r\n", input_voltage, voltage_time);
											
						}
					}
					period_num++;
				}	
				
			}
		
		}
	  
		
		  
 float adc_to_voltage(uint16_t raw_adc)
 {
	float in_voltage;
	float adc_voltage;
	adc_voltage = (raw_adc / 4096.0f) * 3.3f; //multiply esp32 max voltage by ADC range used
	in_voltage = adc_voltage *((float)R1_OHMS + R2_OHMS )/ R1_OHMS; //undo voltage divider
	
	return in_voltage;
 }
 
 
 float get_volt_time(uint32_t period_num)
{
	float period = 1.0/ADC_SAMPLE_RATE; //1 for seconds
	float time = period*period_num; // gets the time for a specific period num
	return time;
}



bool oscillo_set_points(float time_div_s, float volt_div)
{
	static uint64_t period_num = 0;
	
	
	float time_window = time_div_s * 10;
	uint32_t total_sample_amount = ADC_SAMPLE_RATE * time_window;
	
	//number of pixels per division: screen width / number of horizontal divisions
	uint16_t pxl_per_div_horiz = 320/10;
	
	//number of pixels per division vertically: screen height / number of vertical divisions
	uint16_t pxl_per_div_vert = 240/8;
	
	
	static float voltage_sum = 0;
	static uint16_t sample_count = 0;
	static float average_voltage = 0;
	static uint16_t x_prev = 0;
	
	for(int i = 0; i < num_parsed_samples; i++)
	{
		if(adc_parsed_data[i].valid)
		{
		float volt_time = get_volt_time( period_num);
		//float input_voltage = adc_to_voltage(adc_parsed_data[i].raw_data);
		
		float frequency = 300.0;
		float omega = 2.0 * 3.1459 * frequency;
		float theta = omega * volt_time;
		float input_voltage = 1.0 *cosf(theta);
		
		uint16_t x = (volt_time / time_div_s) * pxl_per_div_horiz;
		
		/* when x's value is the same as it was,
		   increment, get total voltage and sample count
		   to average for downsampling
		   */	
		if(x == x_prev)
		{
			
			voltage_sum += input_voltage;
			sample_count++;
		}
		/* when x's value changes, get the average
		for that specific x value, then reset.*/
		else
		{
		average_voltage = voltage_sum / sample_count;
		uint16_t y = 120 - (average_voltage/volt_div) * pxl_per_div_vert;
		
		oscillo_points[x_prev] = y;
		
		sample_count = 0;
		voltage_sum = 0;
		
		voltage_sum = input_voltage;
		sample_count++;
		
		x_prev = x;
		}

	}
	if(period_num < total_sample_amount - 1)
	{
	period_num++;
	}
	else 
	{
		average_voltage = voltage_sum/ sample_count;
		uint16_t y = 120 - (average_voltage/volt_div) * pxl_per_div_vert;
		oscillo_points[x_prev] = y;
		
		sample_count = 0;
		period_num = 0;
		voltage_sum = 0;
		x_prev = 0;
		
		return true;
	}
  }
return false;
}




