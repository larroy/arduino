#include <Arduino.h>
#include <vector>
#include "thermistor.h"
using std::vector;
const int adc_pin = 35;

const double Rth = 4700.0;
const double a = 283786.2;
const double b = 0.06593;
const double c = 49886.0;

const double adc_vref = 3.3;
const double alpha = 0.8;

void setup() {
  // put your setup code here, to run once:
  Serial.begin(115200);
}

double filt_temp = 25;
thermistor therm(adc_pin, 0);

void loop() {
  uint16_t val = analogRead(adc_pin);
  double adc_voltage = (adc_vref * static_cast<double>(val)) / static_cast<double>((1U<<12)-1);
  //Serial.println(adc_voltage);
  // https://makersportal.com/blog/2019/1/15/arduino-thermistor-theory-calibration-and-experiment#:~:text=An%20NTC%203950%20100k%20thermistor,resistance%20at%2025%20degrees%20Celsius.&text=The%20performance%20of%20the%20thermistor,Newton's%20law%20of%20cooling%20experiment.
  double acq_temp = -(1/b) * log(((Rth*adc_voltage) / (a*(adc_vref-adc_voltage))) - (c/a));
  filt_temp = alpha*filt_temp + (1-alpha)*acq_temp;
  Serial.printf("adc: %d adc_voltage: %f t: %f (raw: %f)\n", val, adc_voltage, filt_temp, acq_temp);
  delay(250);
}