#include <Wire.h>
#include <Adafruit_BME280.h>
#include <ESP8266WiFi.h>
#include <PubSubClient.h>


#define SEALEVELPRESSURE_HPA (1013.25)

Adafruit_BME280 bme; // I2C

char const* const MQTT_SERVER = "cereza";
int const MQTT_PORT = 1883;
String MQTT_CLIENT_ID("esp8266-bme280-");


WiFiClient wifi_client;
PubSubClient mqtt_client(wifi_client);

void mqtt_connect() {
  MQTT_CLIENT_ID += String(random(0xffff), HEX);
  mqtt_client.setServer(MQTT_SERVER, MQTT_PORT);
  while (! mqtt_client.connected()) {
    Serial.print("Connecting to MQTT server: ");
    Serial.print(MQTT_SERVER);
    Serial.print(" with client id: ");
    Serial.println(MQTT_CLIENT_ID.c_str());
    if (mqtt_client.connect(MQTT_CLIENT_ID.c_str())) {
      Serial.println("connected");
    } else {
      Serial.print("failed, rc=");
      Serial.println(mqtt_client.state());
      delay(5000);
    }
  }
}

void setup() {
  Serial.begin(115200);
  Serial.println(F("BME280 test"));
  Wire.pins(0,2);
  Wire.begin();
  if (!bme.begin()) {
    Serial.println("Could not find a valid BME280 sensor, check wiring!");
    while (1);
  }
  connect_wifi("musclenet", "nosmeanydicenjodete");
  mqtt_connect();
}



void connect_wifi(char const* ssid, char const* pw) {
  WiFi.mode(WIFI_STA);
  WiFi.begin(ssid, pw);
  
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.println("");
  Serial.println("WiFi connected");  
  Serial.println("IP address: ");
  Serial.println(WiFi.localIP());
}

#define MQTT_BUFF_SZ 64

void loop() {
    float temp = bme.readTemperature();
    float pressure = bme.readPressure() / 100.0F;
    float altitude = bme.readAltitude(SEALEVELPRESSURE_HPA);
    float humidity = bme.readHumidity();

    Serial.print("Temperature = ");
    Serial.print(temp);
    Serial.println(" *C");

    Serial.print("Pressure = ");

    Serial.print(pressure);
    Serial.println(" hPa");

    Serial.print("Approx. Altitude = ");
    Serial.print(altitude);
    Serial.println(" m");

    Serial.print("Humidity = ");
    Serial.print(humidity);
    Serial.println(" %");

    if (!mqtt_client.connected())
      mqtt_connect();
    mqtt_client.loop();

    char buff[MQTT_BUFF_SZ];
    char t_fmt[64];
    dtostrf(temp, 16, 2, t_fmt);
    
    int wrote = snprintf(buff, MQTT_BUFF_SZ, 
    //  "{\"t\": %s, \"p\": %f, \"a\": %f, \"h\": %f}", 
      "{\"t\": %s}", 
      t_fmt);
    //  pressure,
    //  altitude,
    //  humidity);

    mqtt_client.publish("temp", buff, wrote);

    Serial.println();
    delay(2000);
}
