# ESP32 Pocket Oscilloscope
Status: In development 

A portable digital oscilloscope using an ESP32, ESP-IDF, and an ILI9341 display with a custom SPI driver

## Hardware Prototype 
### Simulated 300 Hz sinusoidal input with 1 V amplitude
<img width="4032" height="3024" alt="Oscilloscope_Prototype" src="https://github.com/user-attachments/assets/44bd5e2b-03e7-433a-82fd-41a209a7f337" />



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
