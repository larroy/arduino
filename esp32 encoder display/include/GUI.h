#pragma once

#include "emenu.h"
#include "adafruit_gfx_renderer.h"
#include <vector>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

class GUI {
public:
  GUI(Adafruit_SSD1306* display) :
    ada_gfx_r(display),
    gui(&ada_gfx_r, 0, 0, 128, 32),
    label(&gui, 0, 0, 120, 50,
      static_cast<emenu::Label::fn_refresh_t>(std::bind(&GUI::label_refresh, this))
    ),
    dvalue(&gui, 60, 0, 120, 50,
       static_cast<emenu::DValue::fn_refresh_t>(std::bind(&GUI::dval_refresh, this)), 12, 2
    ),
    ivalueinput(&gui, 30, 16, 0, 0,
      nullptr,
      static_cast<emenu::IValueInput<uint16_t>::fn_set_t>(std::bind(&GUI::ival_set, this, std::placeholders::_1)), 2
    ),
    _display(display),
    fmt_buff{}
  {
    fmt_buff.resize(64);
    gui.addChild(&label);
    gui.addChild(&dvalue);
    display->setTextSize(1);
    //display->clearDisplay();
  }

  char* label_refresh() {
    static int i = 0;
    snprintf(fmt_buff.data(), fmt_buff.size(), "%d", i++);
    return fmt_buff.data();
  }

  double dval_refresh() {
    return 12.2345;
  }

  void ival_set(uint16_t x) {
    Serial.printf("ival_set(%d)\n", x);
  }

  void redraw() {
    _display->clearDisplay();
    gui.redraw();
    _display->display();
    ESP_LOGD(LOG_TAG, "display");
  }

  void handleKey(emenu::Key key) {
    gui.handleKey(key);
  }
  emenu::AdaGFXRenderer ada_gfx_r;
  emenu::GUI gui;
  emenu::Label label;
  emenu::DValue dvalue;
  emenu::IValueInput<uint16_t> ivalueinput;
  Adafruit_SSD1306* _display;
  std::vector<char> fmt_buff;
};

