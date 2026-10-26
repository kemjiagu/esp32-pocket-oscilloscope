/*
 * websocket.c
 *
 *  Created on: Oct 22, 2026
 *      Author: aguke
 */

 #include "esp_err.h"
#include  "esp_http_server.h"
#include "http_parser.h"
#include <stdlib.h>
#include <string.h>
#include <time.h>


 esp_err_t ws_handler(httpd_req_t *req)
 {
	const char *msg  = "Payload from ESP32";
	httpd_ws_frame_t tx_frame = {
		.payload =(uint8_t*)msg,
		.len = strlen(msg),
		.type = HTTPD_WS_TYPE_TEXT
	};
	
	return httpd_ws_send_frame(req, &tx_frame);
 }
 
 const httpd_uri_t websocket = {
	.uri = "/ws",
	.method = HTTP_GET,
	.handler = ws_handler,
	.user_ctx = NULL,
	.is_websocket = true
 };
 
 void register_uri_handlers(httpd_handle_t server, const httpd_uri_t* uri)
 {

     httpd_register_uri_handler(server, uri);
 }
 
 httpd_handle_t start_webserver(void)
 {
	//generate default config
	httpd_config_t config = HTTPD_DEFAULT_CONFIG();
	
	//empty handle to http server
	httpd_handle_t server = NULL;
	
	// Start the httpd server
	if (httpd_start(&server, &config) == ESP_OK) {
	// Register URI handlers
	         register_uri_handlers(server, &websocket);
	     }
	// If server failed to start, handle will be NULL
	return server;
 }
 
 
 
