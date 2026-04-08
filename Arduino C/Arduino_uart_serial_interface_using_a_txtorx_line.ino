#include <SoftwareSerial.h>

SoftwareSerial stm32Serial(10, 11); // RX, TX
// We only use RX on pin 10. TX on pin 11 is unused.

void setup() {
  Serial.begin(9600);        // Arduino Serial Monitor
  stm32Serial.begin(9600);   // Must match STM32 baud rate
  Serial.println("Arduino ready");
}

void loop() {
  while (stm32Serial.available()) {
    char c = stm32Serial.read();
    Serial.write(c);
  }
}
