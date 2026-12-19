#include <Arduino.h>

// ============================================================
// CRSF CONFIGURATION
// ============================================================

#define CRSF_BAUDRATE         420000
#define CRSF_FRAME_PERIOD_US  3000  // 333 Hz

#define CRSF_ADDR_MODULE       0xEE
#define CRSF_ADDR_HANDSET      0xEA
#define CRSF_ADDR_FLIGHT_CTRL  0xC8

#define CRSF_FRAMETYPE_BATTERY      0x08
#define CRSF_FRAMETYPE_LINK         0x14
#define CRSF_FRAMETYPE_RC_CHAN      0x16
#define CRSF_FRAMETYPE_DEVICE_PING  0x28
#define CRSF_FRAMETYPE_DEVICE_INFO  0x29

#define CRSF_CH_MIN 172
#define CRSF_CH_MID 992
#define CRSF_CH_MAX 1811

#define PING_INTERVAL_MS 1000

// ============================================================
// GLOBAL VARIABLES
// ============================================================

uint16_t rcChannels[16];

uint32_t lastTxMicros = 0;
uint32_t lastPingMs = 0;

struct TelemetryData {
  uint8_t uplinkRssi1 = 0;
  uint8_t uplinkLQ = 0;
  int8_t uplinkSnr = 0;
  uint8_t rfMode = 0;

  float voltage = 0.0f;
  float current = 0.0f;

  uint8_t batRemaining = 0;

  uint32_t rxPackets = 0;

  char txName[24] = "Unknown";
} telemetry;

uint8_t rxBuf[64];
uint8_t rxPos = 0;

// ============================================================
// CRC8 DVB-S2
// ============================================================

uint8_t crsfCrc8(const uint8_t *data, uint8_t len) {

  uint8_t crc = 0;

  for (uint8_t i = 0; i < len; i++) {

    crc ^= data[i];

    for (uint8_t b = 0; b < 8; b++) {

      crc = (crc & 0x80)
        ? ((crc << 1) ^ 0xD5)
        : (crc << 1);
    }
  }

  return crc;
}

// ============================================================
// HALF-DUPLEX UART CONTROL
// ============================================================

// Release D1 and enable reception on D0.
void enterReceiveMode() {

  Serial1.end();

  pinMode(1, INPUT);

  Serial1.begin(CRSF_BAUDRATE, SERIAL_8N1);

  // Release D1 after UART initialization.
  pinMode(1, INPUT);
}

// Transmit one CRSF frame, then release the shared line.
void sendCrsfFrame(const uint8_t *frame, uint8_t length) {

  // Stop reception before changing direction.
  Serial1.end();

  // Keep the shared line released before enabling TX.
  pinMode(1, INPUT);

  // Enable UART transmission.
  Serial1.begin(CRSF_BAUDRATE, SERIAL_8N1);

  Serial1.write(frame, length);

  // Wait until the last byte has physically been transmitted.
  Serial1.flush();

  // Disable UART TX and release D1.
  Serial1.end();

  pinMode(1, INPUT);

  // Restart UART reception.
  Serial1.begin(CRSF_BAUDRATE, SERIAL_8N1);

  // Keep D1 high impedance.
  pinMode(1, INPUT);
}

// ============================================================
// RC CHANNEL FRAME
// ============================================================

void sendCrsfChannels(const uint16_t ch[16]) {

  uint8_t frame[26];

  frame[0] = CRSF_ADDR_MODULE;
  frame[1] = 24;
  frame[2] = CRSF_FRAMETYPE_RC_CHAN;

  uint32_t bitBuffer = 0;
  uint8_t bitsInBuffer = 0;
  uint8_t byteIdx = 3;

  for (uint8_t i = 0; i < 16; i++) {

    uint32_t val = constrain(
      ch[i],
      CRSF_CH_MIN,
      CRSF_CH_MAX
    ) & 0x07FF;

    bitBuffer |= (val << bitsInBuffer);
    bitsInBuffer += 11;

    while (bitsInBuffer >= 8) {

      frame[byteIdx++] = bitBuffer & 0xFF;

      bitBuffer >>= 8;
      bitsInBuffer -= 8;
    }
  }

  frame[25] = crsfCrc8(&frame[2], 23);

  sendCrsfFrame(frame, sizeof(frame));
}

// ============================================================
// DEVICE PING
// ============================================================

void sendDevicePing() {

  uint8_t ping[6] = {
    CRSF_ADDR_MODULE,
    0x04,
    CRSF_FRAMETYPE_DEVICE_PING,
    CRSF_ADDR_MODULE,
    CRSF_ADDR_HANDSET,
    0x00
  };

  ping[5] = crsfCrc8(&ping[2], 3);

  sendCrsfFrame(ping, sizeof(ping));
}

// ============================================================
// INCOMING CRSF FRAME HANDLER
// ============================================================

