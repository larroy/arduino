#include <Arduino.h>
#include <ESP8266WiFi.h>
#include <WiFiAutoSelector.h>
#include <NTPClient.h>
#include <WiFiUdp.h>
#include <PubSubClient.h>
#include <Adafruit_BME280.h>
#include <DallasTemperature.h>
#include <OneWire.h>

const static int WIFI_CONNECT_TIMEOUT = 8000;

WiFiAutoSelector wifi_autosel(WIFI_CONNECT_TIMEOUT);

WiFiUDP ntpUDP;
NTPClient ntp_client(ntpUDP, 0);  // PDT -8 * 3600
const static int MOTION_PIN = 14; //  D5
const static int DS18B20_PIN = 12; // D6
char const* const MQTT_SERVER = "mqtt.larroy.com";
int const MQTT_PORT = 1883;
const char* MQTT_TOPIC_MOTION = "house/salon/motion";
const char* MQTT_TOPIC_ENVIRON = "house/salon/environ/";
String MQTT_CLIENT_ID("esp8266-motion-");
WiFiClient wifi_client;
PubSubClient mqtt_client(wifi_client);
const static unsigned long MOTION_DEBOUNCE_MS = 2000;
Adafruit_BME280 bme; // SCA: D2 SCL: D1
const float SEALEVELPRESSURE_HPA = 1013.25;
OneWire oneWire(DS18B20_PIN);
DallasTemperature sensors(&oneWire);


static void mqtt_connect() {
  while (! mqtt_client.connected()) {
    String mqtt_client_id = MQTT_CLIENT_ID + String(random(0xffff), HEX);
    mqtt_client.setServer(MQTT_SERVER, MQTT_PORT);
    Serial.print("Connecting to MQTT server: ");
    Serial.print(MQTT_SERVER);
    Serial.print(" with client id: ");
    Serial.println(mqtt_client_id.c_str());
    if (mqtt_client.connect(mqtt_client_id.c_str())) {
      Serial.print("connected, id");
      Serial.println(mqtt_client_id.c_str());
    } else {
      Serial.print("failed, rc=");
      Serial.println(mqtt_client.state());
      delay(5000);
    }
  }
}


static void connect_wifi() {
  if (WiFi.status() != WL_CONNECTED) {
    Serial.print("Connecting WiFi ");
    const int wifi_index = wifi_autosel.scanAndConnect();
    Serial.println(wifi_index);
    if (wifi_index >= 0) {
      Serial.print("to wifi #");
      Serial.print(wifi_index);
      Serial.print(" ");
      Serial.println(wifi_autosel.getSSID(wifi_index));
    }
  } else {
    /*
    Serial.print("Wifi is connected: ");
    const int wifi_index = wifi_autosel.getConnectedIndex();
    Serial.println(wifi_autosel.getSSID(wifi_index));
    */
  }
}

void setup() {
  // put your setup code here, to run once
  pinMode(LED_BUILTIN, OUTPUT);
  Serial.begin(115200);
  if (!bme.begin()) {
    Serial.println("Could not find a valid BME280 sensor, check wiring!");
    while (1);
  }
  wifi_autosel.add("schnecke", "wittyzoo385");
  wifi_autosel.add("schnecke_salon", "wittyzoo385");
  connect_wifi();
  ntp_client.begin();
  pinMode(MOTION_PIN, INPUT);
  mqtt_connect();
  
}

void heartbeat() {
  static bool flip = false;
  if (WiFi.status() == WL_CONNECTED) {
    digitalWrite(LED_BUILTIN, flip);   // turn the LED on (HIGH is the voltage level)
    flip = ! flip;
    ntp_client.update();
  } else {
    digitalWrite(LED_BUILTIN, true);   // turn the LED on (HIGH is the voltage level)
  }
  //Serial.println(ntp_client.getFormattedTime());
}

bool motion()
{
  return digitalRead(MOTION_PIN) == 1;
}

void detect_motion() {
  static bool last_motion = false;
  const bool cur_motion = motion();
  if (cur_motion) { 
    Serial.println("motion detected");
    if (! last_motion) 
      mqtt_client.publish(MQTT_TOPIC_MOTION, "1");
    last_motion = true;
  } else {
    if (last_motion) {
      Serial.println("motion not detected");
      mqtt_client.publish(MQTT_TOPIC_MOTION, "0");
    }
    last_motion = false;
  }
}

struct EnvMeas {
  float temp = 0;
  float temp_bme = 0;
  float press = 0;
  float altitude = 0;
  float humid = 0;
};

EnvMeas environ_sense() {
  EnvMeas meas;
  //sensors.requestTemperatures();
  //meas.temp = sensors.getTempCByIndex(0);
  meas.temp = bme.readTemperature();
  meas.press = bme.readPressure() / 100.0;
  meas.altitude = bme.readAltitude(SEALEVELPRESSURE_HPA);
  meas.humid = bme.readHumidity();
  return meas;
}

void send_env_meas(const EnvMeas& meas) {
  String topic = MQTT_TOPIC_ENVIRON;

  String temp(meas.temp, 2);
  mqtt_client.publish((topic + "t").c_str(), temp.c_str());

  String humid(meas.humid, 2);
  mqtt_client.publish((topic + "h").c_str(), humid.c_str());

  String press(meas.press, 2);
  mqtt_client.publish((topic + "p").c_str(), press.c_str());
  
  String altitude(meas.altitude, 2);
  mqtt_client.publish((topic + "a").c_str(), altitude.c_str());
}

class Debounce {
public:
  Debounce(void (*f)(), unsigned long debounce_ms=1000UL) : f(f), last_call_ms(millis()), debounce_ms(debounce_ms) {
  }
  void operator()() {
    const unsigned long cur_ms = millis();
    if ((cur_ms - last_call_ms) > debounce_ms) {
      f();
      last_call_ms = cur_ms;
    }
  }
  void (*f)();
  unsigned long last_call_ms;
  unsigned long debounce_ms;
};

Debounce debounced_env_meas([] { send_env_meas(environ_sense()); }, 10000UL);

void loop() {
  connect_wifi();
  mqtt_connect();
  mqtt_client.loop();
  heartbeat();
  detect_motion();
  debounced_env_meas();
  delay(200);
  Serial.println(".");
}