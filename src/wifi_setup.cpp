#include <Arduino.h>
#ifdef ARDUINO
#include <FS.h>  // WebServer.h (via WiFiManager) needs FS declared first
#endif
#include <WiFi.h>
#include <WiFiManager.h>
// Must come after WiFiManager: Seeed_GFX defines FS_NO_GLOBALS, which breaks WebServer.h
#include "wifi_setup.h"
#include "config.h"
#include "config_server.h"
#include "input.h"
#include "secrets.h"
#include "ui.h"

static const unsigned long JOIN_TIMEOUT_MS = 20000;
static const unsigned long PROMPT_TIMEOUT_MS = 60000;  // then retry automatically

// Where the network chosen in the setup portal is kept.
#if defined(ARDUINO) && defined(BOARD_JC1060P470)
// This board's radio is a second chip (ESP-Hosted), and there the Arduino core keeps the WiFi settings in RAM
// only: they are gone after a restart. So the panel keeps them in its own flash.
static String savedSsid(WiFiManager&) { return cfgGet("wifi_ssid"); }
static void beginSaved() { WiFi.begin(cfgGet("wifi_ssid").c_str(), cfgGet("wifi_pass").c_str()); }
static void rememberNetwork() {
  cfgSet("wifi_ssid", WiFi.SSID());
  cfgSet("wifi_pass", WiFi.psk());
}
static void forgetNetwork() {
  cfgSet("wifi_ssid", "");
  cfgSet("wifi_pass", "");
}
#else
// The WiFi library saves them itself.
static String savedSsid(WiFiManager& wm) { return wm.getWiFiIsSaved() ? wm.getWiFiSSID() : String(); }
static void beginSaved() { WiFi.begin(); }
static void rememberNetwork() {}
static void forgetNetwork() {}
#endif

static bool tryJoinSaved() {
  beginSaved();
  unsigned long t0 = millis();
  while (WiFi.status() != WL_CONNECTED && millis() - t0 < JOIN_TIMEOUT_MS) delay(200);
  return WiFi.status() == WL_CONNECTED;
}

// Returns true if the user chose to erase the stored credentials.
static bool askEraseCredentials(const String& ssid) {
  uiShowErasePrompt(ssid);
  unsigned long t0 = millis();
  while (millis() - t0 < PROMPT_TIMEOUT_MS) {
    Input in = inputPoll();
#ifdef UI_PROFILE_LCD
    if (in.gesture == G_TAP) {  // the two on-screen buttons
      int hit = uiErasePromptHit(in.x, in.y);
      if (hit == 1) return true;
      if (hit == 2) return false;
    }
#else
    if (in.gesture == G_TAP && !in.secondary) return true;  // KEY0 (green): erase
    if (in.gesture == G_TAP && in.secondary) return false;  // KEY1: retry
#endif
    delay(20);
  }
  return false;
}

// The setup hotspot is protected: a random WPA2 password, made once and kept in flash, shown on the screen
// as text and inside the "join" QR code. (An open hotspot would let anyone nearby read the home WiFi
// password you type into the setup page.)
static String hotspotPassword() {
  String p = cfgGet("ap_pass");
  if (p.length() < 8) {
    p = randomToken(10, "abcdefghjkmnpqrstuvwxyz23456789");  // no look-alike characters
    cfgSet("ap_pass", p);
  }
  return p;
}

static void showPortalScreen(WiFiManager*) { uiShowPortal(hotspotPassword()); }

bool wifiConnect() {
#if defined(ARDUINO) && defined(BOARD_JC1060P470)
  // The ESP32-P4 has no radio: WiFi goes through the board's ESP32-C6 over SDIO (clk, cmd, d0-d3, reset).
  WiFi.setPins(18, 19, 14, 15, 16, 17, 54);
#endif
  WiFi.mode(WIFI_STA);
  WiFiManager wm;
  bool ok = false;
  for (String ssid = savedSsid(wm); ssid.length(); ssid = savedSsid(wm)) {
    if (tryJoinSaved()) { ok = true; break; }
    if (askEraseCredentials(ssid)) {
      wm.resetSettings();  // falls through to the hotspot/portal below
      forgetNetwork();
      break;
    }
  }
  if (!ok) {
    wm.setAPCallback(showPortalScreen);
    ok = wm.autoConnect(AP_NAME, hotspotPassword().c_str());  // WPA2 hotspot, captive portal
    if (ok) rememberNetwork();
  }
  if (ok) {
    String ip = WiFi.localIP().toString();
    uiShowConnected(WiFi.SSID(), ip, "http://" + ip, configServerCode());
  } else {
    uiShowWifiFailed();
  }
  return ok;
}

#ifdef ARDUINO
void wifiSuspend() { WiFi.mode(WIFI_OFF); }

bool wifiResume(unsigned long timeoutMs) {
  WiFi.mode(WIFI_STA);
  beginSaved();  // the credentials saved by the setup portal
  unsigned long t0 = millis();
  while (WiFi.status() != WL_CONNECTED && millis() - t0 < timeoutMs) delay(50);
  return WiFi.status() == WL_CONNECTED;
}
#endif

void wifiEraseAndRestart() {
  uiShowWifiErased();
  delay(500);
  WiFiManager wm;
  wm.resetSettings();
  forgetNetwork();
  ESP.restart();
  while (true) delay(1000);  // ESP.restart() does not return on the device
}
