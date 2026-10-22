/*
 * websocket.c
 *
 *  Created on: Oct 22, 2026
 *      Author: aguke
 */

 #include  "esp_http_server.h"


 esp_err_t uri_get_handler(httpd_req_t *req)
 {
	const char* msg = "Hello from ESP32";
	esp_err_t resp = httpd_resp_send(req, msg, strlen(msg));
	return resp;
 }
 void register_uri_handlers(httpd_handle_t server)
 {
     httpd_uri_t my_uri = {
         .uri       = "/my_uri",
         .method    = HTTP_GET,
         .handler   = uri_get_handler,
         .user_ctx  = NULL
     };

     httpd_register_uri_handler(server, &my_uri);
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
	         register_uri_handlers(server);
	     }
	// If server failed to start, handle will be NULL
	return server;
 }
 
 
 
