#include "GUITask.h"
#include "common.h"
#include "Model.h"

static const char* LOG_TAG = "GUI";

static const char spinner[] = {'-', '\\', '|', '/'};


GUITask::GUITask(Model* model):
  _model(model),
  _display(128, 32, &Wire),
  _push_encoder(),
  _spinner_i(),
  _refresh_ms(100),
  _setpoint_temp_c(model->setpoint_temp_c),
  _setpoint_updated{false}
{
  assert(_model);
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
    while (xQueueReceive(_push_encoder.encoder_q, &evt, _refresh_ms / portTICK_PERIOD_MS) == pdTRUE) {
      switch (evt) {
        case EncoderEvt::CCW: {
          _setpoint_temp_c -= 0.10;
          _setpoint_updated = true;
          break;
        }
        case EncoderEvt::PUSH:
          ESP_LOGI(LOG_TAG, "enc push");
          if (! _model->control_enabled) {
            _model->send_control_enable(_setpoint_temp_c);
            ESP_LOGI(LOG_TAG, "control enable");
          } else {
            _model->send_control_disable();
            ESP_LOGI(LOG_TAG, "control disable");
          }
          break;
        case EncoderEvt::CW: {
          _setpoint_temp_c += 0.10;
          _setpoint_updated = true;
          break;
        }
      }
    }
    if (_setpoint_updated) {
      _model->send_change_setpoint(_setpoint_temp_c);
      _setpoint_updated = false;
    }
    redraw();
  }
}


void GUITask::redraw() {
    // consume all msgs
    _display.clearDisplay();
    _display.setCursor(0, 0);
    _display.printf("T. Prob: %.02f", _model->probe_temp_c);
    _display.print("\xF8""C");
    _display.print(spinner[_spinner_i]);
    _spinner_i = (_spinner_i + 1) % ARRAY_SIZE(spinner);
    if (_model->ssr_enabled)
        _display.print("\xDB");
    else
        _display.print("\xF9");
    _display.setCursor(0, 8);
    _display.printf("Thermst: %.02f\xF8""C", _model->th_temp_c);
    _display.setCursor(0, 16);
    _display.printf("Set: %.02f\xF8""C ", _model->setpoint_temp_c);
    _display.printf("C: %.02f", _model->ssr_control);
    const int16_t powerline_len = static_cast<int16_t>(_model->ssr_control * 128);
    if (_model->in_alarm) {
      _display.setCursor(0, 24);
      _display.printf("!!!!!!!!!!!!!!!!!!");
    } else if (!_model->control_enabled) {
      _display.setCursor(0, 24);
      _display.printf("******************");
    } else
      _display.drawLine(0, 31, powerline_len, 31, 1);
    _display.display();
}