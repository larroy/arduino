#pragma once
#include "FreeRTOS.h"
#include "Adafruit_SSD1306.h"
#include "PushEncoder.h"
#include "Task.h"

struct GUIMsg {
    double temp_c = -273.15;
    double th_temp_c = -273.15;
    bool ssr_enabled = 0;
    double ssr_control = 0;
};



class GUITask : public Task {
public:
  GUITask();
  virtual void run(void* data=nullptr) override;
  void redraw();
  xQueueHandle _queue;
  Adafruit_SSD1306 _display;
  PushEncoder _push_encoder;
  uint8_t _spinner_i;
  double _temp_setpoint_c;
  /**
   * @brief Measurement queue
   */
  const size_t _msg_q_sz;
  xQueueHandle _msg_q;
  const uint32_t _refresh_ms;
  GUIMsg _state;
};