void handleCrsfFrame(
  const uint8_t *frame,
  uint8_t totalLen
) {

  uint8_t addr = frame[0];
  uint8_t type = frame[2];

  const uint8_t *payload = &frame[3];

  // Ignore our own transmitted frames.
  if (addr == CRSF_ADDR_MODULE) {
    return;
  }

  telemetry.rxPackets++;

  if (type == CRSF_FRAMETYPE_LINK && totalLen >= 14) {

    telemetry.uplinkRssi1 = payload[0];
    telemetry.uplinkLQ = payload[2];
    telemetry.uplinkSnr = (int8_t)payload[3];
    telemetry.rfMode = payload[5];
  }

  else if (
    type == CRSF_FRAMETYPE_BATTERY &&
    totalLen >= 12
  ) {

    uint16_t rawVolts =
      (payload[0] << 8) | payload[1];

    uint16_t rawCurrent =
      (payload[2] << 8) | payload[3];

    telemetry.voltage = rawVolts / 10.0f;
    telemetry.current = rawCurrent / 10.0f;
    telemetry.batRemaining = payload[7];
  }

  else if (
    type == CRSF_FRAMETYPE_DEVICE_INFO &&
    totalLen > 8
  ) {

    uint8_t nameIdx = 0;

    // Device Info payload:
    // Destination, Source, Device name, ...

    for (
      uint8_t i = 2;
      i < (totalLen - 4) &&
      nameIdx < sizeof(telemetry.txName) - 1;
      i++
    ) {

      if (payload[i] == 0x00) {
        break;
      }

      telemetry.txName[nameIdx++] = payload[i];
    }

    telemetry.txName[nameIdx] = '\0';
  }
}

// ============================================================
// INCOMING CRSF BYTE RECEIVER
// ============================================================

void readCrsfSerial() {

  while (Serial1.available() > 0) {

    uint8_t b = Serial1.read();

    if (rxPos == 0) {

      if (
        b == CRSF_ADDR_HANDSET ||
        b == CRSF_ADDR_FLIGHT_CTRL ||
        b == CRSF_ADDR_MODULE
      ) {

        rxBuf[rxPos++] = b;
      }

      continue;
    }

    if (rxPos == 1) {

      if (b >= 2 && b <= 62) {
        rxBuf[rxPos++] = b;
      }
      else {
        rxPos = 0;
      }

      continue;
    }

    rxBuf[rxPos++] = b;

    uint8_t expectedTotalLen = rxBuf[1] + 2;

    if (rxPos >= expectedTotalLen) {

      uint8_t calculatedCrc =
        crsfCrc8(&rxBuf[2], rxBuf[1] - 1);

      uint8_t receivedCrc =
        rxBuf[expectedTotalLen - 1];

      if (calculatedCrc == receivedCrc) {

        handleCrsfFrame(
          rxBuf,
          expectedTotalLen
        );
      }

      rxPos = 0;
    }
  }
}

// ============================================================
// SETUP
// ============================================================

void setup() {

  Serial.begin(115200);

  // Initialize all 16 channels to neutral.
  for (uint8_t i = 0; i < 16; i++) {
    rcChannels[i] = CRSF_CH_MID;
  }

  // CH3: throttle minimum.
  rcChannels[2] = CRSF_CH_MIN;

  // Start in receive mode.
  enterReceiveMode();

  delay(100);

  lastTxMicros = micros();
  lastPingMs = millis();

  Serial.println("AION Nano CRSF controller test");
  Serial.println("Baud: 420000");
  Serial.println("Rate: 333 Hz");
  Serial.println("Half-duplex: enabled");
  Serial.println("CH1-CH16: neutral");
  Serial.println("CH3 throttle: minimum");
  Serial.println("Device Ping: periodic until identified");
}

// ============================================================
// MAIN LOOP
// ============================================================

void loop() {

  // 1. Read incoming telemetry.
  readCrsfSerial();

  // 2. Send Device Ping every second until identified.
  if (
    strcmp(telemetry.txName, "Unknown") == 0 &&
    millis() - lastPingMs >= PING_INTERVAL_MS
  ) {

    sendDevicePing();

    lastPingMs = millis();
  }

  // 3. Send fixed RC channels at 333 Hz.
  uint32_t now = micros();

  if (
    (uint32_t)(now - lastTxMicros) >=
    CRSF_FRAME_PERIOD_US
  ) {

    sendCrsfChannels(rcChannels);

    lastTxMicros = micros();
  }

  // 4. Print status once per second.
  static uint32_t lastPrintMs = 0;

  if (millis() - lastPrintMs >= 1000) {

    lastPrintMs = millis();

    Serial.print("TX: ");
    Serial.print(telemetry.txName);

    Serial.print(" | RX Pkts: ");
    Serial.print(telemetry.rxPackets);

    Serial.print(" | LQ: ");
    Serial.print(telemetry.uplinkLQ);
    Serial.print("%");

    Serial.print(" | RSSI: -");
    Serial.print(telemetry.uplinkRssi1);
    Serial.print(" dBm");

    Serial.print(" | VBat: ");
    Serial.print(telemetry.voltage, 1);
    Serial.println(" V");
  }
}
