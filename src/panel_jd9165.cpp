// Guition JC1060P470: 7" 1024x600 IPS, JD9165 controller on MIPI-DSI, natively landscape (device only).
// The UI is drawn into a canvas in PSRAM that is copied to the panel's frame buffer in one go, so a half-drawn
// screen never shows.
#if defined(ARDUINO) && defined(BOARD_JC1060P470)
#include "panel.h"
#include <Arduino.h>
#include <Arduino_GFX_Library.h>
#include "jd9165_v2.h"

static const int PIN_BACKLIGHT = 23, PIN_RESET = 0;

static Arduino_Canvas* canvas = nullptr;
static bool shown = false;  // the first frame has been pushed: the backlight may come on
static int backlightPercent = 100;

static void applyBacklight() {
  uint32_t p = shown ? backlightPercent : 0;
  ledcWrite(PIN_BACKLIGHT, p * p * 1023 / 10000);  // gamma 2: the perceived brightness follows the setting
}

void panelBegin() {
  ledcAttach(PIN_BACKLIGHT, 5000, 10);  // PWM: 5 kHz, 10 bits
  ledcWrite(PIN_BACKLIGHT, 0);           // dark until the first frame is ready
  // 56 MHz pixel clock and 850 Mbps lanes: 52/750 flickers, 56/1000 gives wrong colours, 60 MHz corrupts.
  auto* dsi = new Arduino_ESP32DSIPanel(24, 136, 160, 2, 21, 12, 56000000, 850);
  Arduino_GFX* panel = new Arduino_DSI_Display(1024, 600, dsi, 0, true, PIN_RESET, v2_init, sizeof(v2_init) / sizeof(lcd_init_cmd_t));
  canvas = new Arduino_Canvas(1024, 600, panel);
  if (!canvas->begin()) Serial.println("display begin FAILED");
  canvas->fillScreen(0xFFFF);
}

void panelDraw(int x, int y, int w, int h, const uint16_t* rgb565) {
  canvas->draw16bitRGBBitmap(x, y, const_cast<uint16_t*>(rgb565), w, h);
}

void panelPresent() {
  canvas->flush();
  if (!shown) {
    shown = true;
    applyBacklight();
  }
}

void panelBacklight(int percent) {
  backlightPercent = constrain(percent, 0, 100);
  applyBacklight();
}
#endif
