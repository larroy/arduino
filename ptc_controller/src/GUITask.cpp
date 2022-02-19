#include "GUITask.h"
#include "common.h"

static const char* LOG_TAG = "GUI";

static const char spinner[] = {'-', '\\', '|', '/'};

GUITask::GUITask():
  _display(128, 32, &Wire),
  _push_encoder(),
  _spinner_i(),
  _temp_setpoint_c(15),
  _msg_q_sz(2),
  _msg_q(xQueueCreate(_msg_q_sz, sizeof(GUIMsg))),
  _refresh_ms(50),
  _state()
{
  setCore(1);
  _display.cp437(true);
  _display.setTextSize(1);
  _display.setTextColor(WHITE);
}

void GUITask::run(void* data) {
  _push_encoder.attach(4, 5, 19);
  if (! _display.begin(SSD1306_SWITCHCAPVCC, 0x3c))
  {
    while (true) {
      ESP_LOGE(LOG_TAG, "display init failed");
      delay(100);
    }
  }
  while (true) {
    EncoderEvt evt{};
    auto res = xQueueReceive(_push_encoder.encoder_q, &evt, _refresh_ms / portTICK_PERIOD_MS);
    if (res) {
      switch (evt) {
        case EncoderEvt::CCW:
          _temp_setpoint_c -= 0.10;
          break;
        case EncoderEvt::PUSH:
          ESP_LOGI(LOG_TAG, "enc push");
          break;
        case EncoderEvt::CW:
          _temp_setpoint_c += 0.10;
          break;
      }
    }
    redraw();
  }
}


void GUITask::redraw() {
    // consume all msgs
    while (xQueueReceive(_msg_q, &_state, 0)) {}
    _display.clearDisplay();
    _display.setCursor(0, 0);
    _display.printf("T. Probe: %.02f", _state.temp_c);
    _display.print("\xF8""C ");
    _display.print(spinner[_spinner_i]);
    _spinner_i = (_spinner_i + 1) % ARRAY_SIZE(spinner);
    if (_state.ssr_enabled)
        _display.print("\xDB");
    else
        _display.print("\xF9");
    _display.setCursor(0, 8);
    _display.printf("Thermstr: %.02f\xF8""C", _state.th_temp_c);
    _display.setCursor(0, 16);
    _display.printf("Setpoint: %.02f\xF8""C", _temp_setpoint_c);
    const int16_t powerline_len = static_cast<int16_t>(_state.ssr_control * 128);
    _display.drawLine(0, 31, powerline_len, 31, 1);
    _display.display();
}