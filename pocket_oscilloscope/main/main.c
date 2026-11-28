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
	 oscillo_adc_init();
	 ili9341_spi_init();
	 ili9341_init_display();
	 ili9341_draw_fill(COLOR_BLACK, 0, 319, 0, 239);
	 ili9341_draw_grid(COLOR_WHITE);
	 
	 
	 while(1)
	 {
	 		
	 	oscillo_adc_read();
	 }
	 
}
	 
	
	
