#include <Arduino.h>
const int adc_pin = 35;

const double Rth = 4700.0;
const double adc_vref = 3.3;
const double alpha = 0.8;
#include <Thermistor.h>
#include <NTC_Thermistor.h>

#define SENSOR_PIN             adc_pin
#define REFERENCE_RESISTANCE   4700
#define NOMINAL_RESISTANCE     100000
#define NOMINAL_TEMPERATURE    25
#define B_VALUE                3950
#define STM32_ANALOG_RESOLUTION 4095

Thermistor* thermistor;


void setup() {
  // put your setup code here, to run once:
  Serial.begin(115200);
    thermistor = new NTC_Thermistor(
    SENSOR_PIN,
    REFERENCE_RESISTANCE,
    NOMINAL_RESISTANCE,
    NOMINAL_TEMPERATURE,
    B_VALUE,
    STM32_ANALOG_RESOLUTION // <- for a thermistor calibration
  );
}


void loop() {
  uint16_t val = analogRead(adc_pin);
  Serial.println(val);
  //double adc_voltage = (adc_vref * static_cast<double>(val)) / static_cast<double>((1U<<12)-1);
  const double temp = thermistor->readCelsius();
  Serial.printf("temp: %f\n", temp);
  //Serial.printf("adc voltage: %d temp: %d\n", adc_voltage, temp);
  delay(250);
}