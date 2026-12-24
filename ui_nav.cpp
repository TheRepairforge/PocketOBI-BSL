// SPDX-License-Identifier: PolyForm-Noncommercial-1.0.0
// Copyright (c) 2026 TheRepairForge
// PocketOBI-BSL — navigation. Replaces the first 4-page-ring-only nav
// with PocketOBI's full menu shape: LAUNCHER (2x2 tiles) -> Battery (the S4 ring,
// unchanged) / Repair (a dedicated confirm+result flow, moved OFF the Faults page's
// inline click) / Tools (PC Bridge / Debug / Settings) / About. Mirrors
// PocketOBI/ui_nav.cpp's activate()/handleRotate()/handleClick()/handleBack()/goHome()
// state machine; the logic branches on capability flags, never on the board id
// (DECISIONS.md D16).
#include "pocketobi_bsl.h"
#include "decode.h"
#include "verdict.h"
#include "reset.h"
#include "display.h"
#include "ui_nav.h"

const int toolCount = 3;      // PC Bridge / Debug / Settings -- no LEDs item, HiKOKI has no such command
#if BOARD_HAS_TOUCH
const int settingsCount = 4;  // Flip screen / Language / PC bridge mode / Calibrate touch (CYD)
#else
const int settingsCount = 3;  // Flip screen / Language / PC bridge mode
#endif

int launcherIndex = 0, toolIndex = 0, settingsIndex = 0;
int faultScroll = 0;
int aboutEgg = 0;
bool aboutCrashDrawn = false;
uint8_t resetMaskBefore = 0, resetMaskAfter = 0;
bool resetApplied = false;
uint8_t resetStatus = RS_DISABLED;
uint8_t resetVerdictAfter = V_UNKNOWN;
uint16_t resetNextAfter = S_ACT_INVESTIGATE;
bool resetRelockHAfter = false;

// Re-read the pack — the S1 seam. At S0 the transport is canned, so this re-runs the
// decode + verdict; a live read at S1 takes exactly this path. Every entry point that
// needs fresh data (Launcher tiles, a ring click, Tools > Debug) goes through this.
// resetLockout()'s progress callback: repaint the attempt line + bar only.
// A reset refused on a FAULT or on a pack held by a live lock flag says why (verdictReason(), the
// Faults string); "Nothing to clear" only fits a pack with no lock at all -- said of a locked pack
// it would read as if the pack were fine.
static bool verdictNamesLock(Verdict v) {
  return v == V_FAULT || mvAnyLock(bat.lockFlags);
}
// The OR of the seven lock bytes: what the reset result shows when nothing was written.
static uint8_t lockBytesOr() {
  uint8_t o = 0;
  for (int i = 0; i < 7; i++) o |= bat.lockFlags[i];
  return o;
}

static void onResetProgress(int attempt, int total) { drawResetBusy(attempt, total, false); }

// The pack shown on Diagnose when the user entered it: Confirm writes only to that pack, even if a
// bridge 0x11 re-read another one into `bat` while Confirm sat open (resetLockoutEx `expect`).
static ResetExpect resetDiagnosed = { 0, {0} };
static void rememberDiagnosed() {
  resetDiagnosed.model = bat.modelId;
  strncpy(resetDiagnosed.serial, bat.serial, sizeof(resetDiagnosed.serial) - 1);
  resetDiagnosed.serial[sizeof(resetDiagnosed.serial) - 1] = 0;
}

static bool reReadAndVerdict() {
  // A read blocks for several seconds: say so first, as PocketOBI does. The caller renders after it.
  toast(tr(S_CONNECT_MSG), COL_YELLOW, false);
  if (!readAllData()) return false;
  verdict = computeVerdict(bat);
  return true;
}

// The Battery ring: Dashboard -> Cells/Banks -> Faults -> Usage -> Identity -> wrap
// (Identity: model/serial/mfg date).
static void ringGo(int dir) {
  int s = (int)state + dir;
  if (s < DASHBOARD) s = IDENTITY;
  if (s > IDENTITY)  s = DASHBOARD;
  state = (UiState)s;
  lastRenderedState = -1;
  render();
}

