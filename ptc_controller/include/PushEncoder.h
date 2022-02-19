#pragma once
#include "freertos/FreeRTOS.h"
#include "freertos/FreeRTOSConfig.h"
#include "Task.h"
#include "ESP32Encoder.h"

enum class EncoderEvt: uint8_t {
  PUSH,
  CW,
  CCW
};

class PushEncoder {
public:
  PushEncoder();
  virtual ~PushEncoder() {}
  void attach(int pina, int pinb, int pinpush);
  void cWiseEvt();
  void counterCWiseEvt();
  void pushEvt();
  const size_t encoder_q_size;
  xQueueHandle encoder_q;
  ESP32Encoder esp32encoder;
  int pina;
  int pinb;
  int pinpush;
};