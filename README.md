# ESP32 Pocket Oscilloscope
Status: In development 

A portable digital oscilloscope using an ESP32, ESP-IDF, and an ILI9341 display with a custom SPI driver

## Implemented features
- Continuous 12-bit ADC sampling at 40kHz
- Real time waveform visualization using 320 x 240 TFT display
- Custom display driver with RGB565 graphics
- SPI transaction batching, reducing address-setting transactions by 60%

## Planned Improvements 
- Bulk pixel transfers and interrupt driven SPI to reduce overhead
- PCB design and manufacturing
- Analog signal input protection
- Live WebSocket waveform visualization using softAP   
- Dual core FreeRTOS architecture 
