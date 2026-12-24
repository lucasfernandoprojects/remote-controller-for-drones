#include <Arduino.h>
#include <U8g2lib.h>

// =====================================================
// REMOTE CONTROLLER - TRANSMITTER
// Arduino UNO Q #1
// =====================================================

// ---------------- OLED ----------------

U8G2_SH1107_SEEED_128X128_F_SW_I2C display(
  U8G2_R0, 12, 11, U8X8_PIN_NONE
);

// ---------------- UART ----------------

#define CRSF_BAUD 420000

// ---------------- ANALOG INPUTS ----------------

#define ADC_MAX 16383

const uint8_t analogPins[6] = {
  A0, A1, A3, A2, A4, A5
};

const char* analogNames[6] = {
  "Left X",
  "Left Y",
  "Right X",
  "Right Y",
  "Pot 1",
  "Pot 2"
};

const bool invertAnalog[6] = {
  false,
  true,
  true,
  false,
  true,
  true
};

// ---------------- BUTTONS ----------------

const uint8_t buttonPins[5] = {
  2, 3, 4, 5, 6
};

const char* buttonNames[5] = {
  "Takeoff",
  "Return",
  "Alarm",
  "Record",
  "Photo"
};

// ---------------- CRSF ----------------

#define CRSF_ADDRESS_TX_MODULE 0xEE
#define CRSF_ADDRESS_HANDSET  0xEA

#define CRSF_TYPE_RC_CHANNELS 0x16
#define CRSF_TYPE_DEVICE_PING 0x28

#define CRSF_CHANNEL_COUNT 16

#define CRSF_MIN 172
#define CRSF_MID 992
#define CRSF_MAX 1811

uint16_t channels[CRSF_CHANNEL_COUNT];

// ---------------- TIMING ----------------

const uint32_t CHANNEL_INTERVAL_US = 3000;
const uint32_t PING_INTERVAL_MS = 1000;

uint32_t lastChannelTime = 0;
uint32_t lastPingTime = 0;
uint32_t lastDisplayTime = 0;
uint32_t lastDebugTime = 0;

// ---------------- CONTROL STATUS ----------------

bool buttonPressed[5];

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
// HALF-DUPLEX UART TRANSMISSION
// =====================================================

void sendCrsfFrame(const uint8_t* frame, uint8_t length) {
  Serial1.end();

  pinMode(1, INPUT);

  Serial1.begin(CRSF_BAUD, SERIAL_8N1);

  Serial1.write(frame, length);
  Serial1.flush();

  Serial1.end();
  pinMode(1, INPUT);

  Serial1.begin(CRSF_BAUD, SERIAL_8N1);
}

// =====================================================
// SEND DEVICE PING
// =====================================================

void sendDevicePing() {
  uint8_t ping[6] = {
    CRSF_ADDRESS_TX_MODULE,
    0x04,
    CRSF_TYPE_DEVICE_PING,
    CRSF_ADDRESS_TX_MODULE,
    CRSF_ADDRESS_HANDSET,
    0
  };

  ping[5] = crsfCrc8(&ping[2], 3);

  sendCrsfFrame(ping, sizeof(ping));
}

// =====================================================
// READ ANALOG INPUTS
// =====================================================

uint16_t readAnalogChannel(uint8_t index) {
  uint16_t raw = analogRead(analogPins[index]);

  if (invertAnalog[index]) {
    raw = ADC_MAX - raw;
  }

  return map(raw, 0, ADC_MAX, CRSF_MIN, CRSF_MAX);
}

// =====================================================
// READ ALL CONTROLS
// =====================================================

void readControls() {
  for (int i = 0; i < 6; i++) {
    channels[i] = readAnalogChannel(i);
  }

  for (int i = 0; i < 5; i++) {
    buttonPressed[i] = (digitalRead(buttonPins[i]) == LOW);

    channels[i + 6] =
      buttonPressed[i] ? CRSF_MAX : CRSF_MIN;
  }

  for (int i = 11; i < CRSF_CHANNEL_COUNT; i++) {
    channels[i] = CRSF_MID;
  }
}

// =====================================================
// PACK AND SEND RC CHANNELS
// =====================================================

