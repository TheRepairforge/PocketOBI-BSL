// SPDX-License-Identifier: PolyForm-Noncommercial-1.0.0
// Copyright (c) 2026 TheRepairForge
#pragma once
// PocketOBI-BSL shared spine (mirrors the Makita PocketOBI's pocketobi.h, DECISIONS.md
// D21/D26): library includes, shared constants, types, and extern declarations of the
// globals defined across the modules. Every .cpp includes this first, so each
// definition gets external linkage from the extern decls below.
//
// PocketOBI-BSL = the HiKOKI BSL (MultiVolt) firmware line under the shared PocketOBI
// house brand (DECISIONS.md D27). Own repo/line, shares only the bridge contract +
// verdict IDEAS with the Makita PocketOBI, never protocol code (REPO_MAP.md "Firmware:
// two lines, not one"). Internal token "MV" = the MultiVolt protocol / gammeId 4 only.
#include <Arduino.h>
#include <SPI.h>
#include <string.h>
#include <Adafruit_GFX.h>
#include <Adafruit_ST7789.h>
#include <RotaryEncoder.h>
#include <Preferences.h>
#include "board_config.h"
#include "cjk_config.h"   // ENABLE_CJK (D19/D41); before strings_i18n.h
#include "strings_i18n.h"
#include "cjk_render.h"   // PocketTFT (the display type), LANG_AVAIL, txtW() (D19/D33/D41/D58)
#if BOARD_HAS_TOUCH
#include <XPT2046_Touchscreen.h>
#endif

// ---------- Firmware version (see CHANGELOG.md) ----------
// The numeric triplet is the single source of truth reported by the PC bridge
// (interface-version query); keep FW_VERSION consistent with it.
#define FW_VER_MAJOR 1
#define FW_VER_MINOR 2
#define FW_VER_PATCH 0
#define FW_VERSION "1.2.0"

// Companion-app compatibility-contract version. Shared with PocketOBI (the one
// real cross-brand interface, DECISIONS.md D25): the bridge opcode 0x02 answers
// [PROTOCOL_VERSION, gammeId, cellCount] so the Desk routes to the right decoder.
#define PROTOCOL_VERSION 2
// HiKOKI MultiVolt gamme id, claimed in the bridge contract (reserved D18, D26).
// Reserved codes: 1 = LXT, 2 = XGT, 3 = M18, 4 = MV (HiKOKI MultiVolt).
#define GAMME_MV 4

// Set to 1 to trace the live HiKOKI transport (wake, raw frames, checksum) over
// serial (diagnostic, ported convention from PocketOBI's COMM_DEBUG). IMPORTANT:
// keep this 0 now that the bridge is wired up and calling serviceBridge()
// every loop() — the debug prints share the USB serial port and would corrupt
// the binary protocol PackScope expects. Flip back to 1 only for a bench session
// with the bridge idle (PackScope not connected), and revert before testing S5.
#ifndef COMM_DEBUG
#define COMM_DEBUG 0
#endif

// ---------- Colours and structure: generated from design/tokens.json (D43, adopted v2.5 M3) ----------
// The palette block `bsl` holds the values this file used to carry by hand (S10.6 doc palette, HiKOKI
// green accent, COL_CYAN/COL_HEAD aliases); ui_theme.h holds HEADER_H/FOOTER_H and every other size.
#include "ui_palette.h"
#include "ui_theme.h"
#define BACK_LONG_MS 600   // BACK_BTN long-press threshold -> goHome() (PocketOBI's convention)
#if BOARD_HAS_TOUCH
// CYD touch calibration (PocketOBI's model): the raw XPT2046 reading at each screen edge, used by
// mapTouch(). Defaults measured on the CYD (same board and panel as PocketOBI's CYD build); Settings >
// Calibrate touch overwrites them in NVS (keys tcXL/tcXR/tcYT/tcYB).
#define TCAL_DEF_X_LEFT   3765   // raw Y at screen x=0   (left edge)
#define TCAL_DEF_X_RIGHT   235   // raw Y at screen x=319 (right edge)
#define TCAL_DEF_Y_TOP     415   // raw X at screen y=0   (top edge)
#define TCAL_DEF_Y_BOTTOM 3751   // raw X at screen y=239 (bottom edge)
#define TOUCH_Z_MIN 300          // reject ghost / very-light touches below this pressure
#endif

