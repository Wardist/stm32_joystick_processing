# STM32 Joystick Processing Project
This project reads joystick X and Y analog values using an STM32F407 ADC and sends them over UART. The serial data is passed through an Arduino Uno to a Processing sketch, which moves a circle on the screen.


Features
- Reads joystick X and Y axes using ADC on STM32
- Sends serial data in `X,Y` format
- Uses Arduino Uno as a serial bridge
- Displays a moving circle in Processing
- Maps joystick input to circle velocity
- Keeps the circle inside the screen bounds

  
Hardware Used
- STM32F407 board
- Joystick module
- Arduino Uno R3

STM32 to Arduino
- STM32 PA2 (USART2_TX) -> Arduino pin 10
- STM32 GND -> Arduino GND


Software Used
- STM32CubeIDE
- Arduino IDE
- Processing
  
How It Works
1. STM32 reads joystick X and Y using ADC1.
2. STM32 sends serial data as `X,Y`.
3. Arduino Uno reads the serial data on pin 10 and forwards it to the Arduino Serial Monitor / Processing.
4. Processing reads the serial input and updates the circle position.

