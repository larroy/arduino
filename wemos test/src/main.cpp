#include <Arduino.h>
#include <ESP8266WiFi.h>
#include <WiFiAutoSelector.h>
#include <NTPClient.h>
#include <WiFiUdp.h>

const static int WIFI_CONNECT_TIMEOUT = 8000;

WiFiAutoSelector wifi_autosel(WIFI_CONNECT_TIMEOUT);

WiFiUDP ntpUDP;
NTPClient ntp_client(ntpUDP, 0);  // PDT -8 * 3600

static void connect_wifi() {
  if (WiFi.status() != WL_CONNECTED) {
    Serial.print("Connecting WiFi ");
    const int wifi_index = wifi_autosel.scanAndConnect();
    if (wifi_index >= 0) {
      Serial.print("to wifi #");
      Serial.print(wifi_index);
      Serial.print(" ");
      Serial.println(wifi_autosel.getSSID(wifi_index));
    }
  } else {
    Serial.print("Wifi is connected: ");
    const int wifi_index = wifi_autosel.getConnectedIndex();
    Serial.println(wifi_autosel.getSSID(wifi_index));
  }
}

void setup() {
  // put your setup code here, to run once
  pinMode(LED_BUILTIN, OUTPUT);
  Serial.begin(57600);
  wifi_autosel.add("schnecke", "wittyzoo385");
  wifi_autosel.add("schnecke_salon", "wittyzoo385");
  connect_wifi();
  ntp_client.begin();
}

void heartbeat() {
  static bool flip = false;
  digitalWrite(LED_BUILTIN, flip);   // turn the LED on (HIGH is the voltage level)
  flip = ! flip;
  ntp_client.update();
  Serial.println(ntp_client.getFormattedTime());
}

void loop() {
  connect_wifi();
  heartbeat();
  delay(200);
}