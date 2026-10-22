/*
 * wifi.h
 *
 *  Created on: Oct 18, 2026
 *      Author: aguke
 */

#ifndef MAIN_WIFI_H_
#define MAIN_WIFI_H_

#include <string.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "esp_mac.h"
#include "esp_wifi.h"
#include "esp_event.h"
#include "esp_log.h"
#include "nvs_flash.h"

#include "lwip/err.h"
#include "lwip/sys.h"

void wifi_init_softap(void);
void init_nvs(void);
									


#endif /* MAIN_WIFI_H_ */