// ---------- UI state ----------
// The full PocketOBI menu shape, not just the first 4-page ring.
// LAUNCHER (2x2 tiles) -> Battery (the S4 ring, Dashboard->Cells/Banks->Faults->Usage->Identity,
// wrap) / Repair (a dedicated confirm+result flow around the same
// resetLockout() the Faults page used to trigger inline) / Tools (a list: PC Bridge /
// Debug / Settings) / About. Mirrors PocketOBI/pocketobi.h's enum shape (ui_nav.cpp's
// activate()/handleBack()/goHome() port the same state machine).
enum UiState {
  SPLASH, LAUNCHER,
  DASHBOARD, CELLS_BANKS, FAULTS, USAGE, IDENTITY,  // the Battery ring (tile 0)
  DIAGNOSE_RESET_MV,                         // Repair flow step 1/3: verdict/reason/confidence
  CONFIRM_RESET_MV, RESET_RESULT_MV,         // Repair flow steps 2-3/3 — around resetLockout()
  TOOLS_MV,                                  // tile 2's list
  PC_BRIDGE_MV, DEBUG_RAW_MV, SETTINGS_MV,   // Tools list entries
  ABOUT_MV,                                  // tile 3
  TOOL_LIST_MV,                              // Usage click: every R1010 tool slot
  FAULT_LIST_MV,                             // Faults click: every fault row, scrollable
  COMM_ERROR_MV,
  UI_STATE_COUNT
};

// Four-state verdict (DECISIONS.md D3/D28).
// V_SUSPECT (D28) is the soft tier the rich HiKOKI error codes feed: a transient/
// uncertain code (temp, over-current, unbalance, over-charge-1, sensor, broken-flag)
// on a pack the LIVE MEASUREMENT reads clean -> "investigate / re-read", never a false
// HEALTHY nor an over-confident FAULT. A candidate false lockout stays V_REPAIRABLE
// (the mask governs), not SUSPECT. V_UNKNOWN = not read yet. Order = severity (used by
// verdictColor and any prototype pass): UNKNOWN < HEALTHY < REPAIRABLE < SUSPECT < FAULT.
enum Verdict { V_UNKNOWN, V_HEALTHY, V_REPAIRABLE, V_SUSPECT, V_FAULT };

// ---------- Cell diagnostic thresholds ----------
// Same Li-ion cells as Makita, so the thresholds transfer (
// DECISIONS.md D13). PROVISIONAL until healthy MV packs accumulate on the bench.
#define CELL_V_DEAD  2.0f   // below this a cell is genuinely dead/unrecoverable -> FAULT
#define CELL_V_MIN   2.5f   // healthy minimum; [DEAD,MIN) = recoverable over-discharge
#define CELL_V_MAX   4.2f   // bar scale full
#define CELL_V_CRIT  3.0f   // bar colour: critical
#define DIFF_WARN    0.15f  // imbalance: warn
#define DIFF_BAD     0.30f  // imbalance spread -> FAULT
// D85: bank L vs bank H, per-cell average, on an UNLOCKED pack -> SUSPECT (CHECK). 0.06 V a cell is
// 0.30 V across the 5S banks; bench (2026-11-22/23): healthy packs 15-180 mV, one with a real bank fault 609 mV.
#define DIFF_BANK_CHECK 0.06f

// A cell reading ~0 V while its bank voltage is normal = a dead cell (or a broken
// sense line). On this fixture pack the 5th bank-L cell reads 0 mV — the tool
// already sees the fault (bench, 2026-09-15).

// ---------- Battery data (HiKOKI two-bank model) ----------
// 36 V MultiVolt = two 5S banks. ONLY bank L exposes its 5 cells; bank H is a
// TOTAL ONLY (no per-cell data) — a layout case Makita does not have. 18 V line
// = a single bank.
struct MVBatteryData {
  bool     valid   = false;   // a decode ran and produced usable values
  bool     canned  = false;   // filled from the S0 bench fixture, not a live pack
  uint8_t  modelId = 0;       // R1001[3] model id (2 = BSL36A18 on the fixture)
  uint8_t  swVersion = 0;     // R1001[4] BMS firmware version -- a real per-unit fact,
                              // decoded but never shown until now (Identity's old
                              // "Device ID" field was a duplicate of modelId)
  char     model[12];         // public product name from the model id (decode.cpp modelName, D26)
  bool     is18V   = false;   // true = single bank (18 V line); false = 36 V dual-bank

  // Bank L — per-cell exposed
  uint8_t  cellCountL = 5;
  float    cellL[5];          // V; a 0.000 V cell = dead
  float    bankLV = 0;        // V (R1004[5]; = sum of its 5 cells, an integrity check)

