#include <Arduino.h>
#include "esp_task_wdt.h"
#include "PushEncoder.h"
#include "GUITask.h"

static const char* LOG_TAG = "main";

extern bool loopTaskWDTEnabled;
extern TaskHandle_t loopTaskHandle;

GUITask gui_task;

void setup(){
  Serial.begin(115200);
  loopTaskWDTEnabled = true;
  pinMode(LED_BUILTIN, OUTPUT);
  esp_log_level_set("*", ESP_LOG_DEBUG);
  esp_log_level_set("main", ESP_LOG_DEBUG);
  esp_task_wdt_add(loopTaskHandle);
  gui_task.start();
}

void loop(){
  // Loop and read the count
  //Serial.printf("Encoder count = %lld\n", encoder.getCount());
  //display.clearDisplay();
  //display.setCursor(0,0);
  //display.printf("E: %lld\n", encoder.getCount());
  //vTaskDelay(200 / portTICK_PERIOD_MS);
  //ESP_LOGD(LOG_TAG, "loop");
  //Serial.println("loop\n");
  delay(100);
}