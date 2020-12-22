/*
 * Blink
 * Turns on an LED on for one second,
 * then off for one second, repeatedly.
 */
#include <Arduino.h>
#include <PMserial.h>
#include <MHZ19.h>

// Set LED_BUILTIN if it is not defined by Arduino framework
// #define LED_BUILTIN 2

HardwareSerial hws(2);
HardwareSerial hws1(1);
SerialPM pms(PMSA003, hws);
MHZ19 mhz(&hws1);

void setup()
{
  // initialize LED digital pin as an output.
  pinMode(LED_BUILTIN, OUTPUT);
  Serial.begin(115200);
  pms.init();
  hws1.begin(9600, SERIAL_8N1, 19, 18);
}

void loop()
{
  // turn the LED on (HIGH is the voltage level)
  digitalWrite(LED_BUILTIN, HIGH);
  // wait for a second
  delay(1000);
  // turn the LED off by making the voltage LOW
  digitalWrite(LED_BUILTIN, LOW);
   // wait for a second
  delay(1000);
  Serial.println("heartbeat");
  pms.read();
  Serial.print("PM1.0: ");
  Serial.println(pms.pm01);

  Serial.print("PM2.5: ");
  Serial.println(pms.pm25);

  Serial.print("PM10: ");
  Serial.println(pms.pm10);

  MHZ19_RESULT response = mhz.retrieveData();
  if (response == MHZ19_RESULT_OK)
  {
    Serial.print(F("CO2: "));
    Serial.println(mhz.getCO2());
    Serial.print(F("Temperature: "));
    Serial.println(mhz.getTemperature());
    Serial.print(F("Accuracy: "));
    Serial.println(mhz.getAccuracy());
  }
  else
  {
    Serial.print(F("Error, code: "));
    Serial.println(response);
  }
}

