/*
 * ILI9341.h
 *
 *  Created on: Nov 3, 2026
 *      Author: aguke
 */

#ifndef MAIN_ILI9341_H_
#define MAIN_ILI9341_H_


#include <stdint.h>
#include "oscilloscope.h"

//commands
#define SOFTWARE_RST 0x01
#define DISPLAY_OFF 0x28
#define SLEEP_OUT 0x11
#define DISPLAY_ON 0x29
#define COL_ADDR_SET 0x2A
#define ROW_ADDR_SET 0x2B
#define RAM_WRITE 	0x2C
#define MADCTL   0x36  // memory access control
#define MADCTL_LANDSCAPE 0x28 // row and column swap + BGR
#define PXL_FORMT_SET 0x3A

//pin declarations
#define SPI_MOSI 23
#define SPI_MISO 19
#define SPI_SCLK 18
#define SPI_CS    5
#define SPI_DC 	 21
#define SPI_RST	22

//color declarations
#define COLOR_RED    0xF800
#define COLOR_BLACK  0x000
#define COLOR_WHITE  0xFFFF
#define COLOR_YELLOW 0xFFE0
#define COLOR_GREEN  0x07E0
#define COLOR_GRAY   0x8410

void ili9341_spi_init(void);

void ili9341_send_cmd(uint8_t cmd);

void ili9341_init_display(void);

void ili9341_send_batch(const uint8_t* data, size_t byte_num);

void ili9341_send_data_byte(uint8_t data);

/*
@brief selects a rectangular range of pixels

@param sc start position of column
@param ec end position of column
@param sp start position of row
@param ep end position of row

*/
void ili9341_set_position(uint16_t sc, uint16_t ec, uint16_t sp, uint16_t ep);

/*
@brief fills selected region with the color of the parameter

@param color: color to fill the region with
@param sc start position of column
@param ec end position of column
@param sp start position of row
@param ep end position of row

Note: in landscape mode
X: 0-319
Y: 0-239
*/
void ili9341_draw_fill(uint16_t color, uint16_t sc, uint16_t ec, uint16_t sp, uint16_t ep);

/*
@brief draws a line on the display using Bresenham's Algorithm

@param color: color to fill the region with
@param x0 start point of x
@param x1 end point of x
@param y0 start point of y
@param y1 end point of y

Note: in landscape mode
X: 0-319
Y: 0-239
*/
void ili9341_draw_line(uint16_t color, int x0, int y0, int x1, int y1);

//draws a centered grid in the color of the argument
void ili9341_draw_grid(uint16_t color);

void ili9341_draw_waveform(const uint16_t points[320]);

void ili9341_restore_background(const uint16_t points[320]);



#endif /* MAIN_ILI9341_H_ */