// Activate target `idx` on screen `s` — the shared core of every selection (an encoder
// click and a touch tap both call it with the item under the cursor). Does NOT render —
// the caller does, exactly like handleRotate()/handleBack().
void activate(UiState s, int idx) {
  switch (s) {
    case LAUNCHER:
      switch (idx) {
        case 0:   // Battery -> fresh read, land on the ring
          state = reReadAndVerdict() ? DASHBOARD : COMM_ERROR_MV;
          break;
        case 1: // Repair -> fresh read, then Diagnose -- ALWAYS shown: a pack with nothing to clear must still land on
                // Diagnose, which already explains why via the reset-confidence pill,
                // instead of a toast that dead-ends back on the Launcher with no context).
          state = reReadAndVerdict() ? DIAGNOSE_RESET_MV : COMM_ERROR_MV;
          if (state == DIAGNOSE_RESET_MV) rememberDiagnosed();
          break;
        case 2: toolIndex = 0; state = TOOLS_MV; break;
        case 3: aboutEgg = 0; aboutCrashDrawn = false; aboutEggShuffle(); state = ABOUT_MV; break;  // egg reset
      }
      break;
    case USAGE:   // click = the full tool list when there is one, else re-read
      if (bat.toolUsageCount > 0) { state = TOOL_LIST_MV; break; }
      if (!reReadAndVerdict()) state = COMM_ERROR_MV;
      lastRenderedState = -1;
      break;
    case TOOL_LIST_MV:
      state = USAGE;
      break;
    case FAULTS:  // click = the full fault list when there is anything in it, else re-read
      if (faultListCount() > 0) { faultScroll = 0; state = FAULT_LIST_MV; break; }
      if (!reReadAndVerdict()) state = COMM_ERROR_MV;
      lastRenderedState = -1;
      break;
    case FAULT_LIST_MV:
      state = FAULTS;
      break;
    case DASHBOARD: case CELLS_BANKS: case IDENTITY:  // click = re-read (uniform across the ring)
      if (!reReadAndVerdict()) state = COMM_ERROR_MV;
      lastRenderedState = -1;
      break;
    case DIAGNOSE_RESET_MV:   // step 1/3 -> step 2/3 (confirm), but only if there's
      // something to confirm. The RC_NONE short-circuit used to live at the Launcher entry
      // point (skipping Diagnose entirely) -- moved here so Diagnose is always reached
      // first (D35 lockstep shell) and THIS click is what's gated, same advisor-model
      // safety (never let Confirm through with nothing to clear), just one screen later.
      // The same gate as resetLockoutEx(): LIKELY or POSSIBLE goes to Confirm (D83).
      if (!resetOffered(resetConfidence(bat, verdict))) {
        // RC_NONE / RC_FUTILE cover different situations -- say which one. A healthy pack has
        // nothing to clear (S_NO_LOCKOUT); a pure hardware fault (dead cell, fuse flag,
        // broken sensor...) has nothing a RESET could fix, so name the actual reason
        // (verdictReason(), the same string Faults shows) rather than a generic "nothing
        // to clear" that would read as if the pack were fine.
        toast(tr(verdictNamesLock(verdict) ? verdictReason(bat, verdict) : S_NO_LOCKOUT), COL_MUTED);
      } else {
        state = CONFIRM_RESET_MV;
      }
      break;
    case CONFIRM_RESET_MV: {
      // Confirm may have sat open while the pack was swapped, or a bridge reset changed it.
      // resetLockoutEx() re-reads the whole pack before writing and refuses, nothing written, a
      // pack other than the one diagnosed, one that survived a run, an uncharacterised lock or a
      // verdict rated RC_NONE (the same gate the bridge gets). Those refusals come back here:
      // say why and return to Diagnose, which now shows the pack attached.
      // resetLockoutEx() (MV_RESET_ENABLED) takes several seconds (read, apply -> re-wake ->
      // re-read, up to MV_RESET_ATTEMPTS) -- a working screen, same idiom as PocketOBI's
      // CONFIRM_UNLOCK, so the encoder doesn't look stuck.
      drawResetBusy(0, MV_RESET_ATTEMPTS, true);
      uint8_t before = 0, after = 0;
      ResetStatus st = resetLockoutEx(before, after, onResetProgress, &resetDiagnosed);   // refreshes bat / verdict
      if (st == RS_BAD_REQUEST && resetLastRefusal() != RR_NONE) {
        StrId why;
        switch (resetLastRefusal()) {
          case RR_SURVIVED:                                   // the honest limit, already reached
            why = mvRelockHiddenBank(bat, verdict) ? S_ACT_MEASURE_H : S_RES_RELOCKS;   // #91; fits the toast
            break;
          case RR_PACK_CHANGED: why = S_RES_NOT_SENT; break;  // another pack: Diagnose now shows it
          case RR_GATE:         why = verdictNamesLock(verdict) ? verdictReason(bat, verdict) : S_NO_LOCKOUT; break;
          default:              why = S_RES_NOT_SENT; break;
        }
        toast(tr(why), COL_MUTED);
        state = DIAGNOSE_RESET_MV;
        rememberDiagnosed();                 // Diagnose now shows the pack just read: that one is confirmed next
        break;
      }
      if (st == RS_NO_PACK && after != 0xFF) { state = COMM_ERROR_MV; break; }   // mute: nothing written
      resetStatus = st;
      resetApplied = (st == RS_CLEARED);
      switch (st) {
        case RS_CLEARED: case RS_SURVIVED:   // the live mask, read off the bus before and after
          resetMaskBefore = before; resetMaskAfter = after;
          break;
        case RS_NO_PACK:
          if (after == 0xFF) {               // written, then mute: outcome unknown (reset.h)
            resetMaskBefore = before; resetMaskAfter = after;
          } else {                           // mute before any write: nothing written
            resetMaskBefore = resetMaskAfter = lockBytesOr();
          }
          break;
        case RS_NOTHING:                     // the live read found no lockout: the cached one was stale
          resetMaskBefore = resetMaskAfter = 0;
          memset(bat.lockFlags, 0, sizeof(bat.lockFlags));
          mvRefreshLockDerived(bat);
          verdict = computeVerdict(bat);
          break;
        default:                             // RS_DISABLED / RS_BAD_REQUEST: nothing written, state unchanged
          resetMaskBefore = resetMaskAfter = lockBytesOr();
          break;
      }
      resetResultCapture();                  // #94 B3: the Result screen shows this run, not a later `bat`
      state = RESET_RESULT_MV;
      break;
    }
    case TOOLS_MV:
      switch (idx) {
        case 0: state = PC_BRIDGE_MV; break;
        case 1: state = reReadAndVerdict() ? DEBUG_RAW_MV : COMM_ERROR_MV; break;
        case 2: settingsIndex = 0; state = SETTINGS_MV; break;
      }
      break;
    case SETTINGS_MV:
      if (idx == 0) {
        cfgFlip = !cfgFlip; tft.setRotation(cfgFlip ? 3 : 1);
        prefs.putBool("flip", cfgFlip); lastRenderedState = -1;
      } else if (idx == 1) {
        lang = langNext(lang); prefs.putInt("lang", lang);
        lastRenderedState = -1;   // full redraw so all text swaps
      } else if (idx == 2) {
        cfgBridgeAlways = !cfgBridgeAlways; prefs.putBool("bridge_on", cfgBridgeAlways);
        lastRenderedState = -1;
      }
#if BOARD_HAS_TOUCH
      else if (idx == 3) { calibrateTouch(); lastRenderedState = -1; }   // Calibrate touch (CYD)
#endif
      break;
    case ABOUT_MV:   // click = dismiss the easter egg (or the crash) back to About, else leave
      if (aboutEgg > 0) { aboutEgg = 0; aboutCrashDrawn = false; lastRenderedState = -1; }
      else state = LAUNCHER;
      break;
    case RESET_RESULT_MV:
    case DEBUG_RAW_MV:
    case COMM_ERROR_MV:
      state = LAUNCHER;
      break;
    case PC_BRIDGE_MV:
      state = TOOLS_MV;
      break;
    default: break;   // SPLASH: never dispatched here
  }
}

