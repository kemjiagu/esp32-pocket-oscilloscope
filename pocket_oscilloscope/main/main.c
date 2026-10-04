#include "esp_adc/adc_continuous.h"
#include "esp_err.h"
#include "hal/adc_types.h"
#include <stdint.h>
#include <stdio.h>
#include <stdbool.h>
#include <unistd.h>
#include <esp_adc/adc_oneshot.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "soc/soc_caps.h"
#include "oscilloscope.h"

void app_main(void)
{
	adc_continuous_handle_t adc_handle;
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
	
	
	uint8_t adc_data[256];
	uint32_t adc_data_size;
	
	adc_continuous_start(adc_handle);
	
	while(1){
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

			if(adc_parsed_data[0].valid){
			printf("Raw Adc: %lu \n\r", adc_parsed_data[0].raw_data);
			vTaskDelay(pdMS_TO_TICKS(500)); //temporary for debugging
			}
			if(adc_parsed_data[0].valid)
			{
			float input_voltage = adc_to_voltage(adc_parsed_data[0].raw_data, 1000, 1000);
			printf("Input voltage: %.2fV\n\r", input_voltage);
			}
			
			
		}
	
	}
  
	
}
