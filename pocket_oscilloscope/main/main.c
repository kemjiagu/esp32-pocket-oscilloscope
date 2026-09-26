#include "esp_adc/adc_continuous.h"
#include "hal/adc_types.h"
#include <stdio.h>
#include <stdbool.h>
#include <unistd.h>
#include <esp_adc/adc_oneshot.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

void app_main(void)
{
	adc_oneshot_unit_handle_t adc_handle;
	
	adc_oneshot_unit_init_cfg_t init_config1 = 
	{
		.unit_id = ADC_UNIT_2,
		.ulp_mode = ADC_ULP_MODE_DISABLE
		
	};
	adc_oneshot_new_unit(&init_config1, &adc_handle);
	
	adc_oneshot_chan_cfg_t chan_cfg = {
	    .atten = ADC_ATTEN_DB_12,
	    .bitwidth = ADC_BITWIDTH_DEFAULT,
	};

	adc_oneshot_config_channel(adc_handle, ADC_CHANNEL_3, &chan_cfg);
	
	int adc_reading = 0;
	while(1)
	{
	adc_oneshot_read(adc_handle, ADC_CHANNEL_3, &adc_reading);
	vTaskDelay(pdMS_TO_TICKS(500));
	printf("ADC reading: %d\n\r", adc_reading);
	}
  
	
}