  // Bank H — total only (no per-cell data available)
  float    bankHV = 0;        // V (R1004[11])

  float    packV = 0;         // 18 V: bankH; 36 V: bankL + bankH
  float    cellSpreadL = 0;   // max-min across the exposed bank-L cells (V)

  // One temperature, C: R1004[12,13] = (-1)^sign x magnitude. R1004[14,15] carry the same value
  // again, not a second sensor.
  float    tempC = 0;
  // Live current, signed: R1004[4] = |current|, negative when R1004[3] = 1 (discharge). Raw units
  // (probably mA, scale not bench-pinned). Debug/raw and the bridge only, never a verdict input.
  long     currentRaw = 0;
  // The pack's OWN fault-LED pattern, as the BMS currently reports it (R1004[16]) --
  // read-only telemetry, unlike Makita's LEDS_ON/OFF_CMD which actively
  // command the pack's LEDs. No such WRITE is known for HiKOKI (the tool-side F006 LEDTime
  // field is config for the TOOL, not a battery command) -- kept here as a bench cross-check value, Debug/raw only, never a verdict
  // input (raw register facts, D13).
  uint8_t  ledCode = 0;
  uint16_t chargeCount = 0;        // R1010[3]

  // --- R1010 per-tool usage: the richer telemetry HiKOKI exposes over
  // Makita (S4 point 7). IDs at R1010[16..25], counts at [26..35]. A tool ID is an INDEX
  // into a vendor tool table (NOT shipped — clean-room D26), so the
  // firmware surfaces the RAW id + count only; names resolve in PackScope. Fixture: two
  // populated tools (id 10088 -> 1537, id 10004 -> 1519).
  uint16_t toolId[10]    = {0};
  uint16_t toolCount[10] = {0};
  uint8_t  toolUsageCount = 0;     // number of populated (nonzero-id) tool slots

  // --- R1010 work-time totals: wake time + time actually driving a tool, split
  // by bank/mode (36V / 18V brushless / 18V brush) — a structural fact from the register
  // map, each a (h,m,s) triplet, stored here
  // as whole seconds. HiKOKI exposes this, Makita does not ("richer telemetry"
  // point) — shown on the Usage page.
  uint32_t wakeTimeS = 0;          // R1010[4,5,6]
  uint32_t workTime36S = 0;        // R1010[7,8,9]
  uint32_t workTime18BrushlessS = 0; // R1010[10,11,12]
  uint32_t workTime18BrushS = 0;   // R1010[13,14,15]

  bool     fuseBlown = false;      // R1004[25] > 0: the fuse FLAG; not proof of a blown fuse (#90)
  uint8_t  brokenMask = 0;         // R1004[20] live lockout/broken flag (0x80 = locked)
  // Any live lock byte other than R1004[20] set (lockFlags[] below, index 3 excepted).
  bool     lockOther = false;
  // The live lock fingerprint, in register order: lockFlags[0..5] = R1004[17..22] (R1004[18] b0,
  // seen on unlocked packs, masked out), lockFlags[6] = R1016[69] (0 when R1016 does not answer).
  // Every set bit is named on the Faults page and judged by the verdict (verdict.cpp).
  uint8_t  lockFlags[7] = {0};
  // The pack's own lock state from the fingerprint and the model's lock mask (mvPackLocked): on the
  // 2026-11-22 bench it matched the pack's blinking fault LEDs on every battery read. Display only.
  bool     lockedFw = false;
  // The maker's per-model "broken" mask over the fingerprint (mvMakerBroken): shown as a line of
  // its own, never the verdict. makerKnown = false when no mask is known for the model.
  bool     makerBroken = false;
  bool     makerKnown = false;

  // State-of-charge ESTIMATE (%) from the 5S bank voltage (mvSocPct); -1 = not computed.
  float    socPct = -1;

  // The fault snapshot in R1016[3..24]: the pack's state at the first qualifying logged event
  // since the last re-arm (a reset re-arms it), not the live reading and not the latest event.
  // R1016[3] current sign, [4] |current|, [5] bank L, [6..10] its cells, [11] bank H, [12,13]
  // temperature, [16..21] the six lock bytes (R1004[17..22] order, raw), [22,23] IO-detect,
  // [24] fuse. storedValid = a reading is held (bank L > 0); tripValid = a lock byte is set.
  // Display only, never a verdict input.
  bool     storedValid = false;
  bool     answered1016 = false;  // R1016 answered with its 69+ fields on this read
  float    storedBankLV = 0, storedBankHV = 0, storedTempC = 0;
  float    storedCellL[5] = {0};
  long     storedCurrentRaw = 0;  // signed, same convention as currentRaw
  bool     tripValid = false;
  uint8_t  tripFlags[6] = {0};    // R1016[16..21]
  uint8_t  tripIo[2] = {0};       // R1016[22,23]
  bool     tripFuse = false;      // R1016[24] > 0

