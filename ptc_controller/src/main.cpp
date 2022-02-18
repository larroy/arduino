#include <Arduino.h>
#include "thermistor.h"

static thermistor::Thermistor th0(35);

void setup() {
  Serial.begin(115200);

}

void loop() {
  const double temp = th0.celsius();
  uint16_t val = analogRead(35);
  Serial.println(val);
  Serial.printf("temp: %f\n", temp);
  delay(250);
}  