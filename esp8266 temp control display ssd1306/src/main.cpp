#include <Arduino.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <OneWire.h>
#include <DallasTemperature.h>
#include <Ticker.h>
#define ARRAY_SIZE(a)                               \
  ((sizeof(a) / sizeof(*(a))) /                     \
  static_cast<size_t>(!(sizeof(a) % sizeof(*(a)))))

Adafruit_SSD1306 display(128, 32, &Wire);

#define ONE_WIRE_BUS 2
OneWire oneWire(ONE_WIRE_BUS);
DallasTemperature dallas_temp(&oneWire);


const char spinner[] = {'-', '\\', '|', '/'};
uint8_t spinner_i = 0;

const double ticker_switch_freq_hz = 2;
Ticker ticker_switch;

void temp_meas() {
  dallas_temp.requestTemperatures();
  float temp = dallas_temp.getTempCByIndex(0);
  //Serial.print("Temperature for Device 1 is: ");
  //Serial.print(temp); 
  //Serial.println();
  char temp_buff[64];
  memset(temp_buff, 0, 64);
  dtostrf(temp, 16, 2, temp_buff);
  display.clearDisplay();
  display.setCursor(0,0);
  display.print(temp_buff);
  display.print(" \xF8""C");
  display.print(spinner[spinner_i]);
  spinner_i = (spinner_i + 1) % ARRAY_SIZE(spinner);
  display.println();
  //Serial.println(temp_buff);
  display.display();
}

void ticker_freq_fn ()
{
  Serial.print("ticker 2hz ");
  long const ms = millis();
  Serial.println(ms);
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
  ticker_switch.attach(1 / ticker_switch_freq_hz, ticker_freq_fn);
}


void loop() {
  temp_meas();
  delay(200);
}