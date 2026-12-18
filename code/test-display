#include <Arduino.h>
#include <U8g2lib.h>

// GME128128 128x128 OLED
// SH1107 Seeed-compatible display variant
// SDA = D11
// SCL = D12

U8G2_SH1107_SEEED_128X128_F_SW_I2C display(
  U8G2_R0,
  /* clock = */ 12,
  /* data  = */ 11,
  /* reset = */ U8X8_PIN_NONE
);

void setup() {
  display.begin();

  display.clearBuffer();
  display.setFont(u8g2_font_6x12_tf);
  display.setFontPosTop();

  display.drawStr(8, 8, "OLED TEST");
  display.drawStr(8, 32, "SH1107 DRIVER");
  display.drawStr(8, 56, "128 x 128");
  display.drawFrame(0, 0, 128, 128);

  display.sendBuffer();
}

void loop() {
}
