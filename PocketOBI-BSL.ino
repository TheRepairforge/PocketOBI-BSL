// SPDX-License-Identifier: PolyForm-Noncommercial-1.0.0
// Copyright (c) 2026 TheRepairForge
/*
 * PocketOBI-BSL — standalone HiKOKI MultiVolt battery reader / diagnostic.
 * The HiKOKI BSL line under the shared PocketOBI house brand (DECISIONS.md D27).
 * ESP32-C3 SuperMini + SPI TFT + EC11 encoder (CYD = dev/alt board).
 *
 * Pack I/O (protocol.cpp): the validated 3-wire complementary LIVE transport
 * is the default. Building with -DMV_CANNED=1 swaps in the S0 canned
 * stub, a real bench fixture (a BSL36A18 register dump from our own bench), so the decode -> verdict -> UI chain runs with no hardware. The bridge
 * pass-through is built in; the R1012 lockout reset (reset.cpp) is compiled in
 * only with -DMV_RESET_ENABLED=1.
 *
 * Layout: real .h/.cpp module split (DECISIONS.md D21) — protocol / decode / verdict
 * / reset / display / ui_nav / bridge, spine pocketobi_bsl.h. Verdict is its own module
 * (single source of truth, mirrored into PackScope, never re-guessed — D13/D25).
 * Built by both toolchains from this one root tree (platformio.ini src_dir = ., D14).
 *
 * HiKOKI comm interface (VALIDATED on a BSL36A18): 3-wire
 * complementary — T = RX (4.7k pull-up), LS/V = complementary TX, 9600 8N1 inverted,
 * direct 3.3 V GPIO. NEVER connect C+ / B+ to the MCU.
 *
 * Clean-room: this firmware ships FACTS only (registers, formulas, our own tables),
 * never a vendor table or name list (DECISIONS.md D26).
 */

#include "pocketobi_bsl.h"
#include "protocol.h"
#include "decode.h"
#include "verdict.h"
#include "reset.h"
#include "display.h"
#include "ui_nav.h"
#include "bridge.h"
#include "strings_ja.h"   // STRTAB_JA, only when ENABLE_JA=1
#include "strings_ko.h"   // STRTAB_KO, only when ENABLE_KO=1
#include "strings_zh.h"   // STRTAB_ZH, only when ENABLE_ZH=1
#include "strings_zh_tw.h" // STRTAB_ZH_TW, only when ENABLE_ZH_TW=1
#include "strings_vi.h"   // STRTAB_VI, only when ENABLE_VI=1
#include "strings_pl.h"   // STRTAB_PL, only when ENABLE_PL=1
#include "strings_ru.h"   // STRTAB_RU, only when ENABLE_RU=1
#include "strings_bg.h"   // STRTAB_BG, only when ENABLE_BG=1

// ---------- Hardware singletons ----------
PocketTFT tft = PocketTFT(&SPI, TFT_CS, TFT_DC, TFT_RST);
#if BOARD_HAS_TOUCH
SPIClass touchSPI(HSPI);
XPT2046_Touchscreen touch(TOUCH_CS, TOUCH_IRQ);
bool touchDown = false;
unsigned long lastTouchMs = 0;
int tcXL = TCAL_DEF_X_LEFT, tcXR = TCAL_DEF_X_RIGHT, tcYT = TCAL_DEF_Y_TOP, tcYB = TCAL_DEF_Y_BOTTOM;
#endif
#if BOARD_HAS_ENCODER
RotaryEncoder *encoder = nullptr;
long lastEncPos = 0;
bool btnPressed = false;
unsigned long lastBtnTime = 0;
bool backDown = false, backLongFired = false;
unsigned long backStart = 0;
#endif

// ---------- UI / state ----------
UiState state = SPLASH;
int lastRenderedState = -1;
int lang = LANG_EN;
const char* tr(StrId id) {   // prototype in pocketobi_bsl.h
#if ENABLE_JA
  if (lang == LANG_JA) return STRTAB_JA[id] ? STRTAB_JA[id] : STRTAB[id][LANG_EN];
#endif
#if ENABLE_KO
  if (lang == LANG_KO) return STRTAB_KO[id] ? STRTAB_KO[id] : STRTAB[id][LANG_EN];
#endif
#if ENABLE_ZH
  if (lang == LANG_ZH) return STRTAB_ZH[id] ? STRTAB_ZH[id] : STRTAB[id][LANG_EN];
#endif
#if ENABLE_ZH_TW
  if (lang == LANG_ZH_TW) return STRTAB_ZH_TW[id] ? STRTAB_ZH_TW[id] : STRTAB[id][LANG_EN];
#endif
#if ENABLE_VI
  if (lang == LANG_VI) return STRTAB_VI[id] ? STRTAB_VI[id] : STRTAB[id][LANG_EN];
#endif
#if ENABLE_PL
  if (lang == LANG_PL) return STRTAB_PL[id] ? STRTAB_PL[id] : STRTAB[id][LANG_EN];
#endif
#if ENABLE_RU
  if (lang == LANG_RU) return STRTAB_RU[id] ? STRTAB_RU[id] : STRTAB[id][LANG_EN];
#endif
#if ENABLE_BG
  if (lang == LANG_BG) return STRTAB_BG[id] ? STRTAB_BG[id] : STRTAB[id][LANG_EN];
#endif
  return STRTAB[id][lang < LANG_COUNT ? lang : LANG_EN];   // a language with no branch above: never past the table
}
const char* trEn(StrId id) { return langWide(lang) ? STRTAB[id][LANG_EN] : tr(id); }

