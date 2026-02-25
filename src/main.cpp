#include <Arduino.h>
#include <HID-Project.h>
#include <HID-Settings.h>

// BandHelper Remote Control Settings
// RIGHT_ARROW next song
// LEFT_ARROW prev song
// DOWN_ARROW scroll down

#define BUTTON_PIN 4
int timer = 0;
bool stepOne = false;

void setup() {
  pinMode(BUTTON_PIN, INPUT_PULLUP);

  delay(2000);          // safety
  BootKeyboard.begin(); // IMPORTANT: use BootKeyboard for iPad compatibility
}

void loop() {
  static int counter = 0;
  char button = (digitalRead(BUTTON_PIN) == LOW);

  if (!button && stepOne) {
    timer++;
  }

  if (button) {
    counter++;

    if (counter > 15) {
      delay(20);
      BootKeyboard.write(KEY_DOWN_ARROW);
      timer = 0;
    }
  }

  if (!button && counter > 1 && counter < 15) {
    delay(50);
    if (stepOne && timer < 11 && timer > 0) {
      BootKeyboard.write(KEY_LEFT_ARROW);
      delay(50);
      timer = 0;
      counter = 0;
      stepOne = false;
    } else {
      stepOne = true;
      counter = 0;
    }
  }

  if (stepOne && !button && timer > 10) {
    BootKeyboard.write(KEY_RIGHT_ARROW);
    delay(50);
    timer = 0;
    counter = 0;
    stepOne = false;
  }

  BootKeyboard.releaseAll();

  if (!button && counter > 14) {
    BootKeyboard.releaseAll();
    counter = 0;
  }

  delay(50);
}