// The cursor index the encoder/touch would activate on the current screen. Screens
// without a cursor return 0 (activate() ignores idx for them).
static int currentActivationIndex(UiState s) {
  switch (s) {
    case LAUNCHER:    return launcherIndex;
    case TOOLS_MV:    return toolIndex;
    case SETTINGS_MV: return settingsIndex;
    default:          return 0;
  }
}

void handleClick() {
  activate(state, currentActivationIndex(state));
  render();
}

void handleRotate(int dir) {
  switch (state) {
    // List cursors repaint only the two items that changed (redrawSelection) -- a full
    // render() per detent flashed the whole screen black.
    case LAUNCHER: {    int p = launcherIndex; launcherIndex = (launcherIndex + dir + 4) % 4; redrawSelection(p, launcherIndex); break; }
    case DASHBOARD: case CELLS_BANKS: case FAULTS: case USAGE: case IDENTITY: ringGo(dir); break;
    case TOOLS_MV: {    int p = toolIndex; toolIndex = (toolIndex + dir + toolCount) % toolCount; redrawSelection(p, toolIndex); break; }
    case SETTINGS_MV: { int p = settingsIndex; settingsIndex = (settingsIndex + dir + settingsCount) % settingsCount; redrawSelection(p, settingsIndex); break; }
    case ABOUT_MV:        // turn = next easter-egg line (random order), then the Guru crash
      if (aboutEgg <= ABOUT_EGG_N) {
        bool wasOff = (aboutEgg == 0);
        aboutEgg++;
        if (aboutEgg > ABOUT_EGG_N || wasOff) render(); else drawAboutEggBody();
      }
      break;
    case FAULT_LIST_MV: {   // scroll one row per detent, clamped (no wrap: it's a list, not a ring)
      int maxScroll = faultListCount() - FAULT_LIST_ROWS;
      int ns = faultScroll + dir;
      if (ns > maxScroll) ns = maxScroll;
      if (ns < 0) ns = 0;
      if (ns != faultScroll) { faultScroll = ns; drawFaultListBody(); }
      break;
    }
    case DIAGNOSE_RESET_MV:
    case CONFIRM_RESET_MV: state = LAUNCHER; render(); break;   // turn = cancel
    default: break;   // result / info / error screens: turn does nothing
  }
}

