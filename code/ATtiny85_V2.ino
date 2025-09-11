/*  Custom lighting using Arduino Uno and SK6812 LEDs.
    Now uses interrupts to control light settings and 
    brightness. This makes it more responsive. Written
    by Brady Girard. 6 July 2024
*/

// Libraries
#include <Adafruit_NeoPixel.h>

// Constants and globals
#define INTERRUPT_DEBOUNCE_TIME 350
#define FADE_DELAY_TIME 50
#define FLASH_DELAY_TIME 750
#define PULSE_DELAY_TIME 25
#define NUM_PIXELS 4
#define CONTROL_PIN PB0
#define SETTING_PIN PB1
#define SETTING_MAX 4
#define BRIGHT_PIN PB4
#define BRIGHTNESS_MAX 50
#define BRIGHTNESS_MIN 10
Adafruit_NeoPixel LEDs = Adafruit_NeoPixel(NUM_PIXELS, CONTROL_PIN, NEO_GRB + NEO_KHZ800);
volatile uint8_t lightSetting;
volatile uint8_t brightness;
const uint8_t PROGMEM gamma8[] = {
    0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,
    0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  1,  1,  1,  1,
    1,  1,  1,  1,  1,  1,  1,  1,  1,  2,  2,  2,  2,  2,  2,  2,
    2,  3,  3,  3,  3,  3,  3,  3,  4,  4,  4,  4,  4,  5,  5,  5,
    5,  6,  6,  6,  6,  7,  7,  7,  7,  8,  8,  8,  9,  9,  9, 10,
   10, 10, 11, 11, 11, 12, 12, 13, 13, 13, 14, 14, 15, 15, 16, 16,
   17, 17, 18, 18, 19, 19, 20, 20, 21, 21, 22, 22, 23, 24, 24, 25,
   25, 26, 27, 27, 28, 29, 29, 30, 31, 32, 32, 33, 34, 35, 35, 36,
   37, 38, 39, 39, 40, 41, 42, 43, 44, 45, 46, 47, 48, 49, 50, 50,
   51, 52, 54, 55, 56, 57, 58, 59, 60, 61, 62, 63, 64, 66, 67, 68,
   69, 70, 72, 73, 74, 75, 77, 78, 79, 81, 82, 83, 85, 86, 87, 89,
   90, 92, 93, 95, 96, 98, 99,101,102,104,105,107,109,110,112,114,
  115,117,119,120,122,124,126,127,129,131,133,135,137,138,140,142,
  144,146,148,150,152,154,156,158,160,162,164,167,169,171,173,175,
  177,180,182,184,186,189,191,193,196,198,200,203,205,208,210,213,
  215,218,220,223,225,228,231,233,236,239,241,244,247,249,252,255 };

//             COLORS:           Magenta   Purple    Red       Cyan      Lime      Orange    Blue      Yellow    
const uint32_t randomColors[] = {0xFF00FF, 0x9500FF, 0xFF0000, 0x00FFFF, 0x00FF44, 0xFF7F00, 0x0000FF, 0xFFFF00};

// Custom functions
void setColor(uint32_t color) {
  uint8_t b = pgm_read_byte(&gamma8[color & 0xFF]);
  uint8_t g = pgm_read_byte(&gamma8[(color & 0xFF00) >> 0x08]);
  uint8_t r = pgm_read_byte(&gamma8[(color & 0xFF0000) >> 0x10]);
  for (int a = 0; a < NUM_PIXELS; a += 1) {
    LEDs.setPixelColor(a, r, g, b);
  }
  LEDs.show();
}

void fade() {
  static unsigned long lastTime;
  unsigned long time = millis();
  static uint8_t red = 256;
  static uint8_t gre = 0;
  static uint8_t blu = 0;
  

  if (time - lastTime > FADE_DELAY_TIME) { 
    lastTime = time;
    if (blu == 0) {
      red -= 1;
      gre += 1;
    } 
    if (red == 0) {
      gre -= 1;
      blu += 1;
    }
    if (gre == 0) {
      blu -= 1;
      red += 1;
    }
    setColor(LEDs.Color(red, gre, blu));
  }
}

void colorFlash() {
  static unsigned long lastTime;
  unsigned long time = millis();
  static uint32_t lastColor = 0x0;
  if (time - lastTime > FLASH_DELAY_TIME) {
    lastTime = time;
    randomSeed(analogRead(A0));
    uint32_t color = randomColors[random(0, sizeof(randomColors) / sizeof(uint32_t))];
    while(lastColor == color) {
      randomSeed(analogRead(A0));
      color = randomColors[random(0, sizeof(randomColors) / sizeof(uint32_t))];
    }
    setColor(color);
    lastColor = color;
  }
  
}

void pulse() {
  static unsigned long lastTime;
  unsigned long time = millis();
  static uint8_t index = 196;
  static uint32_t lastColor = 0x0;
  static uint32_t color = randomColors[random(0, sizeof(randomColors) / sizeof(uint32_t))];
  if (time - lastTime > PULSE_DELAY_TIME) {
    lastTime = time;
    randomSeed(analogRead(A0));
    if (index == 191) {
      randomSeed(analogRead(A0));
      lastColor = color;
      color = randomColors[random(0, sizeof(randomColors) / sizeof(uint32_t))];
    }
    uint8_t red = ((color & 0xFF0000) >> 0x10) * Adafruit_NeoPixel::sine8(index) / 255;
    uint8_t gre = ((color & 0xFF00) >> 0x08) * Adafruit_NeoPixel::sine8(index) / 255;
    uint8_t blu = (color & 0xFF) * Adafruit_NeoPixel::sine8(index) / 255;
    setColor(LEDs.Color(red, gre, blu));
    index += 1;
  }
}

// Mandatory functions

void setup() {
  // Pin modes
  pinMode(SETTING_PIN, INPUT);
  pinMode(BRIGHT_PIN, INPUT);
  
  // Interrupt related code
  noInterrupts();
  GIMSK = 0b00100000;
  PCMSK = 0b00010010;
  interrupts();

  // Initialize values and LEDs
  lightSetting = 0;
  brightness = BRIGHTNESS_MAX;
  LEDs.begin();
  setColor(LEDs.Color(255, 255, 255));
  LEDs.setBrightness(BRIGHTNESS_MAX);
  LEDs.show();
}

void loop() {
  noInterrupts();   // Disable interrupts; prevents ISR from changing value
  switch(lightSetting) { // Update light setting
    case 1:
      fade();
      break;
    case 2:
      colorFlash();
      break;
    case 3:
      pulse();
      break;
    default:
      setColor(LEDs.Color(255, 255, 255));
  }
  LEDs.setBrightness(brightness); // Update brightness
  LEDs.show();
  interrupts(); // Enable interrupts
}

// Interrupt Service Routine

ISR (PCINT0_vect) {
  static unsigned long lastTime = 0;
  unsigned long time = millis();
  if (time - lastTime > INTERRUPT_DEBOUNCE_TIME) {
    if (digitalRead(BRIGHT_PIN)) { // Determine who called the interrupt
      brightness -= 10;
      if (brightness < BRIGHTNESS_MIN) { // Rollover condition
        brightness = BRIGHTNESS_MAX;
      }
    } else if (digitalRead(SETTING_PIN)) {
      lightSetting += 1;
      if (lightSetting == SETTING_MAX) { // Rollover condition
        lightSetting = 0;
      }
    }
    lastTime = time;
  }
}
