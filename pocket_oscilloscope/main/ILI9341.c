/*
 * ILI9341.c
 *
 *  Created on: Nov 3, 2026
 *      Author: aguke
 */

 
 #include "driver/gpio.h"
#include "driver/spi_common.h"
 #include "driver/spi_master.h"
#include "esp_err.h"
#include "esp_log_level.h"
#include "freertos/idf_additions.h"
#include "freertos/projdefs.h"
#include "hal/spi_types.h"
 #include "ILI9341.h"
 #include "esp_log.h"
 #include "math.h"
 #include "string.h"
 
 static spi_device_handle_t ili9341_handle;

 void ili9341_spi_init(void)
 {
	gpio_reset_pin(SPI_DC);
	gpio_set_direction(SPI_DC, GPIO_MODE_OUTPUT);
	gpio_set_level(SPI_DC, 0);
	
 	spi_bus_config_t ili9341_bus_config = 
 	{
 		.mosi_io_num = SPI_MOSI,
 		.miso_io_num = SPI_MISO,
 		.sclk_io_num = SPI_SCLK,
 		.quadhd_io_num = -1,
 		.quadwp_io_num = -1
 	};
 	
 	spi_device_interface_config_t ili9341_intrfce_cnfg = 
 	{
 		.spics_io_num = SPI_CS,
 		.queue_size = 10,
 		.clock_speed_hz = 20e6,
 		.mode = 0
 	};
	
	ESP_ERROR_CHECK (spi_bus_initialize(
		SPI2_HOST,
		&ili9341_bus_config,
		SPI_DMA_CH_AUTO
	));

	
	ESP_ERROR_CHECK(spi_bus_add_device(
		SPI2_HOST,
		&ili9341_intrfce_cnfg,
		&ili9341_handle
	));
 	
 	
 }
 
 
	
	spi_transaction_t byte_transaction = 
	 	{
	 		.length = 8
	 	};
		
		
	spi_transaction_t batch_transaction = 
	{
		.length = 0
	};



		
//send an 8 bit command to the diplay		
void ili9341_send_cmd(uint8_t cmd)
{
	byte_transaction.tx_buffer = &cmd;
	gpio_set_level(SPI_DC, 0);

	ESP_ERROR_CHECK( spi_device_polling_transmit(ili9341_handle, &byte_transaction) );
	
}


//send a buffer with variable length to the display	
void ili9341_send_batch(const uint8_t* data, size_t byte_num)
{
    batch_transaction.tx_buffer = data;
	batch_transaction.length = byte_num * 8;
	batch_transaction.rxlength = 0;
	
	gpio_set_level(SPI_DC, 1);
	
	ESP_ERROR_CHECK( spi_device_polling_transmit(ili9341_handle, &batch_transaction) );
	
}

void ili9341_send_data_byte(uint8_t data)
{
	byte_transaction.tx_buffer = &data;
	gpio_set_level(SPI_DC, 1);

	ESP_ERROR_CHECK( spi_device_polling_transmit(ili9341_handle, &byte_transaction) );
}

void ili9341_init_display()
{
	gpio_set_direction(SPI_RST, GPIO_MODE_OUTPUT);
	gpio_set_level(SPI_RST, 1);  
	vTaskDelay(pdMS_TO_TICKS(10));

	gpio_set_level(SPI_RST, 0);  
	vTaskDelay(pdMS_TO_TICKS(20));

	gpio_set_level(SPI_RST, 1);  
	vTaskDelay(pdMS_TO_TICKS(120));
		
	ili9341_send_cmd(SOFTWARE_RST);
	vTaskDelay(pdMS_TO_TICKS(200));
	
 	ili9341_send_cmd(SLEEP_OUT);
	vTaskDelay(pdMS_TO_TICKS(200));
	
	ili9341_send_cmd(MADCTL);
	ili9341_send_data_byte(MADCTL_LANDSCAPE);
	vTaskDelay(pdMS_TO_TICKS(200));
	
	ili9341_send_cmd(PXL_FORMT_SET);
	ili9341_send_data_byte(0x55);//sets to 16 bit RGB
	vTaskDelay(pdMS_TO_TICKS(200));
	
	ili9341_send_cmd(DISPLAY_ON);
	vTaskDelay(pdMS_TO_TICKS(200));
	
}


