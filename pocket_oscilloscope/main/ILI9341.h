/*
 * ILI9341.h
 *
 *  Created on: Nov 3, 2026
 *      Author: aguke
 */

#ifndef MAIN_ILI9341_H_
#define MAIN_ILI9341_H_


#include <stdint.h>
//commands
#define SOFTWARE_RST 0x01
#define DISPLAY_OFF 0x28
#define SLEEP_OUT 0x11
#define DISPLAY_ON 0x29

//data
#define PXL_FORMT_SET 0x3a

//pin definitions
#define SPI_MOSI 23
#define SPI_MISO 19
#define SPI_SCLK 18
#define SPI_CS    5
#define SPI_DC 	 21




void ili9341_spi_init(void);
void ili9341_send_cmd(uint8_t cmd);
void ili9341_init_display(void);
void ili9341_send_data(uint8_t cmd);

#endif /* MAIN_ILI9341_H_ */
