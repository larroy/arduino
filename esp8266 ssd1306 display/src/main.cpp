/*********************************************************************
This is an example for our Monochrome OLEDs based on SSD1306 drivers

  Pick one up today in the adafruit shop!
  ------> http://www.adafruit.com/category/63_98

This example is for a 128x64 size display using I2C to communicate
3 pins are required to interface (2 I2C and one reset)

Adafruit invests time and resources providing this open source code, 
please support Adafruit and open-source hardware by purchasing 
products from Adafruit!

Written by Limor Fried/Ladyada  for Adafruit Industries.  
BSD license, check license.txt for more information
All text above, and the splash screen must be included in any redistribution
*********************************************************************/

/*********************************************************************
I change the adafruit SSD1306 to SH1106

SH1106 driver don't provide several functions such as scroll commands.

*********************************************************************/

#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <OneWire.h>
#include <DallasTemperature.h>

Adafruit_SSD1306 display(128, 32, &Wire);


#define NUMFLAKES 10
#define XPOS 0
#define YPOS 1
#define DELTAY 2



void setup()   {                
  Serial.begin(115200);
  Serial.println("");
  Serial.println("display test");
  Wire.begin(D2, D1);

  // by default, we'll generate the high voltage from the 3.3v line internally! (neat!)
  if (! display.begin(SSD1306_SWITCHCAPVCC, 0x3c))
  {
    for (;;) {
      Serial.println("display init failed");
    }
  } 
  // init done
  
  // Show image buffer on the display hardware.
  // Since the buffer is intialized with an Adafruit splashscreen
  // internally, this will display the splashscreen.
  display.display();

}

int i = 0;
void loop() {
  ++i;
  Serial.print(i);
  Serial.println(" loop");
  display.clearDisplay();
  display.setTextSize(1);
  display.setTextColor(WHITE);
  display.setCursor(0,0);
  char buff[256];
  sprintf(buff,"hello %d\n", i);
  display.println(buff);
  display.display();
  delay(1000);
}