  // --- F5 honest-limit seam ---
  // A broken-mask flag is only a CANDIDATE false lockout until a reset is tried: on
  // first read a set mask (with healthy, balanced cells) -> V_REPAIRABLE; a flag that
  // SURVIVES a reset + power-cycle + re-read is a real fault -> V_FAULT (rule 5). That
  // survives-a-reset test can only run on the bench: the reset module (reset.cpp)
  // sets this true after an applied reset failed to clear the LIVE R1004 mask. At S0/
  // bring-up no reset runs, so it stays false and a set mask is a repairable candidate
  // — the verdict is unchanged. This is the declared interface; validation is S6.
  bool     maskSurvivedReset = false;

  // --- Error registers (S2: R1003 log + R1009 history; S3: family binding, §6) ---
  // The R1003 codes [9..18] are INDICES into the pack's 255-entry error table (NOT
  // shipped — clean-room D26). The firmware keeps the raw index
  // AND classifies it into OUR OWN family (errclass.*, by range):
  //   criticalOverCharge = an over-charge / over-voltage code (MVF_OVERCHARGE) -> a
  //     non-recoverable fault + the pre-reset warning;
  //   codeFault   = any FAULT-class code present (over-charge/voltage or internal short);
  //   codeSuspect = any SUSPECT-class code (temp/over-current/unbalance/over-charge-1/
  //     sensor/broken-flag) -> V_SUSPECT when the measurement is clean (§6, D28);
  //   faultFam / suspectFam = the dominant family driving each, for the reason string.
  // Recoverable codes (over-discharge, partial charge) are INFO: display only, no tier.
  bool     criticalOverCharge = false;
  bool     codeFault   = false;
  bool     codeSuspect = false;
  uint8_t  faultFam    = 0;        // MvErrFamily driving codeFault (0 = MVF_NONE)
  uint8_t  suspectFam  = 0;        // MvErrFamily driving codeSuspect
  uint16_t errorCode[10] = {0};    // R1003 numData[9..18] (0 = empty slot)
  uint8_t  errorFam[10]  = {0};    // our MvErrFamily per captured code (Faults page)
  uint8_t  errorCodeCount = 0;     // number of nonzero codes captured above
  bool     hasErrorHistory = false;// R1009: any cumulative error counter nonzero (display)

  // --- R1009 grouped lifetime counters  ---
  // Each of R1009's ~30 counter slots has a known meaning (a structural fact, not vendor
  // label text) -- grouped here
  // into OUR OWN six categories (same "derive a fact, ship our own label" method as
  // errclass, D28) rather than 16+ raw numbers on a 320x240 panel. Cross-checked against
  // both bench packs' known R1003/physical state and found consistent (decode.cpp's R1009
  // block has the full reasoning) -- not a live single-event trigger test, so still display
  // enrichment only, by design (life-history context, not instant diagnosis) as much as by
  // confidence. Faults keeps its single "history logged" summary line; the full breakdown
  // is Debug/raw only.
  uint16_t histOverChargeCount   = 0;  // idx3
  uint16_t histOverDischargeCount = 0; // idx7..11 (x5), summed
  uint16_t histOverCurrentCount  = 0;  // idx6,12,13,14,15 (charging + the 4 discharge modes), summed
  uint16_t histHighTempCount     = 0;  // idx4,16,17..20 (charging/discharging + gradient x4), summed
  uint16_t histUnbalanceCount    = 0;  // idx5,21,27,28,29,30 (charge/discharge/voltage x2/extreme/temp), summed
  uint16_t histDetectErrCount    = 0;  // idx22..26 (current/cellV/VIN12/thermistor/H-bank), summed

  uint8_t  mfgY = 0, mfgM = 0, mfgD = 0;  // from R1001 date fields (best-effort)
  char     serial[16] = {0};       // R1001[9..14]: AAMMJJ + 3 more 2-digit fields (12 digits)
};

