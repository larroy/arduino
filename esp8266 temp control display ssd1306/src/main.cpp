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
#define SSR_PIN 14

OneWire oneWire(ONE_WIRE_BUS);
DallasTemperature dallas_temp(&oneWire);


const char spinner[] = {'-', '\\', '|', '/'};
uint8_t spinner_i = 0;

const double TICKER_TEMP_MEAS_HZ = 1;
const double TICKER_PID_PERIOD_S = 2;
Ticker ticker_switch;
Ticker ticker_analog_read;

Ticker prop_control_ticker;
Ticker pid_ticker;
const double PROP_CONTROL_CYCLE_DUR_MS = 500.0;
const double PROP_CONTROL_NUM_CYCLES = 26;

const uint32_t TEMP_SET_DISP_TIMEOUT_S = 3;
const uint32_t TEMP_SET_TIMEOUT_MS = 5000;

/*
 * State
 */
const double TEMP_SETPOINT_MAX = 60.0;
const double TEMP_SETPOINT_MIN = 15.0;
double temp_setpoint = 0;
double pid_Kp = 1/4.0;
PID pid(temp_setpoint, pid_Kp, 0, 0, 0, 1);
float last_temp = 0.;
double ssr_control = 0;
bool ssr_enabled = false;
bool disp_needs_update = true;
uint32_t pid_last_update_ms = 0;
double analog_value_filtered = 0;
double analog_value_alpha = 0.8;
uint32_t analog_value_last_significant_change_ms;
enum class DisplayState {
  TEMP_DISPLAY,
  TEMP_SET,
};
DisplayState display_state{DisplayState::TEMP_DISPLAY};
Ticker ticker_display_change;


void ssr_enable() {
  //Serial.println("enable");
  ssr_enabled = true;
  disp_needs_update = true;
  digitalWrite(SSR_PIN, HIGH);
}

void ssr_disable() {
  //Serial.println("disable");
  ssr_enabled = false;
  disp_needs_update = true;
  digitalWrite(SSR_PIN, LOW);
}

void pid_tick();

ProportionalController proportional_controller(PROP_CONTROL_CYCLE_DUR_MS, PROP_CONTROL_NUM_CYCLES, ssr_enable, ssr_disable, 0.0, pid_tick);

void pid_tick() {
  double delta_ms = millis() - pid_last_update_ms;
  ssr_control = pid.update_ms(last_temp, delta_ms);
  cout << " pid_tick control: " << ssr_control << " last_temp: " << last_temp << " setpoint: " << temp_setpoint << endl;
  proportional_controller.set_duty_cycle(ssr_control);  
}


void prop_control_tick() {
  double next_ms = proportional_controller.heartbeat_next_ms(millis());
  double delta = max(next_ms - millis(), 0.0);
  prop_control_ticker.once_ms_scheduled(delta, prop_control_tick);
}

void change_display_state_to_temp_display() {
  Serial.println("change_display_state_to_temp_display");
  display_state = DisplayState::TEMP_DISPLAY;
}

void refresh_display(float temp, bool ssr_enabled) {
  display.clearDisplay();
  char temp_buff[64];
  memset(temp_buff, 0, 64);
  switch (display_state) {
    case DisplayState::TEMP_DISPLAY: {
      dtostrf(temp, 16, 2, temp_buff);
      display.setCursor(0,0);
      display.print(temp_buff);
      display.print("\xF8""C");
      display.print(spinner[spinner_i]);
      spinner_i = (spinner_i + 1) % ARRAY_SIZE(spinner);
      if (ssr_enabled)
        display.print("\xDB");
      else
        display.print("\xF9");
      break;
    }
    case DisplayState::TEMP_SET:
      dtostrf(temp_setpoint, 16, 2, temp_buff);
      display.setCursor(0,0);
      display.print(temp_buff);
      display.print("\xF8""SET");
      //ticker_display_change.once_ms_scheduled(TEMP_SET_DISP_TIMEOUT_MS, change_display_state_to_temp_display);
      break;
  }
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

void analog_value_changed(double analog_value) {
  Serial.printf("analog value changed: %d", analog_value);
  temp_setpoint = range_map(analog_value, 0.0, 1024.0, TEMP_SETPOINT_MIN, TEMP_SETPOINT_MAX);
  pid.change_setpoint(temp_setpoint);
  display_state = DisplayState::TEMP_SET;
  Serial.printf(" New setpoint: %f\n", temp_setpoint);
}

void ticker_analog_read_fn() {
  const double analog_value = static_cast<double>(analogRead(A0));
  analog_value_filtered = analog_value_filtered * analog_value_alpha + (1-analog_value_alpha) * analog_value;
  Serial.printf("analog read: %f filtered: %f\n", analog_value, analog_value_filtered);
  const bool significant_change = abs(analog_value_filtered - analog_value) > 20;
  const bool change_not_timedout = millis() - analog_value_last_significant_change_ms < TEMP_SET_TIMEOUT_MS;
  if (significant_change || change_not_timedout) {
    analog_value_changed(analog_value_filtered);
    ticker_display_change.once_scheduled(TEMP_SET_DISP_TIMEOUT_S, change_display_state_to_temp_display);
  }
  if (significant_change)
    analog_value_last_significant_change_ms = millis();
}


void setup() {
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
  display.display();
  ticker_switch.attach(1 / TICKER_TEMP_MEAS_HZ, ticker_temp_meas_fn);
  pid_ticker.attach(TICKER_PID_PERIOD_S, pid_tick);
  prop_control_tick();
  pinMode(SSR_PIN, OUTPUT);
  ticker_analog_read.attach(0.3, ticker_analog_read_fn);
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