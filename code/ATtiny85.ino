// Custom lighting using SK6812 LEDs and ATtiny85.
// This sketch can be prototyped, then deployed. 
// Written by Brady Girard. 5 July 2024
// --------------------------------------------------- //
// BE SURE TO USE ATTINY85 PROCESSOR WITH 8 MHZ SPEED! //
// --------------------------------------------------- //

#include <Adafruit_NeoPixel.h>

#define NUM_PIXELS 3 // Change this to 4 before deploying
#define CONTROL_PIN PB0
#define LIGHTING_PIN PB4
#define LIGHTING_MAX 4
#define BRIGHTNESS_PIN PB1
#define BRIGHTNESS_MAX 100
#define BRIGHTNESS_MIN 10

Adafruit_NeoPixel LEDs = Adafruit_NeoPixel(NUM_PIXELS, CONTROL_PIN, NEO_GRBW + NEO_KHZ800);
uint8_t lightSetting;
uint8_t brightness;
bool lastLightState;
bool lastBrightState;

void allWhite() {
  for (int a = 0; a < NUM_PIXELS; a += 1) {
    LEDs.setPixelColor(a, 0, 0, 0, 100);
  }
  LEDs.show();
}

void rainbowFlash() {
  LEDs.setPixelColor(0, 100, 0, 0); 
  LEDs.setPixelColor(1, 0, 100, 0); 
  LEDs.setPixelColor(2, 0, 0, 100);
  LEDs.show(); 
  delay(50);
  // Rotate
  LEDs.setPixelColor(0, 0, 100, 0); 
  LEDs.setPixelColor(1, 0, 0, 100); 
  LEDs.setPixelColor(2, 100, 0, 0); 
  LEDs.show();
  delay(50);
  // Rotate
  LEDs.setPixelColor(0, 0, 0, 100); 
  LEDs.setPixelColor(1, 100, 0, 0); 
  LEDs.setPixelColor(2, 0, 100, 0); 
  LEDs.show();
  delay(50);
}

void flash() {
  for (int a = 0; a < NUM_PIXELS; a += 1) {
    LEDs.setPixelColor(a, 65, 0, 100);
  }
  LEDs.show();
  delay(250);
  for (int a = 0; a < NUM_PIXELS; a += 1) {
    LEDs.setPixelColor(a, 255, 255, 0);
  }
  LEDs.show();
  delay(250);
}

void rainbow() {
  LEDs.setPixelColor(0, 100, 0, 0);
  LEDs.setPixelColor(1, 0, 100, 0);
  LEDs.setPixelColor(2, 0, 0, 100);
  LEDs.show();
}

void setup() {

  // Setup pins
  pinMode(LIGHTING_PIN, INPUT);
  pinMode(BRIGHTNESS_PIN, INPUT);

  // Setup and initialize LEDs to all white  
  LEDs.begin();
  LEDs.show();
  lightSetting = 0;
  brightness = BRIGHTNESS_MAX;
  lastLightState = LOW;
  lastBrightState = LOW;
}

void loop() {
 bool nowLightState = digitalRead(LIGHTING_PIN);
  // Check if button changed
  if (nowLightState != lastLightState) {
    lastLightState = nowLightState;
  }
  // If button is on
  if (nowLightState == HIGH) {
    while(digitalRead(LIGHTING_PIN)); // Wait until button release
    lightSetting += 1; // Change lighting setting
    if (lightSetting == LIGHTING_MAX) {
      lightSetting = 0;
    }
  }

  bool nowBrightState = digitalRead(BRIGHTNESS_PIN);
  if (nowBrightState != lastBrightState) {
    lastBrightState = nowBrightState;
  }
  if (nowBrightState == HIGH) {
    while(digitalRead(BRIGHTNESS_PIN));
    brightness -= 10;
    if (brightness <= 0) {
      brightness = BRIGHTNESS_MAX;
    }
    LEDs.setBrightness(brightness);
  }

  switch(lightSetting) { // Update lighting setting
    case 1:
      rainbowFlash();
      break;
    case 2:
      flash();
      break;
    case 3:
      rainbow();
      break;
    default:
      allWhite();
  }

}