void sendChannels() {
  uint8_t frame[26];

  frame[0] = CRSF_ADDRESS_TX_MODULE;
  frame[1] = 24;
  frame[2] = CRSF_TYPE_RC_CHANNELS;

  memset(&frame[3], 0, 22);

  for (int i = 0; i < CRSF_CHANNEL_COUNT; i++) {
    uint16_t value = constrain(
      channels[i], CRSF_MIN, CRSF_MAX
    );

    uint16_t bitIndex = i * 11;

    for (int bit = 0; bit < 11; bit++) {
      if (value & (1 << bit)) {
        uint16_t absoluteBit = bitIndex + bit;

        frame[3 + absoluteBit / 8] |=
          (1 << (absoluteBit % 8));
      }
    }
  }

  frame[25] = crsfCrc8(&frame[2], 23);

  sendCrsfFrame(frame, sizeof(frame));
}

// =====================================================
// OLED DISPLAY
// =====================================================
void updateDisplay() {
  display.clearBuffer();

  // Compact font: approximately 5 pixels wide, 7 pixels high.
  display.setFont(u8g2_font_5x7_tf);

  // Header
  display.drawStr(0, 8, "DRONE CONTROLLER");
  display.drawHLine(0, 11, 128);

  // ANALOG CONTROLS
  display.drawStr(0, 20, "ANALOG CONTROLS");

  for (int i = 0; i < 6; i++) {
    int y = 29 + i * 9;

    char line[24];

    snprintf(
      line,
      sizeof(line),
      "%-7s %4u",
      analogNames[i],
      channels[i]
    );

    display.drawStr(0, y, line);
  }

  // Separator
  display.drawHLine(0, 87, 128);

  // BUTTON STATUS
  display.drawStr(0, 96, "BUTTON STATUS");

  // Left column: buttons 1-3
  for (int i = 0; i < 3; i++) {
    int y = 106 + i * 9;

    char line[24];

    snprintf(
      line,
      sizeof(line),
      "%s:%s",
      buttonNames[i],
      buttonPressed[i] ? "ON" : "OFF"
    );

    display.drawStr(0, y, line);
  }

  // Right column: buttons 4-5
  for (int i = 3; i < 5; i++) {
    int y = 106 + (i - 3) * 9;

    char line[24];

    snprintf(
      line,
      sizeof(line),
      "%s:%s",
      buttonNames[i],
      buttonPressed[i] ? " ON" : " OFF"
    );

    display.drawStr(65, y, line);
  }

  display.sendBuffer();
}

// =====================================================
// DEBUG OUTPUT
// =====================================================

void printDebug() {
  Serial.print("Channels: ");

  for (int i = 0; i < 11; i++) {
    Serial.print(channels[i]);

    if (i < 10) {
      Serial.print(", ");
    }
  }

  Serial.println();
}

// =====================================================
// SETUP
// =====================================================

void setup() {
  Serial.begin(115200);
  delay(1000);

  Serial.println();
  Serial.println("REMOTE CONTROLLER - TX");
  Serial.println("CRSF: 420000 baud");

  analogReadResolution(14);

  for (int i = 0; i < 5; i++) {
    pinMode(buttonPins[i], INPUT_PULLUP);
  }

  display.begin();

  display.clearBuffer();
  display.setFont(u8g2_font_6x10_tf);
  display.drawStr(0, 20, "REMOTE CONTROLLER");
  display.drawStr(0, 40, "Starting...");
  display.sendBuffer();

  pinMode(0, INPUT);
  pinMode(1, INPUT);

  Serial1.begin(CRSF_BAUD, SERIAL_8N1);

  readControls();

  sendDevicePing();

  Serial.println("TX initialized.");
}

// =====================================================
// LOOP
// =====================================================

void loop() {
  uint32_t nowUs = micros();
  uint32_t nowMs = millis();

  readControls();

  if (nowUs - lastChannelTime >= CHANNEL_INTERVAL_US) {
    lastChannelTime = nowUs;
    sendChannels();
  }

  if (nowMs - lastPingTime >= PING_INTERVAL_MS) {
    lastPingTime = nowMs;
    sendDevicePing();
  }

  if (nowMs - lastDisplayTime >= 200) {
    lastDisplayTime = nowMs;
    updateDisplay();
  }

  if (nowMs - lastDebugTime >= 1000) {
    lastDebugTime = nowMs;
    printDebug();
  }

  while (Serial1.available()) {
    Serial1.read();
  }
}
