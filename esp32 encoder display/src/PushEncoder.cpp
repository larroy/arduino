#include "PushEncoder.h"

static const char* TAG = "PushEncoder";


static PushEncoder* push_encoder_ptr{};

static void blink_led() {
  static bool leds = false;
  digitalWrite(LED_BUILTIN, (int)leds);
  leds = !leds;
}

static IRAM_ATTR void encPushISR() {
  ESP_LOGD(TAG, "encPushISR");
  blink_led();
  push_encoder_ptr->pushEvt();
}

static IRAM_ATTR void enc_cb(void* data) {
  ESP_LOGD(TAG, "enc_cb");
  blink_led();
  PushEncoder* push_encoder = static_cast<PushEncoder*>(data);
  if (push_encoder->esp32encoder.getCount() > 0)
    push_encoder->cWiseEvt();
  else
    push_encoder->counterCWiseEvt();
}

PushEncoder::PushEncoder() :
  encoder_q(),
  esp32encoder{true, enc_cb, this},
  pina{},
  pinb{},
  pinpush{}
{
  ESP_LOGD(LOG_TAG, "create encoder q");
  auto res = xQueueCreate(encoder_q_size, sizeof(uint8_t));
  ESP_LOGD(LOG_TAG, "created encoder q");
  if (! res) {
    ESP_LOGD(LOG_TAG, "unsuccesffulyy");
    abort();
  }
  encoder_q = res;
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
  pinMode(pinpush, INPUT_PULLUP);
  attachInterrupt(digitalPinToInterrupt(pinpush), encPushISR, FALLING);
  push_encoder_ptr = this;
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