// Back button, short press: go one screen back.
void handleBack() {
  switch (state) {
    case LAUNCHER: return;                                       // already at the top
    case PC_BRIDGE_MV:
    case DEBUG_RAW_MV:
    case SETTINGS_MV:   state = TOOLS_MV; break;
    case TOOL_LIST_MV:  state = USAGE; break;
    case FAULT_LIST_MV: state = FAULTS; break;
    default:             state = LAUNCHER; break;                // ring pages / Repair / About / errors
  }
  render();
}

// Back button, long press: jump straight to the launcher.
void goHome() {
  if (state != LAUNCHER) { state = LAUNCHER; render(); }
}

#if BOARD_HAS_TOUCH
// ---------- Touch input (CYD): real tap targets, PocketOBI's model ----------
// Replaces the S4/S8 stub (three bands on the raw, uncalibrated X axis mapped to turn / click / turn).
// A tap is mapped to screen pixels through the calibration, then dispatched to the same nav core the
// encoder uses (activate() / handleRotate() / handleBack()), per screen:
//  - the title bar is Back (the CYD has no Back key), on every screen but the Launcher;
//  - Launcher / Tools / Settings: the tile or row under the finger (touchHit(), display.cpp);
//  - the Battery ring: side edges = previous / next page, centre = what a click does there;
//  - the fault list: side edges scroll (when it scrolls), centre = back to Faults;
//  - Confirm reset: ONLY the Reset button runs the write, Cancel cancels, a tap anywhere else does
//    nothing (D46 safety rule: a stray tap must never write to a pack);
//  - About: a tap advances the easter egg (or dismisses the crash);
//  - every other screen: a tap anywhere in the body is its click.

