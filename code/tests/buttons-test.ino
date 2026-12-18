#include <Arduino.h>
#include <U8g2lib.h>

// =====================================
// OLED CONFIGURATION
// =====================================

// Confirmed working OLED driver:
// SH1107 Seeed-compatible 128x128
// SDA = D11
// SCL = D12

U8G2_SH1107_SEEED_128X128_F_SW_I2C display(
  U8G2_R0,
  12,                 // SCL
  11,                 // SDA
  U8X8_PIN_NONE       // Reset
);

// =====================================
// BUTTON CONFIGURATION
// =====================================

const uint8_t buttonPins[] = {
  2,  // Button 1
  3,  // Button 2
  4,  // Button 3
  5,  // Button 4
  6   // Button 5
};

const uint8_t buttonCount = 5;

const unsigned long debounceDelay = 30;

// Button states
bool buttonState[buttonCount];
bool lastReading[buttonCount];

unsigned long lastDebounceTime[buttonCount];

// =====================================
// OLED DISPLAY FUNCTION
// =====================================

void drawDisplay() {

  display.clearBuffer();
  display.setFont(u8g2_font_6x12_tf);
  display.setFontPosTop();

  // Header
  display.drawStr(8, 8, "BUTTON TEST");

  // Separator
  display.drawHLine(8, 23, 112);

  // Button status
  for (uint8_t i = 0; i < buttonCount; i++) {

    char line[24];

    snprintf(
      line,
      sizeof(line),
      "Button %d: %s",
      i + 1,
      buttonState[i] ? "ON" : "OFF"
    );

    display.drawStr(
      8,
      32 + (i * 17),
      line
    );
  }

  display.sendBuffer();
}

// =====================================
// SETUP
// =====================================

void setup() {

  // Initialize buttons
  for (uint8_t i = 0; i < buttonCount; i++) {
    pinMode(buttonPins[i], INPUT_PULLUP);
    bool reading = digitalRead(buttonPins[i]);
    buttonState[i] = (reading == LOW);
    lastReading[i] = reading;
    lastDebounceTime[i] = 0;
  }

  // Initialize OLED
  display.begin();
  drawDisplay();
}

// =====================================
// MAIN LOOP
// =====================================

void loop() {
  bool displayNeedsUpdate = false;
  for (uint8_t i = 0; i < buttonCount; i++) {
    bool reading = digitalRead(buttonPins[i]);
    // Detect electrical state change
    if (reading != lastReading[i]) {
      lastDebounceTime[i] = millis();
      lastReading[i] = reading;
    }
    
    // Confirm stable state
    if (millis() - lastDebounceTime[i] >= debounceDelay) {
      bool newState = (reading == LOW);
      if (newState != buttonState[i]) {
        buttonState[i] = newState;
        displayNeedsUpdate = true;
      }
    }
  }

  // Refresh OLED only when a button changes state
  if (displayNeedsUpdate) {
    drawDisplay();
  }
}
