#include <Arduino.h>

/*
 * LED TEST
 *
 * Tests the three status LEDs connected to the Arduino UNO Q:
 * RED    - D7 (RC Power)
 * YELLOW - D8 (RC-Drone Link)
 * BLUE   - D9 (AI Active)
 *
 * Each LED is tested individually, followed by all three
 * LEDs together. No physical rewiring is required.
 */

// =====================================
// LED PIN CONFIGURATION
// =====================================

const uint8_t LED_RED = 7;
const uint8_t LED_YELLOW = 8;
const uint8_t LED_BLUE = 9;

// =====================================
// SETUP
// =====================================

void setup() {
  pinMode(LED_RED, OUTPUT);
  pinMode(LED_YELLOW, OUTPUT);
  pinMode(LED_BLUE, OUTPUT);

  // Start with all LEDs turned off
  digitalWrite(LED_RED, LOW);
  digitalWrite(LED_YELLOW, LOW);
  digitalWrite(LED_BLUE, LOW);
}

// =====================================
// MAIN LOOP
// =====================================

void loop() {
  // Test RED LED
  digitalWrite(LED_RED, HIGH);
  delay(1000);
  digitalWrite(LED_RED, LOW);

  delay(300);

  // Test YELLOW LED
  digitalWrite(LED_YELLOW, HIGH);
  delay(1000);
  digitalWrite(LED_YELLOW, LOW);

  delay(300);

  // Test BLUE LED
  digitalWrite(LED_BLUE, HIGH);
  delay(1000);
  digitalWrite(LED_BLUE, LOW);

  delay(300);

  // Turn on all three LEDs
  digitalWrite(LED_RED, HIGH);
  digitalWrite(LED_YELLOW, HIGH);
  digitalWrite(LED_BLUE, HIGH);

  delay(2000);

  // Turn off all three LEDs
  digitalWrite(LED_RED, LOW);
  digitalWrite(LED_YELLOW, LOW);
  digitalWrite(LED_BLUE, LOW);

  delay(1000);
}
