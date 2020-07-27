#include <LowPower.h>
#include <ADCTouch.h>
#include "Keyboard.h"


void setup() {
  delay(5000);
  Serial.begin(115200);
  //Keyboard.begin();
}

int debounce = 0;

void loop() {
  //Keyboard.print("a");
  //LowPower.idle(SLEEP_1S, ADC_OFF, TIMER4_OFF, TIMER3_OFF, TIMER1_OFF, 
  //              TIMER0_OFF, SPI_OFF, USART1_OFF, TWI_OFF, USB_OFF);
  delay(1000);
  int val = ADCTouch.read(A0, 100);
  Serial.print("ADCTouch value: ");
  Serial.println(val);
  if (val > 400 && debounce <= 0) {
    digitalWrite(LED_BUILTIN, HIGH);
    Keyboard.begin();
    delay(100);
    Keyboard.press(KEY_LEFT_SHIFT);
    delay(100);
    Keyboard.release(KEY_LEFT_SHIFT);
    delay(100);
    Keyboard.println("Asdlkj098");
    Keyboard.end();
    debounce = 3;
  }
  if (debounce > 0)
    --debounce;
  else if (debounce == 0)
    digitalWrite(LED_BUILTIN, LOW);
}
