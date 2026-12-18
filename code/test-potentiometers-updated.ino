/*
 * UPDATE:
 * Adjusted analog input mapping and inverted selected readings
 * to correct joystick axis orientation and potentiometer
 * rotation direction in software, avoiding physical rewiring.
 */

#include <Arduino.h>
#include <U8g2lib.h>

// =====================================
// OLED CONFIGURATION
// =====================================

U8G2_SH1107_SEEED_128X128_F_SW_I2C display(
  U8G2_R0,
  12,                 // SCL
  11,                 // SDA
  U8X8_PIN_NONE
);

// =====================================
// ANALOG INPUT CONFIGURATION
// =====================================

// Logical input order:
// Left X, Left Y, Right X, Right Y, Pot 1, Pot 2

const uint8_t analogPins[] = {
  A0, A1, A3, A2, A4, A5
};

const char* inputNames[] = {
  "Left X:",
  "Left Y:",
  "Right X:",
  "Right Y:",
  "Pot 1:",
  "Pot 2:"
};

// Inputs that need their readings inverted
const bool invertInputs[] = {
  false,  // Left X
  true,   // Left Y
  true,   // Right X
  false,  // Right Y
  true,   // Pot 1
  true    // Pot 2
};

const uint8_t inputCount = 6;

const int ADC_MAX = 16383;

int analogValues[inputCount];

// =====================================
// DISPLAY FUNCTION
// =====================================

void drawDisplay() {
  display.clearBuffer();

  display.setFont(u8g2_font_6x12_tf);
  display.setFontPosTop();

  display.drawStr(8, 3, "ANALOG TEST");
  display.drawHLine(8, 19, 112);

  for (uint8_t i = 0; i < inputCount; i++) {
    char line[24];

    snprintf(
      line,
      sizeof(line),
      "%s %5d",
      inputNames[i],
      analogValues[i]
    );

    display.drawStr(
      8,
      25 + (i * 16),
      line
    );
  }

  display.sendBuffer();
}

// =====================================
// SETUP
// =====================================

void setup() {
  // Configure ADC resolution
  analogReadResolution(14);

  // Initialize OLED
  display.begin();

  // Initialize analog readings
  for (uint8_t i = 0; i < inputCount; i++) {
    analogValues[i] = 0;
  }

  drawDisplay();
}

// =====================================
// MAIN LOOP
// =====================================

void loop() {

  // Read all six logical inputs
  for (uint8_t i = 0; i < inputCount; i++) {

    int rawValue = analogRead(analogPins[i]);

    // Invert inputs when necessary
    if (invertInputs[i]) {
      rawValue = ADC_MAX - rawValue;
    }

    analogValues[i] = rawValue;
  }

  // Update OLED
  drawDisplay();

  // Refresh every 100 ms
  delay(100);
}
