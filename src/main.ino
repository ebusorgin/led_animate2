#include <Adafruit_NeoPixel.h>
#include "functions.h"

#define LED_PIN 7
const int NUM_LEDS = 100; // глобальная переменная

Adafruit_NeoPixel strip(NUM_LEDS, LED_PIN, NEO_GRB + NEO_KHZ800);
uint32_t colors[8];

void setup() {
  strip.begin();
  strip.show();
  randomSeed(analogRead(0));

  // Настраиваем цвета радуги
  colors[0] = strip.Color(255,0,0);
  colors[1] = strip.Color(255,127,0);
  colors[2] = strip.Color(255,255,0);
  colors[3] = strip.Color(0,255,0);
  colors[4] = strip.Color(0,0,255);
  colors[5] = strip.Color(75,0,130);
  colors[6] = strip.Color(148,0,211);
  colors[7] = strip.Color(255,255,255);
}

void loop() {
  // Вызываем случайный эффект
  callRandomEffect();
}