// Map a raw XPT2046 reading (0..4095 per axis) to screen pixels, correcting the axis swap / flip and
// the 180-degree display flip (cfgFlip). Calibration from NVS (Settings > Calibrate touch).
void mapTouch(int rawX, int rawY, int *sx, int *sy) {
  long x = map(rawY, tcXL, tcXR, 0, SCREEN_W - 1);   // screen X <- raw Y axis
  long y = map(rawX, tcYT, tcYB, 0, SCREEN_H - 1);   // screen Y <- raw X axis
  if (cfgFlip) { x = SCREEN_W - 1 - x; y = SCREEN_H - 1 - y; }   // screen rotated 180 in Settings
  *sx = constrain((int)x, 0, SCREEN_W - 1);
  *sy = constrain((int)y, 0, SCREEN_H - 1);
}

// A touch panel gives no mechanical click: a ring at the tap point, shown for a moment before the
// screen reacts. The render() that follows every dispatch erases it.
static void touchFeedback(int x, int y) {
  tft.drawCircle(x, y, 10, COL_ACCENT);
  tft.drawCircle(x, y,  7, COL_ACCENT);
  delay(40);
}

// Wait for a firm tap and return its raw reading (for the calibration only).
static TS_Point waitFirmTap() {
  for (;;) {
    if (touch.touched()) { TS_Point p = touch.getPoint(); if (p.z >= TOUCH_Z_MIN) return p; }
    delay(5);
  }
}

// On-device calibration: tap three targets (top-left, top-right, bottom-left), recompute the four
// edge raw values (extrapolated from a 20 px inset) and persist them to NVS. Blocks until done;
// the caller redraws.
void calibrateTouch() {
  const int M = 20;
  const int tx[3] = { M, SCREEN_W - 1 - M, M };
  const int ty[3] = { M, M, SCREEN_H - 1 - M };
  int rx[3], ry[3];
  for (int i = 0; i < 3; i++) {
    tft.fillScreen(COL_BG);
    tft.setFont(NULL); tft.setTextSize(1); tft.setTextColor(COL_TEXT, COL_BG);
    const char *msg = tr(S_CAL_TAP);
    tft.setCursor((SCREEN_W - txtW(msg, 1)) / 2, 108); tft.print(msg);
    char n[8]; snprintf(n, sizeof(n), "%d / 3", i + 1);
    tft.setTextColor(COL_MUTED, COL_BG);
    tft.setCursor((SCREEN_W - txtW(n, 1)) / 2, 128); tft.print(n);
    tft.drawCircle(tx[i], ty[i], 9, COL_ACCENT);
    tft.drawFastHLine(tx[i] - 13, ty[i], 27, COL_ACCENT);
    tft.drawFastVLine(tx[i], ty[i] - 13, 27, COL_ACCENT);
    while (touch.touched()) delay(10);       // release the tap that opened this screen / the last target
    delay(60);
    TS_Point p = waitFirmTap();
    rx[i] = p.x; ry[i] = p.y;
    tft.fillCircle(tx[i], ty[i], 6, COL_GREEN);
    while (touch.touched()) delay(10);
    delay(150);
  }
  // Axis map: screen X <- raw Y, screen Y <- raw X. Extrapolate the inset to the edges.
  const long rawYL = (ry[0] + ry[2]) / 2, rawYR = ry[1];   // left (TL, BL) / right (TR)
  const long rawXT = (rx[0] + rx[1]) / 2, rawXB = rx[2];   // top (TL, TR) / bottom (BL)
  const int spanX = (SCREEN_W - 1 - M) - M, spanY = (SCREEN_H - 1 - M) - M;
  tcXL = rawYL - (rawYR - rawYL) * M / spanX;
  tcXR = rawYR + (rawYR - rawYL) * M / spanX;
  tcYT = rawXT - (rawXB - rawXT) * M / spanY;
  tcYB = rawXB + (rawXB - rawXT) * M / spanY;
  // The targets were drawn in the rotated frame, so with cfgFlip on the four ends above already hold
  // the 180-degree turn, and mapTouch() would apply it a second time. Swapping each pair stores the
  // unflipped mapping: map(r, b, a) == W-1 - map(r, a, b). NVS then always holds the panel's own frame,
  // and toggling Flip afterwards needs no new calibration.
  if (cfgFlip) {
    int t = tcXL; tcXL = tcXR; tcXR = t;
    t = tcYT; tcYT = tcYB; tcYB = t;
  }
  prefs.putInt("tcXL", tcXL); prefs.putInt("tcXR", tcXR);
  prefs.putInt("tcYT", tcYT); prefs.putInt("tcYB", tcYB);
  tft.fillScreen(COL_BG);
  tft.setTextSize(2); tft.setTextColor(COL_GREEN, COL_BG);
  const char *ok = tr(S_CAL_SAVED);
  tft.setCursor((SCREEN_W - txtW(ok, 2)) / 2, 108); tft.print(ok);
  delay(700);
  touchDown = true;                          // the last target's tap must not act on the next screen
}

