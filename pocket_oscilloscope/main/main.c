#include "ILI9341.h"
#include <stdbool.h>
#include <unistd.h>
#include <esp_adc/adc_oneshot.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "freertos/task.h"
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
	 //ili9341_draw_grid(COLOR_WHITE);
	 
	 
	 while(1)
	 {	 		
	 	oscillo_adc_read();
		if (oscillo_set_points(0.001, 1.0) == true)
		{
			ili9341_draw_waveform(oscillo_points);
		}
		//TODO: remove delay after fixing watchdog starvation
		vTaskDelay(pdMS_TO_TICKS(10));
	 }
	 
}
	 
	
	
