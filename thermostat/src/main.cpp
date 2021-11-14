#include <Arduino.h>

const int dac_pin = 22;

void setup() {
  // put your setup code here, to run once:
}

void loop() {
  for (size_t i=0; i<256; ++i) {
    dacWrite(dac_pin, static_cast<uint8_t>(i));
    Serial.println(i);
  }
}