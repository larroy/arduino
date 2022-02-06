#include <Arduino.h>
#include <ESP32Encoder.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include "esp_task_wdt.h"
#include "emenu.h"
#include "adafruit_gfx_renderer.h"


#define ENC_PUSH_PIN 18

class DisplayGUI {
public:
  DisplayGUI(Adafruit_SSD1306* display) :
    ada_gfx_r(display),
    gui(&ada_gfx_r, 0, 0, 128, 32),
    label(&gui, 0, 0, 120, 50,
      static_cast<emenu::Label::fn_refresh_t>(std::bind(&DisplayGUI::label_refresh, this))
    ),
    dvalue(&gui, 60, 0, 120, 50,
       static_cast<emenu::DValue::fn_refresh_t>(std::bind(&DisplayGUI::dval_refresh, this)), 12, 2
    ),
    ivalueinput(&gui, 30, 16, 0, 0,
      nullptr,
      static_cast<emenu::IValueInput<uint16_t>::fn_set_t>(std::bind(&DisplayGUI::ival_set, this, std::placeholders::_1)), 2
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

  void display() {
    _display->clearDisplay();
    gui.display();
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

Adafruit_SSD1306 display(128, 32, &Wire);
DisplayGUI displayGUI(&display);

static IRAM_ATTR void encPushISR() {
  Serial.printf("enc push\n");
  static bool leds = false;
  digitalWrite(LED_BUILTIN, (int)leds);
  leds = !leds;
  displayGUI.handleKey(emenu::Key::ENTER);
}

static IRAM_ATTR void enc_cb(ESP32Encoder* enc) {
  Serial.printf("enc cb: count: %d\n", enc->getCount());
  static bool leds = false;
  digitalWrite(LED_BUILTIN, (int)leds);
  leds = !leds;
  if (enc->getCount() > 0)
    displayGUI.handleKey(emenu::Key::UP);
  else
    displayGUI.handleKey(emenu::Key::DOWN);
}

extern bool loopTaskWDTEnabled;
extern TaskHandle_t loopTaskHandle;

ESP32Encoder encoder(true, enc_cb);

static const char* LOG_TAG = "main";


void setup(){
  loopTaskWDTEnabled = true;
  pinMode(LED_BUILTIN, OUTPUT);
  Serial.begin(115200);
  // Encoder A and B pins connected with 1K series resistor to pins 4 and 5, common pin to ground.
  //         |- A   --- 1K --- pin 4
  //  >=[enc]|- GND
  //         |- B   --- 1K --- pin 5

  ESP32Encoder::useInternalWeakPullResistors=UP;
  encoder.attachSingleEdge(4, 5);
  encoder.clearCount();
  encoder.setFilter(1023);

  if (! display.begin(SSD1306_SWITCHCAPVCC, 0x3c))
  {
    for (;;) {
      Serial.println("display init failed");
    }
  }
  esp_log_level_set("*", ESP_LOG_DEBUG);
  esp_log_level_set("main", ESP_LOG_DEBUG);
  esp_log_level_set("ESP32Encoder", ESP_LOG_DEBUG);
  esp_task_wdt_add(loopTaskHandle);
  display.clearDisplay();
  pinMode(ENC_PUSH_PIN, INPUT_PULLUP);
  attachInterrupt(digitalPinToInterrupt(ENC_PUSH_PIN), encPushISR, LOW);
}

void loop(){
  // Loop and read the count
  //Serial.printf("Encoder count = %lld\n", encoder.getCount());
  //display.clearDisplay();
  //display.setCursor(0,0);
  //display.printf("E: %lld\n", encoder.getCount());
  display.display();
  delay(500);
  ESP_LOGD(LOG_TAG, "loop");
  displayGUI.display();
}