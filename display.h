// SPDX-License-Identifier: PolyForm-Noncommercial-1.0.0
// Copyright (c) 2026 TheRepairForge
#pragma once
#include "pocketobi_bsl.h"
#include "ui_components.h"   // the shared drawing vocabulary; screens
                              // below compose from it instead of drawing tft.* directly

void drawSplash();
void drawSplashReading();
void applyRotation();     // setRotation + ILI9341 MADCTL fix-up (board_config.h PANEL_ILI9341)
uint16_t cellColor(float v);   // cell bar color by voltage — domain logic, not a shared primitive
void drawLauncher();      // 2x2 tiles: Battery / Repair / Tools / About (PocketOBI's shape)
void drawDashboard();     // state + verdict + action line 
void drawCellsBanks();    // bank-L per-cell bars + bank-H total tile (the one new widget)
void drawFaults();        // verdict + reason + action + always-present reset control + codes
void drawUsage();         // R1010 telemetry: charge count + per-tool table + work-time (S4/S9)
void drawFaultList();
void drawFaultListBody(); // rows + footer only: the scroll-step repaint, no header/fillScreen     // every Faults row, scrollable, FAULT_LIST_ROWS at a time (click on Faults)
int  faultListCount();    // number of rows the Faults page / list would show (ui_nav clamps scroll)
#define FAULT_LIST_ROWS 5
void drawToolList();      // every populated R1010 tool slot, most-used first (click on Usage)
void drawIdentity();      // model + serial + mfg date  -- the ring's 5th page
void drawDiagnoseReset(); // Repair flow step 1/3: verdict + reason + reset confidence
void drawConfirmReset();
void drawResetBusy(int attempt, int total, bool full);   // while resetLockout() runs; also its progress callback  // Repair flow step 2/3: confirm before resetLockout()
void drawResetResult();   // Repair flow: before/after broken-mask + verdict
void resetResultCapture(); // at the end of a run: what drawResetResult() shows under it (#94 B3)
void drawTools();         // Tools list: PC Bridge / Debug / Settings
void drawSettings();      // Flip screen / language / (CYD) calibrate touch
void drawPcBridge();      // bridge status page (always-on in the background, D29)
void drawDebugRaw();      // raw register dump for the bench
void drawAbout();
void drawAboutEggBody();    // repaint just the egg line area (turn on About -- no full-screen flash)
void aboutEggShuffle();     // new random order of the egg lines (on each About entry)
extern const int ABOUT_EGG_N;         // logo + name + version, no protocol credit (D27), no QR
void drawCommError();     // readAllData() failed — no pack / no response
void render();
#if BOARD_HAS_TOUCH
int  touchHit(UiState s, int sx, int sy);   // CYD: the item a tap selects (-1 = none), geometry owned by display.cpp
#endif
void redrawSelection(int prev, int cur);   // list cursor moved: repaint just those two items            // dispatch on `state`
