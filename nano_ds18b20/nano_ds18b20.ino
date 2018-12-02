

 /*
  Blink

  Turns an LED on for one second, then off for one second, repeatedly.

  Most Arduinos have an on-board LED you can control. On the UNO, MEGA and ZERO
  it is attached to digital pin 13, on MKR1000 on pin 6. LED_BUILTIN is set to
  the correct LED pin independent of which board is used.
  If you want to know what pin the on-board LED is connected to on your Arduino
  model, check the Technical Specs of your board at:
  https://www.arduino.cc/en/Main/Products

  modified 8 May 2014
  by Scott Fitzgerald
  modified 2 Sep 2016
  by Arturo Guadalupi
  modified 8 Sep 2016
  by Colby Newman

  This example code is in the public domain.

  http://www.arduino.cc/en/Tutorial/Blink
*/
#include <Wire.h>
#include <OneWire.h>
#include <DallasTemperature.h>

#define ONE_WIRE_BUS 10
#define RELAY_PIN 9
#define T_HISTERESIS 2.0f


OneWire oneWire(ONE_WIRE_BUS);
DallasTemperature sensors(&oneWire);

float temp_target = 63.0f;
bool relay_state_on = false;

// the setup function runs once when you press reset or power the board
void setup() {
  // initialize digital pin LED_BUILTIN as an output.
  Serial.begin(115200);
  Serial.println(F("DS18B20 test"));
  pinMode(LED_BUILTIN, OUTPUT);
  sensors.begin();
  pinMode(RELAY_PIN, OUTPUT);
  digitalWrite(RELAY_PIN, LOW);
  relay_state_on = false;
}

void relay_on() {
  digitalWrite(RELAY_PIN, HIGH);
  relay_state_on = true;
}

void relay_off() {
  digitalWrite(RELAY_PIN, LOW);
  relay_state_on = false;
}


void decide_temp() {
  sensors.requestTemperatures();
  float temp = sensors.getTempCByIndex(0);
  Serial.print("Temperature for Device 1 is: ");
  Serial.println(temp);
  Serial.print("Target: ");
  Serial.println(temp_target);
  if (temp > temp_target + T_HISTERESIS/2) {
    Serial.println("turn off relay");
    relay_off();
  } else if (temp < temp_target - T_HISTERESIS/2) {
    Serial.println("turn on relay");
    relay_on();
  } else {
    Serial.println("temp inside histeresis range, no action");
    Serial.print("relay state: ");
    Serial.print(relay_state_on);
    Serial.println();
  }
}
// the loop function runs over and over again forever
void loop() {
  digitalWrite(LED_BUILTIN, HIGH);  
  decide_temp();
  delay(500);  
  digitalWrite(LED_BUILTIN, LOW);  
  delay(500);            
}
