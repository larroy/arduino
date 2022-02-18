#include <Arduino.h>
#include "thermistor.h"
#include "esp_wifi.h"

static thermistor::Thermistor th0(35);

void setup() {
  Serial.begin(115200);
  esp_wifi_stop();
}

void loop() {
  const double temp = th0.celsius();
  //uint16_t val = analogRead(35);
  //Serial.println(val);
  Serial.printf("temp: %f\n", temp);
  delay(250);
}  