void ili9341_set_position(uint16_t sc, uint16_t ec, uint16_t sp, uint16_t ep)
{
	//the display needs two 8-bit halves to select row
	uint8_t sc_top = 0, sc_bottom = 0;
	uint8_t ec_top = 0, ec_bottom = 0;
	uint8_t sp_top = 0, sp_bottom = 0;
	uint8_t ep_top = 0, ep_bottom = 0;
	
	ili9341_send_cmd(COL_ADDR_SET);
	sc_top = sc >> 8; //shifts top 8 bits to bottom
	sc_bottom = sc & 0xFF; // preserves bottom 8 bits
	
	ec_top = ec >> 8;
	ec_bottom = ec & 0xFF; 
	
	uint8_t col_buffer[4] = 
	{
		sc_top,
		sc_bottom,
		ec_top,
		ec_bottom
	};
	
	ili9341_send_batch(col_buffer,4);
	
	ili9341_send_cmd(ROW_ADDR_SET);
	sp_top = sp >> 8; //shifts top 8 bits to bottom
	sp_bottom = sp & 0xFF; // preserves bottom 8 bits
		
	ep_top = ep >> 8;
	ep_bottom = ep & 0xFF; 
		
	uint8_t row_buffer[4] = 
		{
			sp_top,
			sp_bottom,
			ep_top,
			ep_bottom
		};
		
	ili9341_send_batch(row_buffer, 4);
	
}

void ili9341_draw_fill(uint16_t color, uint16_t sc, uint16_t ec, uint16_t sp, uint16_t ep)
{	
	ili9341_set_position(sc, ec, sp, ep);
	ili9341_send_cmd(RAM_WRITE);
	
	uint16_t col_len = ec - sc + 1;
	uint16_t row_len = ep - sp + 1;
	
	uint8_t color_buffer[2] =
		{
		color >> 8,
		color & 0xFF
		};
		
	uint8_t fill_buffer[32];
	
	for(int i = 0; i < sizeof(fill_buffer); i+=2)
	{
		fill_buffer[i] = color_buffer[0];
		fill_buffer[i + 1 ] = color_buffer[1];
	}
	
	uint32_t total_pixels =  col_len * row_len;
	uint16_t pixels_per_batch = sizeof(fill_buffer) / 2;
	uint16_t full_batches = total_pixels / pixels_per_batch;
	uint32_t remainder_pixels =  total_pixels % pixels_per_batch;
	
	for(int i = 0; i < full_batches; i++)
	{
		ili9341_send_batch(fill_buffer, sizeof(fill_buffer));
	}
	
	if(remainder_pixels != 0)
	{
		ili9341_send_batch(fill_buffer, remainder_pixels * 2);
	}
	
}


void ili9341_draw_line(uint16_t color, int x0, int y0, int x1, int y1)
{
	//change in x and y
	int dx = abs(x1 - x0);
	int dy = -abs(y1 - y0);
	
	//step direction
	int sx = (x0 < x1) ? 1 : -1;
	int sy = (y0 < y1) ? 1 : -1;
	
	//error
	int err = dx + dy;
	
	while(1)
	{
		ili9341_draw_fill(color, x0, x0, y0, y0);
		
		//exit case
		if(x0 == x1 && y0 == y1)
		{ 
			break;
		}
		
		int e2 = 2 * err;
		if(e2 >= dy)
		{
			err += dy;
			x0 += sx;
		}
		
		if(e2 <=dx)
		{
			err += dx;
			y0 += sy;
		}
	}
}

void ili9341_draw_grid(uint16_t color)
{
	ili9341_draw_fill(color, 160, 160, 0, 239); // vertical 
	ili9341_draw_fill(color, 0, 319, 120, 120); // horizontal
	
	for(uint16_t i = 32; i <= 319; i+=32)
	{
		if(i == 160 )
		{
			continue;
		}
		ili9341_draw_fill(COLOR_GRAY, i, i, 0, 239);
		
	
	}
	for(uint16_t j = 30; j <= 239; j+= 30)
	{
		if(j == 120 )
		{
			continue;
		}
			ili9341_draw_fill(COLOR_GRAY, 0, 319, j, j);
			
	}
}

void ili9341_draw_waveform(const uint16_t points[320])
{
	for(int i = 0; i < 319; i++)
	{
	ili9341_draw_line(COLOR_GREEN, i, points[i], i+1, points[i+1]);
	}
		
}


void ili9341_restore_background(const uint16_t points[320])
{
	static uint16_t prev_points[320];
	for(int j = 0; j < 319; j++)
		{
			if (prev_points[j] != points[j] || prev_points[j+1] != points[j+1])
			{
				    ili9341_draw_line(COLOR_BLACK,  j, prev_points[j], j+1, prev_points[j+1]);
			}
		}
		
		memcpy(prev_points, points, sizeof(prev_points));
		
		ili9341_draw_grid(COLOR_WHITE);
		
}