#include <Arduino.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <OneWire.h>
#include <DallasTemperature.h>
#include <Ticker.h>
#include "pid.h"
#include "proportional_controller.h"

using namespace std;

Adafruit_SSD1306 display(128, 32, &Wire);

#define ONE_WIRE_BUS 2
OneWire oneWire(ONE_WIRE_BUS);
DallasTemperature dallas_temp(&oneWire);


const char spinner[] = {'-', '\\', '|', '/'};
uint8_t spinner_i = 0;

const double TICKER_TEMP_MEAS_HZ = 1;
const double TICKER_PID_PERIOD_S = 2;
Ticker ticker_switch;

Ticker prop_control_ticker;
Ticker pid_ticker;
PID pid(25.0, 1/4.0, 0, 0, 1, 0);
const double PROP_CONTROL_CYCLE_DUR_MS = 500.0;
const double PROP_CONTROL_NUM_CYCLES = 26;

float last_temp = 0.;
double ssr_control = 0;
bool ssr_enabled = false;
bool disp_needs_update = true;
uint32_t pid_last_update_ms = 0;


void ssr_enable() {
  //Serial.println("enable");
  ssr_enabled = true;
  disp_needs_update = true;
}

void ssr_disable() {
  //Serial.println("disable");
  ssr_enabled = false;
  disp_needs_update = true;
}

void pid_tick();

ProportionalController proportional_controller(PROP_CONTROL_CYCLE_DUR_MS, PROP_CONTROL_NUM_CYCLES, ssr_enable, ssr_disable, 0.0, pid_tick);

void pid_tick() {
  double delta_ms = millis() - pid_last_update_ms;
  ssr_control = pid.update_ms(last_temp, delta_ms);
  cout << " pid_tick control:  " << ssr_control << " last: " << last_temp << endl;
  proportional_controller.set_duty_cycle(ssr_control);  
}


void prop_control_tick() {
  double next_ms = proportional_controller.heartbeat_next_ms(millis());
  double delta = max(next_ms - millis(), 0.0);
  prop_control_ticker.once_ms_scheduled(delta, prop_control_tick);
}

void refresh_display(float temp, bool ssr_enabled) {
  char temp_buff[64];
  memset(temp_buff, 0, 64);
  dtostrf(temp, 16, 2, temp_buff);
  display.clearDisplay();
  display.setCursor(0,0);
  display.print(temp_buff);
  display.print("\xF8""C");
  display.print(spinner[spinner_i]);
  spinner_i = (spinner_i + 1) % ARRAY_SIZE(spinner);
  if (ssr_enabled)
    display.print("\xDB");
  else
    display.print("\xFE");
  //auto cx = display.getCursorX();
  //auto cy = display.getCursorY();
  //Serial.printf("cx: %d cy: %d", cx, cy);
  int16_t powerline_len = static_cast<int16_t>(ssr_control * 128);
  display.drawLine(0, 31, powerline_len, 31, 1);
  display.display();
}

float temp_meas() {
  dallas_temp.requestTemperatures();
  float temp = dallas_temp.getTempCByIndex(0);
  return temp;
}

void ticker_temp_meas_fn ()
{
  last_temp = temp_meas();
  disp_needs_update = true;
}


void setup() {
  // put your setup code here, to run once:
  Serial.begin(115200);
  dallas_temp.begin();
  Wire.begin(D2, D1);
  if (! display.begin(SSD1306_SWITCHCAPVCC, 0x3c))
  {
    for (;;) {
      Serial.println("display init failed");
    }
  } 
  display.cp437(true);
  display.clearDisplay();
  display.setTextSize(2);
  display.setTextColor(WHITE);
  display.setCursor(0,0);
  display.println("LOL");
  display.display();
  display.println("attached");
  display.display();
  ticker_switch.attach(1 / TICKER_TEMP_MEAS_HZ, ticker_temp_meas_fn);
  proportional_controller.set_duty_cycle(0.5);
  pid_ticker.attach(TICKER_PID_PERIOD_S, pid_tick);
  prop_control_tick();
}

uint32_t display_last_update_ms = 0;
uint32_t DISPLAY_UPDATE_INTERVAL_MS = 100;

void loop() {
  if (millis() - display_last_update_ms > DISPLAY_UPDATE_INTERVAL_MS || disp_needs_update) {
    refresh_display(last_temp, ssr_enabled);
    display_last_update_ms = millis();
    disp_needs_update = false;
  }
  yield();
}