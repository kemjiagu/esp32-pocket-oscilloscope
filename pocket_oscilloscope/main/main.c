#include "ILI9341.h"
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
#include "nvs_flash.h"
#include "wifi.h"
#include "websocket.h"

void app_main(void)
{
	 //init_nvs();
	 //wifi_init_softap();
	 //start_webserver();
	 ili9341_spi_init();
	 ili9341_init_display();
	 ili9341_draw_fill(COLOR_BLACK, 0, 319, 0, 239);
	 ili9341_draw_grid(COLOR_WHITE);
	 
	 
	 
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
	uint32_t period_num = 0;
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
  
	
	
}
