#pragma once
#include "FreeRTOS.h"
#include "Adafruit_SSD1306.h"
#include "GUI.h"
#include "PushEncoder.h"
#include "Task.h"

class GUITask : public Task {
public:
  GUITask();
  virtual void run(void* data=nullptr) override;
  xQueueHandle _queue;
  Adafruit_SSD1306 display;
  GUI gui;
  PushEncoder push_encoder;
};