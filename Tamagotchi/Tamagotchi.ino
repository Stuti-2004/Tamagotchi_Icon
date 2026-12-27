#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include "animations.h"

const int SCREEN_W = 128;
const int SCREEN_H = 64;
const uint8_t OLED_ADDRESS = 0x3C;
const int SDA_PIN = 21;
const int SCL_PIN = 22;

Adafruit_SSD1306 display(SCREEN_W, SCREEN_H, &Wire, -1);

const Animation* current = &HAPPY;
uint8_t step = 0;
unsigned long lastChange = 0;

// How long 'n' and 'c' last before going back to happy
const unsigned long MOOD_MS = 6000;
unsigned long moodStart = 0;

void drawCurrentFrame() {
  const Frame& f = current->frames[step];
  display.clearDisplay();
  display.drawBitmap(0, f.y, f.bitmap, SCREEN_W, SCREEN_H, SSD1306_WHITE);
  display.display();
}

void setAnimation(const Animation& next) {
  current = &next;
  step = 0;
  lastChange = millis();
  drawCurrentFrame();
}

void updateAnimation() {
  if (millis() - lastChange < current->frames[step].ms) return;
  step = (step + 1) % current->count;
  lastChange = millis();
  drawCurrentFrame();
}

void updateMood() {
  if (current != &HAPPY && millis() - moodStart >= MOOD_MS) {
    setAnimation(HAPPY);
  }
}

// Type n (neutral) or c (cry) in the Serial Monitor
void readInput() {
  if (!Serial.available()) return;
  char c = Serial.read();
  if (c == 'n') {
    moodStart = millis();
    setAnimation(NEUTRAL);
  }
  if (c == 'c') {
    moodStart = millis();
    setAnimation(CRY);
  }
}

void setup() {
  Serial.begin(115200);
  Wire.begin(SDA_PIN, SCL_PIN);

  if (!display.begin(SSD1306_SWITCHCAPVCC, OLED_ADDRESS)) {
    Serial.println("Display setup failed");
    while (true) delay(1000);
  }
  // Note: begin() can succeed even if the screen isn't wired correctly

  // Brightness, 0-255. 179 is about 70% of the maximum
  display.ssd1306_command(SSD1306_SETCONTRAST);
  display.ssd1306_command(179);

  setAnimation(HAPPY);
}

void loop() {
  readInput();
  updateMood();
  updateAnimation();
}