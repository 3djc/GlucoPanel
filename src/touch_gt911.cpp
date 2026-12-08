// Capacitive touch of the Guition JC1060P470: a GT911 on I2C (device only). It reports coordinates of the
// natively landscape panel, so no mapping is needed.
#if defined(ARDUINO) && defined(BOARD_JC1060P470)
#include "touch.h"
#include <Arduino.h>
#include <Wire.h>

static const int PIN_SDA = 7, PIN_SCL = 8;
static const uint16_t REG_STATUS = 0x814E;  // bit 7: new data, low nibble: number of points
static const uint16_t REG_POINT1 = 0x8150;  // x low, x high, y low, y high
// A new report comes once per scan. Without one for this long, the finger is gone.
static const unsigned long RELEASE_AFTER_MS = 100;

static uint8_t address = 0x5D;  // 0x14 on some boards, set by the level of INT at reset

static void sendRegister(uint16_t reg) {
  Wire.beginTransmission(address);
  Wire.write(reg >> 8);
  Wire.write(reg & 0xFF);
}

static bool readRegisters(uint16_t reg, uint8_t* buf, int n) {
  sendRegister(reg);
  if (Wire.endTransmission(false) != 0) return false;
  if (Wire.requestFrom((int)address, n) != n) return false;
  for (int i = 0; i < n; i++) buf[i] = Wire.read();
  return true;
}

void touchBegin() {
  Wire.begin(PIN_SDA, PIN_SCL, 400000);
  Wire.beginTransmission(address);
  if (Wire.endTransmission() != 0) address = 0x14;
  Wire.beginTransmission(address);
  if (Wire.endTransmission() != 0) Serial.println("touch: GT911 not found");
}

TouchPoint touchPoll() {
  static TouchPoint last;
  static unsigned long lastReport = 0;
  uint8_t status = 0, p[4];
  unsigned long now = millis();
  if (readRegisters(REG_STATUS, &status, 1) && (status & 0x80)) {
    lastReport = now;
    last.down = false;
    if ((status & 0x0F) && readRegisters(REG_POINT1, p, 4)) {
      last.down = true;
      last.x = constrain(p[0] | (p[1] << 8), 0, 1023);
      last.y = constrain(p[2] | (p[3] << 8), 0, 599);
    }
    sendRegister(REG_STATUS);  // acknowledge, or the controller sends no further report
    Wire.write(0);
    Wire.endTransmission();
  } else if (last.down && now - lastReport >= RELEASE_AFTER_MS) {
    last.down = false;
  }
  return last;
}
#endif