// ---------- Settings / NVS ----------
Preferences prefs;
bool cfgFlip = false;
bool cfgBridgeAlways = true;

// ---------- Battery data + active verdict ----------
MVBatteryData bat;
Verdict verdict = V_UNKNOWN;

// ---------- Setup / loop ----------
void setup() {
  Serial.begin(115200);

#if BOARD_HAS_ENCODER
  pinMode(ENC_BTN, INPUT_PULLUP);
  pinMode(BACK_BTN, INPUT_PULLUP);
  encoder = new RotaryEncoder(ENC_B, ENC_A, RotaryEncoder::LatchMode::FOUR3);
#endif
#if BOARD_HAS_TOUCH
  touchSPI.begin(TOUCH_CLK, TOUCH_MISO, TOUCH_MOSI, TOUCH_CS);
  touch.begin(touchSPI);
  touch.setRotation(0);
#endif
#ifdef TFT_BL
  pinMode(TFT_BL, OUTPUT);
  digitalWrite(TFT_BL, HIGH);       // CYD: backlight, else the panel stays black
#endif

  SPI.begin(TFT_SCLK, -1, TFT_MOSI, TFT_CS);

  prefs.begin("pocketobi_bsl", false);
  cfgFlip = prefs.getBool("flip", false);
  cfgBridgeAlways = prefs.getBool("bridge_on", true);
  lang    = prefs.getInt("lang", LANG_EN);
  if (!langAvailable(lang)) lang = LANG_EN;   // e.g. JA saved, then a standard build flashed (D58)
#if BOARD_HAS_TOUCH
  tcXL = prefs.getInt("tcXL", TCAL_DEF_X_LEFT);  tcXR = prefs.getInt("tcXR", TCAL_DEF_X_RIGHT);   // touch calibration
  tcYT = prefs.getInt("tcYT", TCAL_DEF_Y_TOP);   tcYB = prefs.getInt("tcYB", TCAL_DEF_Y_BOTTOM);
#endif

  tft.init(240, 320);
  tft.invertDisplay(false);
  applyRotation();                    // landscape 320x240 (+ ILI9341 MADCTL if PANEL_ILI9341)

  drawSplash();
  delay(1500);

  // Run the canned/live decode + verdict once at boot so the Launcher's Battery tile
  // already has a summary to show, then land on the Launcher (same
  // as PocketOBI: a menu shell, not straight into the data). Each Launcher tile re-reads
  // on entry (ui_nav.cpp), so a stale boot read is never shown as current.
  drawSplashReading();
  if (readAllData()) verdict = computeVerdict(bat);
  state = LAUNCHER;
  render();
}

void loop() {
#if BOARD_HAS_ENCODER
  encoder->tick();
  long pos = encoder->getPosition();
  long diff = pos - lastEncPos;
  lastEncPos = pos;
  int steps = abs(diff);
  for (int i = 0; i < steps; i++) handleRotate(diff > 0 ? 1 : -1);

  bool pressed = (digitalRead(ENC_BTN) == LOW);
  if (pressed && !btnPressed && millis() - lastBtnTime > 250) {
    btnPressed = true; lastBtnTime = millis(); handleClick();
  } else if (!pressed) { btnPressed = false; }

  // BACK_BTN: short press (on release) = back, long press = home -- board_config.h's own
  // comment always promised this; the menu shell is what finally needed it, now that
  // there's a menu tree deep enough for "back" and "home" to mean different things. Same
  // pattern as PocketOBI.ino. SUPERSEDES the 2026-09-23 bench-only navNext() stand-in.
  //
  // The earlier bench-wiring caveat (V borrowing GPIO5/ENC_A, killing rotation) is RESOLVED
  // (board_config.h, 2026-09-25): V moved to GPIO8, confirmed on the bench, encoder rotation
  // works normally again. No HW inverter needed for the C3 SuperMini pinout after all.
  bool backNow = (digitalRead(BACK_BTN) == LOW);
  if (backNow && !backDown && millis() - backStart > 50) {
    backDown = true; backStart = millis(); backLongFired = false;
  } else if (backNow && backDown && !backLongFired && millis() - backStart >= BACK_LONG_MS) {
    backLongFired = true; goHome();
  } else if (!backNow && backDown) {
    backDown = false;
    if (!backLongFired) handleBack();
  }
#endif
#if BOARD_HAS_TOUCH
  serviceTouch();
#endif
  // PC bridge (DECISIONS.md D29 + its 2026-09-26 amendment): a Settings choice.
  // "Always" (default) = serviced in the background on every page, D29's original
  // behaviour; "On demand" = only while the PC Bridge page is open, PocketOBI's model.
  // serviceBridge() is a no-op read when Serial is idle (PackScope not connected).
  // While the bridge is inactive, incoming bytes are drained and DISCARDED: left in the
  // USB-CDC buffer, a request sent while the page was closed (an armed 0x11 reset
  // included) would otherwise execute minutes later, the moment the page is reopened.
  if (cfgBridgeAlways || state == PC_BRIDGE_MV) serviceBridge();
  else while (Serial.available() > 0) Serial.read();
  delay(1);
}
