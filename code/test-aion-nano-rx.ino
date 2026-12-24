#include <Arduino.h>
#include <string.h>

// =====================================================
// REMOTE CONTROLLER - RECEIVER
// Arduino UNO Q #2
// =====================================================

#define CRSF_BAUD 420000

#define CRSF_TYPE_RC_CHANNELS 0x16

#define CRSF_CHANNEL_COUNT 16
#define CHANNEL_BUFFER_SIZE 128

#define CRSF_CENTER 992
#define CRSF_MIN 172
#define CRSF_MAX 1811

// Joystick deadzone.
#define JOYSTICK_DEADZONE 120

// Potentiometer reporting threshold.
#define POT_CHANGE_THRESHOLD 40

// =====================================================
// CHANNEL NAMES
// =====================================================

const char* joystickNames[4] = {
  "Left joystick X",
  "Left joystick Y",
  "Right joystick X",
  "Right joystick Y"
};

const char* buttonNames[5] = {
  "Takeoff/Land",
  "Return Home",
  "Alarm",
  "Record",
  "Photo"
};

const char* potNames[2] = {
  "Potentiometer 1",
  "Potentiometer 2"
};

// =====================================================
// CRSF BUFFER AND CHANNEL DATA
// =====================================================

uint8_t frameBuffer[CHANNEL_BUFFER_SIZE];
uint16_t bufferPosition = 0;

uint16_t channels[CRSF_CHANNEL_COUNT];

uint16_t previousPotValues[2];

bool buttonStates[5];
bool joystickInitialized[4];
bool buttonInitialized[5];
bool potInitialized[2];

int8_t joystickDirections[4] = {
  0, 0, 0, 0
};

uint32_t totalBytes = 0;
uint32_t rcFrames = 0;
uint32_t otherFrames = 0;
uint32_t invalidFrames = 0;

uint32_t lastStatsTime = 0;

// =====================================================
// CRC8 DVB-S2
// =====================================================

uint8_t crsfCrc8(const uint8_t* data, uint8_t length) {
  uint8_t crc = 0;

  for (uint8_t i = 0; i < length; i++) {
    crc ^= data[i];

    for (uint8_t bit = 0; bit < 8; bit++) {
      if (crc & 0x80) {
        crc = (crc << 1) ^ 0xD5;
      } else {
        crc <<= 1;
      }
    }
  }

  return crc;
}

// =====================================================
// REMOVE BYTES FROM BUFFER
// =====================================================

void removeBytes(uint16_t count) {
  if (count >= bufferPosition) {
    bufferPosition = 0;
    return;
  }

  memmove(
    frameBuffer,
    frameBuffer + count,
    bufferPosition - count
  );

  bufferPosition -= count;
}

// =====================================================
// DECODE 16 CRSF CHANNELS
// =====================================================

void decodeChannels(
  const uint8_t* payload,
  uint16_t outputChannels[CRSF_CHANNEL_COUNT]
) {
  for (int i = 0; i < CRSF_CHANNEL_COUNT; i++) {
    uint16_t bitIndex = i * 11;

    uint8_t byteIndex = bitIndex / 8;
    uint8_t bitOffset = bitIndex % 8;

    uint32_t value =
      (uint32_t)payload[byteIndex] |
      ((uint32_t)payload[byteIndex + 1] << 8) |
      ((uint32_t)payload[byteIndex + 2] << 16);

    outputChannels[i] =
      (value >> bitOffset) & 0x07FF;
  }
}

// =====================================================
// JOYSTICK DIRECTION
//
// -1 = negative direction
//  0 = neutral
// +1 = positive direction
// =====================================================

int8_t getJoystickDirection(uint16_t value) {
  if (value < CRSF_CENTER - JOYSTICK_DEADZONE) {
    return -1;
  }

  if (value > CRSF_CENTER + JOYSTICK_DEADZONE) {
    return 1;
  }

  return 0;
}

// =====================================================
// PRINT JOYSTICK EVENTS
// =====================================================

void processJoystick(int index, uint16_t value) {
  int8_t newDirection = getJoystickDirection(value);

  if (!joystickInitialized[index]) {
    joystickDirections[index] = newDirection;
    joystickInitialized[index] = true;

    return;
  }

  if (newDirection == joystickDirections[index]) {
    return;
  }

  joystickDirections[index] = newDirection;

  Serial.print(joystickNames[index]);
  Serial.print(": ");

  if (newDirection == 0) {
    Serial.println("RELEASED (centered)");
  } else {
    const char* direction;

    if (index == 0 || index == 2) {
      direction = (newDirection > 0) ? "RIGHT" : "LEFT";
    } else {
      direction = (newDirection > 0) ? "UP" : "DOWN";
    }

    Serial.print("MOVED ");
    Serial.print(direction);
    Serial.print(" | Value: ");
    Serial.println(value);
  }
}