// Side edges of the ring pages and the fault list (PocketOBI's Battery split).
static const int EDGE_L = 64, EDGE_R = 255;

static void dispatchTap(int sx, int sy) {
  if (sy < HEADER_H && state != LAUNCHER) { handleBack(); return; }   // title bar = Back
  switch (state) {
    case DASHBOARD: case CELLS_BANKS: case FAULTS: case USAGE: case IDENTITY:
      if (sx < EDGE_L)      handleRotate(-1);                // previous page (renders)
      else if (sx > EDGE_R) handleRotate(+1);                // next page (renders)
      else                  { activate(state, 0); render(); }   // centre = the click
      return;
    case FAULT_LIST_MV:
      if (faultListCount() > FAULT_LIST_ROWS && (sx < EDGE_L || sx > EDGE_R)) {
        handleRotate(sx < EDGE_L ? -1 : +1);
        render();                                            // erase the ring (a scroll repaints rows only)
      } else {
        activate(state, 0); render();                        // back to Faults
      }
      return;
    case ABOUT_MV:
      if (aboutEgg > ABOUT_EGG_N) { activate(state, 0); render(); }   // in the crash: back to About
      else { aboutEgg++; render(); }                                   // next egg line (full repaint erases the ring)
      return;
    case CONFIRM_RESET_MV: {                                 // the buttons only, never a stray write
      const int b = touchHit(state, sx, sy);
      if (b == 1)      { activate(state, 0); render(); }    // Reset
      else if (b == 0) handleRotate(1);                      // Cancel: what turning the encoder does
      else             render();                             // elsewhere: nothing, erase the ring
      return;
    }
    default: {                                               // cursor screens pick the item under the finger
      const int i = touchHit(state, sx, sy);
      if (i < 0) { render(); return; }                       // a gap / under the rows: nothing
      if (state == LAUNCHER) launcherIndex = i;
      else if (state == TOOLS_MV) toolIndex = i;
      else if (state == SETTINGS_MV) settingsIndex = i;
      activate(state, i);
      render();
      return;
    }
  }
}

// Poll the panel and dispatch one tap per touch-down. A touch-down within TOUCH_DEBOUNCE_MS of the
// last accepted one is ignored: the resistive panel flickers on press/release, and each flicker would
// otherwise act as a new tap. A press too light for a reliable position (z < TOUCH_Z_MIN) is ignored
// and does not latch.
static const unsigned long TOUCH_DEBOUNCE_MS = 300;

void serviceTouch() {
  if (!touch.tirqTouched() || !touch.touched()) { touchDown = false; return; }
  if (touchDown) return;                       // act once per touch-down
  TS_Point p = touch.getPoint();
  if (p.z < TOUCH_Z_MIN) return;               // ghost / too light: stay un-latched
  touchDown = true;
  unsigned long now = millis();
  if (now - lastTouchMs < TOUCH_DEBOUNCE_MS) return;   // bounce of the previous tap
  lastTouchMs = now;
  int sx, sy;
  mapTouch(p.x, p.y, &sx, &sy);
  touchFeedback(sx, sy);
  lastRenderedState = -1;
  dispatchTap(sx, sy);
}
#endif
