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
#include "esp_timer.h"


void app_main(void)
{
	 //init_nvs();
	 //wifi_init_softap();
	 //start_webserver();
	 oscillo_adc_init();
	 ili9341_spi_init();
	 ili9341_init_display();
	 uint64_t start = esp_timer_get_time();
	 ili9341_draw_fill(COLOR_BLACK, 0, 319, 0, 239);
	 uint64_t end = esp_timer_get_time();
	 uint64_t time_elapsed = end - start;
	// printf("Draw fill execution time: %lld us\n", time_elapsed);
	 //ili9341_draw_grid(COLOR_WHITE);
	 
	 
	 while(1)
	 {	 		
		start = esp_timer_get_time();
	 	oscillo_adc_read();
		end = esp_timer_get_time();
		time_elapsed = end - start;
		//printf("ADC read execution time: %lld us\n", time_elapsed);
		
		if (oscillo_set_points(0.001, 1.0) == true)
		{
			start = esp_timer_get_time();
			ili9341_restore_background(oscillo_points);
			end = esp_timer_get_time();
			time_elapsed = end - start;
			printf("Restore background execution time: %lld us\n", time_elapsed);
		    start = esp_timer_get_time();
			ili9341_draw_waveform(oscillo_points);
			end = esp_timer_get_time();
			time_elapsed = end - start;
			printf("Draw waveform execution time: %lld us\n", time_elapsed);
		}
		//TODO: remove delay after fixing watchdog starvation
		vTaskDelay(pdMS_TO_TICKS(10));
	 }
	 
}
	 
	
	
