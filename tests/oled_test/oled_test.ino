// TEST 3 - OLED display (1.3 inch, I2C, SH1106)
// Wiring: VCC -> 3V3, GND -> GND, SDA -> D21, SCL -> D22
// Library: "U8g2" by olikraus
// The screen should show "OLED test OK".
// (If the screen shows garbage, make sure you use the SH1106 driver below,
//  not an SSD1306 one.)

#include <Wire.h>
#include <U8g2lib.h>
U8G2_SH1106_128X64_NONAME_F_HW_I2C
  u8g2(U8G2_R0, U8X8_PIN_NONE);

void setup() {
  Wire.begin(21, 22);       // SDA, SCL
  u8g2.begin();
  u8g2.setFont(u8g2_font_6x10_tf);
}

void loop() {
  u8g2.clearBuffer();
  u8g2.drawStr(0, 12, "OLED test OK");
  u8g2.sendBuffer();
  delay(1000);
}
