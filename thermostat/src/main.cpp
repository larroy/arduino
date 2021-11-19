#include <Arduino.h>
#include <vector>
using std::vector;
const int adc_pin = 35;

const double Rth = 95000.0;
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

void loop() {
  uint16_t val = analogRead(adc_pin);
  double adc_voltage = (adc_vref * val) / ((1U<<12)-1);
  //Serial.println(adc_voltage);
  double acq_temp = -(1/b) * log(((Rth*adc_voltage) / (a*(adc_vref-adc_voltage))) - (c/a));
  filt_temp = alpha*filt_temp + (1-alpha)*acq_temp;
  Serial.print(acq_temp);
  Serial.print(" ");
  Serial.println(filt_temp);
  delay(200);
}