#include <Arduino.h>
#include "thermistor.h"
#include "esp_wifi.h"
#include "esp_task_wdt.h"
#include "GUITask.h"
#include "ControlTask.h"
#include "Model.h"
#include "MeasTask.h"

extern bool loopTaskWDTEnabled;
extern TaskHandle_t loopTaskHandle;

static const int SSR_PIN = 27;
static const int TH0_PIN = 35;
static const int OW_PIN = 13;

Model model;
MeasTask meas_task(&model, OW_PIN, TH0_PIN);
ControlTask control_task(SSR_PIN, &model);
GUITask gui_task(&model);

void setup() {
  Serial.begin(115200);
  esp_wifi_stop();
  meas_task.start();
  gui_task.start();
  control_task.start();
  esp_log_level_set("*", ESP_LOG_DEBUG);
  esp_log_level_set("main", ESP_LOG_DEBUG);
  esp_log_level_set("MEAS", ESP_LOG_INFO);
  loopTaskWDTEnabled = true;
  esp_task_wdt_add(loopTaskHandle);
}

void loop() {
  delay(250);
}