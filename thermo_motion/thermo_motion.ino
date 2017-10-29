#include <Wire.h>
#include <Adafruit_BME280.h>
#include <Adafruit_SH1106.h>
#define SEALEVELPRESSURE_HPA (1013.25)

Adafruit_BME280 bme; // I2C
Adafruit_SH1106 display(4,5);

void setup() {
  Serial.begin(115200);
  display.begin(SH1106_SWITCHCAPVCC, 0x3c, false);  // initialize with the I2C addr 0x3D (for the 128x64)
  display.display();
  Wire.pins(4,5);
  //Wire.begin();
  if (!bme.begin()) {
    Serial.println("Could not find a valid BME280 sensor, check wiring!");
    while (1);
  }
  pinMode(15, INPUT);

}

bool motion()
{
  return digitalRead(15) == 0;
}

void loop() {
  // put your main code here, to run repeatedly:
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
    char t_fmt[64];
    dtostrf(temp, 16, 2, t_fmt);
 
  display.setTextSize(1);
  display.setTextColor(WHITE);
  display.setCursor(0,0);
  char buff[256];
  sprintf(buff,"temp %s\nmotion: %d", t_fmt, motion());
  display.println(buff);
  display.print(temp,2);
  display.display();
  delay(100);
  display.clearDisplay();

}
