/*
 * websocket.h
 *
 *  Created on: Oct 22, 2026
 *      Author: aguke
 */

 #include  "esp_http_server.h"
 
#ifndef MAIN_WEBSOCKET_H_
#define MAIN_WEBSOCKET_H_

httpd_handle_t start_webserver(void);
esp_err_t uri_get_handler(httpd_req_t *req);
void register_uri_handlers(httpd_handle_t server);



#endif /* MAIN_WEBSOCKET_H_ */