// ---------- Old-protocol pack data (BSL14/18/36 non-MultiVolt) ----------
// A DIFFERENT frame + field set from the New two-bank model: no live cell/temp data,
// only identity + lifetime counters + a diagnostic result.
// *** SPEC-ONLY / BENCH-PENDING ***:
// no Old pack has ever been read here (the button-less BSL1850 is PARKED — a wake
// wall), so decodeOldFrame() is written from the spec but is NOT
// tied out and NOT wired to a live transport (S1 reads New only). Kept ready for the
// day an Old pack is woken (e.g. a button-equipped Old pack).
struct OldBatteryData {
  bool     valid = false;
  char     model[12] = {0};        // BSL{v}{cap}{note} from data[3]/[8]/[31]
  char     serial[16] = {0};       // data[16..21] (2 digits each, 12-digit serial)
  uint8_t  mfgY = 0, mfgM = 0, mfgD = 0;   // 2000+data[16] / data[17] / data[18]
  uint16_t chargeCount   = 0;      // 256*data[38]+data[39]
  uint16_t overDischarge = 0;      // 256*data[40]+data[41]
  uint16_t overCharge    = 0;      // 256*data[44]+data[45]
};

// ===================== extern globals =====================
// Hardware singletons (defined in PocketOBI-BSL.ino)
extern PocketTFT tft;
#if BOARD_HAS_TOUCH
extern SPIClass touchSPI;
extern XPT2046_Touchscreen touch;
extern bool touchDown;
extern unsigned long lastTouchMs;
extern int tcXL, tcXR, tcYT, tcYB;   // touch calibration (NVS), see mapTouch()
#endif
#if BOARD_HAS_ENCODER
extern RotaryEncoder *encoder;
extern long lastEncPos;
extern bool btnPressed;
extern unsigned long lastBtnTime;
extern bool backDown, backLongFired;
extern unsigned long backStart;
#endif

// UI / navigation state (PocketOBI-BSL.ino)
extern UiState state;
extern int lastRenderedState;
extern int lang;
extern int launcherIndex, toolIndex, settingsIndex;
extern int faultScroll;   // first visible row of FAULT_LIST_MV
// About easter egg (same mechanic as PocketOBI's): 0 = normal About; n = n-th line shown
// (turn to advance); past the last line = the mock Guru Meditation crash.
extern int aboutEgg;
extern bool aboutCrashDrawn;
extern const int toolCount;
extern const int settingsCount;
// Repair flow (CONFIRM_RESET_MV -> RESET_RESULT_MV): the broken/lockout mask
// (R1004[20]) before/after the attempt, whether it was cleared, and the attempt's
// ResetStatus (reset.h) so the Result screen names the real outcome (no pack, nothing
// to clear...) — same before/after-result idiom as PocketOBI's resetLockedBefore/After.
extern uint8_t resetMaskBefore, resetMaskAfter;
extern bool resetApplied;
extern uint8_t resetStatus;
// What the Result screen says under the run, taken when the run ends (#94 B3): the verdict of the
// pack as read after the run (V_UNKNOWN when nothing was read after a write), the next step when the
// lock survived, and whether the #91 bank H line applies. The screen reads only these, so a later
// change of `bat` / `verdict` (a bridge reset, a run that ended mute) never shows under this run.
extern uint8_t resetVerdictAfter;
extern uint16_t resetNextAfter;
extern bool resetRelockHAfter;

// Settings / NVS (PocketOBI-BSL.ino)
extern Preferences prefs;
extern bool cfgFlip;
// PC bridge mode (Settings, reopens D29 as it foresaw): true = serviced in the
// background on every page (D29's original behaviour, the default); false = on demand, only
// while the PC Bridge page is open (PocketOBI's model). NVS key "bridge_on".
extern bool cfgBridgeAlways;

// Battery data + active verdict (PocketOBI-BSL.ino)
extern MVBatteryData bat;
extern Verdict verdict;

// PC bridge activity (bridge.cpp). Serviced in the background on every page, or only
// while the PC Bridge page is open, per cfgBridgeAlways (Settings, D29 amendment).
extern unsigned long bridgeLastMs;

// Bridge contract data (decode.cpp)
extern uint8_t cellCount;   // active family cell count reported over the bridge
extern uint8_t gammeId;     // = GAMME_MV

// i18n accessor (defined in PocketOBI-BSL.ino; STRTAB stays single-TU there)
const char* tr(StrId id);
const char* trEn(StrId id);   // tr(), but English even in the JA build (Debug / PC Bridge / About, D33)