// =====================================================
// PRINT POTENTIOMETER EVENTS
// =====================================================

void processPotentiometer(int index, uint16_t value) {
  if (!potInitialized[index]) {
    previousPotValues[index] = value;
    potInitialized[index] = true;

    return;
  }

  int difference =
    (int)value - (int)previousPotValues[index];

  if (abs(difference) >= POT_CHANGE_THRESHOLD) {
    Serial.print(potNames[index]);
    Serial.print(": ");

    Serial.print(difference > 0 ? "INCREASED" : "DECREASED");

    Serial.print(" | Value: ");
    Serial.println(value);

    previousPotValues[index] = value;
  }
}

// =====================================================
// PRINT BUTTON EVENTS
// =====================================================

void processButton(int index, uint16_t value) {
  bool pressed = value > 1200;

  if (!buttonInitialized[index]) {
    buttonStates[index] = pressed;
    buttonInitialized[index] = true;

    return;
  }

  if (pressed == buttonStates[index]) {
    return;
  }

  buttonStates[index] = pressed;

  Serial.print(buttonNames[index]);
  Serial.print(" button ");

  Serial.println(pressed ? "PRESSED" : "RELEASED");
}

// =====================================================
// PROCESS ALL CHANNELS
// =====================================================

void processControls() {
  // CH1-CH4: Joysticks.
  for (int i = 0; i < 4; i++) {
    processJoystick(i, channels[i]);
  }

  // CH5-CH6: Potentiometers.
  for (int i = 0; i < 2; i++) {
    processPotentiometer(i, channels[i + 4]);
  }

  // CH7-CH11: Buttons.
  for (int i = 0; i < 5; i++) {
    processButton(i, channels[i + 6]);
  }
}

// =====================================================
// PROCESS VALID CRSF FRAME
// =====================================================

void processFrame() {
  uint8_t frameType = frameBuffer[2];

  if (
    frameType == CRSF_TYPE_RC_CHANNELS &&
    frameBuffer[1] == 24
  ) {
    decodeChannels(&frameBuffer[3], channels);

    rcFrames++;

    processControls();
  } else {
    otherFrames++;
  }
}

// =====================================================
// PARSE INCOMING CRSF DATA
// =====================================================

void parseIncomingBytes() {
  while (bufferPosition >= 2) {
    uint8_t frameLength = frameBuffer[1];

    if (frameLength < 2 || frameLength > 62) {
      invalidFrames++;
      removeBytes(1);
      continue;
    }

    uint16_t frameSize = frameLength + 2;

    if (bufferPosition < frameSize) {
      return;
    }

    uint8_t expectedCrc =
      crsfCrc8(&frameBuffer[2], frameLength - 1);

    uint8_t receivedCrc =
      frameBuffer[frameSize - 1];

    if (expectedCrc == receivedCrc) {
      processFrame();
      removeBytes(frameSize);
    } else {
      invalidFrames++;
      removeBytes(1);
    }
  }
}

// =====================================================
// READ UART
// =====================================================

void readReceiver() {
  while (Serial1.available() > 0) {
    uint8_t incoming = Serial1.read();

    totalBytes++;

    if (bufferPosition >= CHANNEL_BUFFER_SIZE) {
      removeBytes(1);
    }

    frameBuffer[bufferPosition++] = incoming;

    parseIncomingBytes();
  }
}

// =====================================================
// PRINT STATISTICS
// =====================================================

void printStatistics() {
  uint32_t now = millis();

  if (now - lastStatsTime >= 2000) {
    lastStatsTime = now;

    Serial.println();
    Serial.println("----- RX STATISTICS -----");

    Serial.print("Bytes: ");
    Serial.println(totalBytes);

    Serial.print("Valid RC frames: ");
    Serial.println(rcFrames);

    Serial.print("Other frames: ");
    Serial.println(otherFrames);

    Serial.print("Invalid frames: ");
    Serial.println(invalidFrames);

    Serial.println("-------------------------");
  }
}

// =====================================================
// SETUP
// =====================================================

void setup() {
  Serial.begin(115200);
  delay(1000);

  Serial.println();
  Serial.println("================================");
  Serial.println("REMOTE CONTROLLER - RX");
  Serial.println("AION NANO RX");
  Serial.println("CRSF: 420000 baud");
  Serial.println("================================");

  pinMode(0, INPUT);
  pinMode(1, INPUT);

  Serial1.begin(CRSF_BAUD, SERIAL_8N1);

  memset(frameBuffer, 0, sizeof(frameBuffer));
  memset(channels, 0, sizeof(channels));

  Serial.println("Listening for CRSF frames...");
}

// =====================================================
// LOOP
// =====================================================

void loop() {
  readReceiver();
  printStatistics();
}
