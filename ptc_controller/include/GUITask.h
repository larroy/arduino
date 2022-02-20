#pragma once
#include "FreeRTOS.h"
#include "Adafruit_SSD1306.h"
#include "PushEncoder.h"
#include "Task.h"

struct Model;

class GUITask : public Task {
public:
  GUITask(Model* model);
  virtual void run(void* data=nullptr) override;
  void redraw();

  Model* _model;
  Adafruit_SSD1306 _display;
  PushEncoder _push_encoder;
  uint8_t _spinner_i;
  const uint32_t _refresh_ms;
  float _setpoint_temp_c;
  bool _setpoint_updated;
};
