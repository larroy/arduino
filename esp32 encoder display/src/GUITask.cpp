#include "GUITask.h"

static const char* LOG_TAG = "GUI";


GUITask::GUITask():
  Task("GUI", 16000, 5),
  display(128, 32, &Wire),
  gui(&display),
  push_encoder()
{
  setCore(1);
  setPriority(0);
}

void GUITask::run(void* data) {
  push_encoder.attach(4, 5, 18);
  if (! display.begin(SSD1306_SWITCHCAPVCC, 0x3c))
  {
    while (true) {
      ESP_LOGE(LOG_TAG, "display init failed");
      delay(100);
    }
  }
  while (true) {
    EncoderEvt evt{};
    auto res = xQueueReceive(push_encoder.encoder_q, &evt, 50 / portTICK_PERIOD_MS);
    if (res) {
      switch (evt) {
        case EncoderEvt::CCW:
          gui.handleKey(emenu::Key::DOWN);
          break;
        case EncoderEvt::PUSH:
          gui.handleKey(emenu::Key::ENTER);
          break;
        case EncoderEvt::CW:
          gui.handleKey(emenu::Key::UP);
          break;
      }
    }
    gui.redraw();
    delay(50);
  }
}