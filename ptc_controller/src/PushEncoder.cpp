#include "PushEncoder.h"
#include <iostream>
#include "Arduino.h"

static const char* TAG = "PushEncoder";


static PushEncoder* push_encoder_ptr{};

static void blink_led() {
  static bool leds = false;
  digitalWrite(LED_BUILTIN, (int)leds);
  leds = !leds;
}

static IRAM_ATTR void encPushISR() {
  ESP_LOGI(TAG, "encPUshISr");
  blink_led();
  push_encoder_ptr->pushEvt();
}

static IRAM_ATTR void enc_cb(void* data) {
  blink_led();
  PushEncoder* push_encoder = static_cast<PushEncoder*>(data);
  Serial.printf("enc_cb: %lld\n", push_encoder->esp32encoder.getCount());
  if (push_encoder->esp32encoder.getCount() > 0) {
    for (int64_t i=0; i < push_encoder->esp32encoder.getCount(); ++i)
      push_encoder->cWiseEvt();
  } else {
    for (int64_t i=0; i >= push_encoder->esp32encoder.getCount(); --i)
      push_encoder->counterCWiseEvt();
  }
  push_encoder->esp32encoder.clearCount();
}

PushEncoder::PushEncoder() :
  encoder_q_size(5),
  encoder_q(xQueueCreate(encoder_q_size, sizeof(uint8_t))),
  esp32encoder{true, enc_cb, this},
  pina{},
  pinb{},
  pinpush{}
{
  pinMode(LED_BUILTIN, OUTPUT);
}

void PushEncoder::attach(int pina, int pinb, int pinpush) {
  this->pina = pina;
  this->pinb = pinb;
  this->pinpush = pinpush;
  // Encoder A and B pins connected with 1K series resistor to pins 4 and 5, common pin to ground.
  //         |- A   --- 1K --- pin 4
  //  >=[enc]|- GND
  //         |- B   --- 1K --- pin 5
  ESP32Encoder::useInternalWeakPullResistors=UP;
  esp32encoder.attachSingleEdge(pina, pinb);
  esp32encoder.clearCount();
  esp32encoder.setFilter(1023);
  push_encoder_ptr = this;
  ESP_LOGI(TAG, "Pinpush %d", pinpush);
  pinMode(pinpush, INPUT_PULLUP);
  attachInterrupt(digitalPinToInterrupt(pinpush), encPushISR, FALLING);
}

void PushEncoder::counterCWiseEvt() {
  ESP_LOGD(TAG, "counterCWiseEvt");
  EncoderEvt evt = EncoderEvt::CCW;
  xQueueSendFromISR(encoder_q, &evt, nullptr);
}

void PushEncoder::cWiseEvt() {
  ESP_LOGD(TAG, "cWiseEvt");
  EncoderEvt evt = EncoderEvt::CW;
  xQueueSendFromISR(encoder_q, &evt, nullptr);

}

void PushEncoder::pushEvt() {
  ESP_LOGD(TAG, "pushEvt");
  EncoderEvt evt = EncoderEvt::PUSH;
  xQueueSendFromISR(encoder_q, &evt, nullptr);
}

