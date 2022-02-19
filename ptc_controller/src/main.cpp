#include <Arduino.h>
#include "thermistor.h"
#include "esp_wifi.h"
#include "GUITask.h"
#include "ControlTask.h"
#include "Model.h"

static const int SSR_PIN = 25;
static const int TH0_PIN = 35;

Model model;
ControlTask control_task(SSR_PIN, TH0_PIN, &model);
GUITask gui_task(&model);

void setup() {
  Serial.begin(115200);
  esp_wifi_stop();
  gui_task.start();
  control_task.start();
}

void loop() {
  delay(250);
}