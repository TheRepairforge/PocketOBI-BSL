// SPDX-License-Identifier: PolyForm-Noncommercial-1.0.0
// Copyright (c) 2026 TheRepairForge
// PocketOBI-BSL — screens. Ports PocketOBI's design language (dark dashboard, per-cell
// bars, verdict chip) to the HiKOKI two-bank model. 240x320 ST7789.
// The VISUAL polish was brought up to PocketOBI's V2 bar — the
// three smooth GFX fonts (labels/header = 9pt, splash/About brand name = 18pt, the Usage
// hero number = 24pt; Adafruit_GFX supports the same GFXfont API TFT_eSPI copied, so
// PocketOBI's font/icon idiom ports verbatim), a hand-drawn header icon per page, and the
// PocketOBI logo bitmap.
// The MENU RICHNESS was brought up to PocketOBI's bar too — the S4 4-page
// ring is now entered from a Launcher (2x2 tiles: Battery/Repair/Tools/About), Repair gets
// its own confirm+result flow (moved off the Faults page's inline click), and Tools opens
// PC Bridge status / Debug raw / Settings. The S4 ring pages and their verdict-chip/
// action-line composition are UNCHANGED — S8 is menu SHELL around them, not a relayout of
// what was already there.
// S10 (docs/platforms/UI_DESIGN_SYSTEM.md, DECISIONS.md D35): screens now compose from
// the shared ui_components vocabulary (Header/Footer/Card/KPI/Badge/ListRow/Status
// banner) instead of drawing tft.* directly — see ui_theme.h/ui_components.h/.cpp for
// the extracted primitives. The per-screen DATA and FLOW are unchanged by this pass;
// what moved is how each screen is composed, plus two genuine drift fixes the design
// system doc called out: the footer nav hint's position/size had wandered (x=6/16,
// y=204/220/224, size 1/2 — now one drawFooterHint()), and the Repair-flow "Turn: cancel"
// line was colored COL_RED, which is reserved for actual faults (D3/D28) — a cancel
// affordance is not a fault, so it now reads COL_MUTED like every other hint.
#include "pocketobi_bsl.h"
#include "verdict.h"
#include "errclass.h"
#include "reset.h"
#include "protocol.h"   // mvLastWake: what a failed wake saw (comm-error screen, #77)
#include "decode.h"     // mvLastRead: the pack answered, then a register did not (#94 B1)
#include "toolcat.h"
#include "display.h"
#include "icons_bitmaps.h"

// tft.init(240,320) + setRotation(1) -> a 320x240 landscape (same as PocketOBI).

// Screen orientation (landscape, or 180 deg with cfgFlip). setRotation() writes the
// ST7789's MADCTL; a CYD fitted with an ILI9341 panel reads the MX bit the other way
// and is BGR-wired, so it gets the ILI9341 MADCTL values instead (PANEL_ILI9341) to
// correct the mirrored image and the swapped red/blue.
void applyRotation() {
  tft.setRotation(cfgFlip ? 3 : 1);
#if PANEL_ILI9341
  uint8_t madctl = cfgFlip ? 0xE8 : 0x28;   // MX|MY|MV|BGR flipped, MV|BGR normal
  tft.sendCommand(ST77XX_MADCTL, &madctl, 1);
#endif
}

// PocketOBI logo, 48x48, 1-bit -- the house-brand mark (D27): battery outline split by a
// pulse line. Rasterized from the PocketOBI logo SVG (replaces the older
// battery+bolt mark); drawn in COL_ORANGE, the logo's own color (#F15922 in the SVG, the
// RepairForge orange). This is the PRODUCT logo, not a protocol credit
// (D27) -- duplicated per tree because the firmware
// lines share no code (REPO_MAP.md "Firmware: two lines, not one").
#define LOGO_W 48
#define LOGO_H 48
// Static QR of therepairforge.github.io/hikoki-bsl/ (About screen, the site page, not the repo): the same parameters as
// PocketOBI's QR_URL (29 modules, ECC M, 2 px per module, 2-module border, 66 px, 1 = dark).
#define QR_PX 66
#define QR_BYTES 594
const uint8_t QR_URL[] PROGMEM = {
  0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,
  0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x0F,0xFF,0xCF,0xF3,
  0xFC,0xC0,0xFF,0xFC,0x00,0x0F,0xFF,0xCF,0xF3,0xFC,0xC0,0xFF,0xFC,0x00,0x0C,0x00,0xC3,0x0C,0x0C,0x00,
  0xC0,0x0C,0x00,0x0C,0x00,0xC3,0x0C,0x0C,0x00,0xC0,0x0C,0x00,0x0C,0xFC,0xCC,0xCF,0xC3,0x00,0xCF,0xCC,
  0x00,0x0C,0xFC,0xCC,0xCF,0xC3,0x00,0xCF,0xCC,0x00,0x0C,0xFC,0xC3,0x00,0x33,0xF0,0xCF,0xCC,0x00,0x0C,
  0xFC,0xC3,0x00,0x33,0xF0,0xCF,0xCC,0x00,0x0C,0xFC,0xC0,0x0C,0xCC,0xCC,0xCF,0xCC,0x00,0x0C,0xFC,0xC0,
  0x0C,0xCC,0xCC,0xCF,0xCC,0x00,0x0C,0x00,0xCC,0xF3,0xC3,0xC0,0xC0,0x0C,0x00,0x0C,0x00,0xCC,0xF3,0xC3,
  0xC0,0xC0,0x0C,0x00,0x0F,0xFF,0xCC,0xCC,0xCC,0xCC,0xFF,0xFC,0x00,0x0F,0xFF,0xCC,0xCC,0xCC,0xCC,0xFF,
  0xFC,0x00,0x00,0x00,0x00,0xF3,0x0C,0xF0,0x00,0x00,0x00,0x00,0x00,0x00,0xF3,0x0C,0xF0,0x00,0x00,0x00,
  0x0C,0xC0,0xF0,0x3F,0x0C,0xFC,0x30,0xCC,0x00,0x0C,0xC0,0xF0,0x3F,0x0C,0xFC,0x30,0xCC,0x00,0x0F,0x03,
  0x0C,0xCC,0x3F,0x3C,0xF0,0x3C,0x00,0x0F,0x03,0x0C,0xCC,0x3F,0x3C,0xF0,0x3C,0x00,0x0C,0x0F,0xFF,0x0F,
  0xF0,0x30,0xF3,0x0C,0x00,0x0C,0x0F,0xFF,0x0F,0xF0,0x30,0xF3,0x0C,0x00,0x0F,0x33,0x3C,0x30,0xF0,0xCF,
  0xC3,0x30,0x00,0x0F,0x33,0x3C,0x30,0xF0,0xCF,0xC3,0x30,0x00,0x00,0xFC,0xF3,0xF3,0xF0,0x30,0xC3,0x0C,
  0x00,0x00,0xFC,0xF3,0xF3,0xF0,0x30,0xC3,0x0C,0x00,0x03,0x00,0x30,0xF3,0xFF,0x3C,0xF3,0x0C,0x00,0x03,
  0x00,0x30,0xF3,0xFF,0x3C,0xF3,0x0C,0x00,0x0F,0xC0,0xFF,0xCC,0x3F,0xFC,0xC0,0xCC,0x00,0x0F,0xC0,0xFF,
  0xCC,0x3F,0xFC,0xC0,0xCC,0x00,0x0F,0xF3,0x33,0x03,0x30,0x03,0x3F,0x00,0x00,0x0F,0xF3,0x33,0x03,0x30,
  0x03,0x3F,0x00,0x00,0x00,0x03,0xFC,0x03,0x3C,0x0F,0xF0,0x30,0x00,0x00,0x03,0xFC,0x03,0x3C,0x0F,0xF0,
  0x30,0x00,0x03,0x3F,0x0C,0x0C,0x3F,0x3C,0xF0,0x0C,0x00,0x03,0x3F,0x0C,0x0C,0x3F,0x3C,0xF0,0x0C,0x00,
  0x0F,0x0F,0xF3,0x0F,0xF3,0xFC,0x33,0xCC,0x00,0x0F,0x0F,0xF3,0x0F,0xF3,0xFC,0x33,0xCC,0x00,0x00,0x33,
  0x33,0xC0,0xCC,0xCC,0xF3,0x00,0x00,0x00,0x33,0x33,0xC0,0xCC,0xCC,0xF3,0x00,0x00,0x0F,0x00,0xC0,0x03,
  0xCC,0x3F,0xFF,0x0C,0x00,0x0F,0x00,0xC0,0x03,0xCC,0x3F,0xFF,0x0C,0x00,0x00,0x00,0x0C,0x3F,0xF3,0x3C,
  0x0C,0x3C,0x00,0x00,0x00,0x0C,0x3F,0xF3,0x3C,0x0C,0x3C,0x00,0x0F,0xFF,0xCF,0x0C,0x30,0xCC,0xCC,0xCC,
  0x00,0x0F,0xFF,0xCF,0x0C,0x30,0xCC,0xCC,0xCC,0x00,0x0C,0x00,0xC3,0x33,0x00,0xFC,0x0F,0x00,0x00,0x0C,
  0x00,0xC3,0x33,0x00,0xFC,0x0F,0x00,0x00,0x0C,0xFC,0xC3,0xC3,0x0C,0x3F,0xFF,0x0C,0x00,0x0C,0xFC,0xC3,
  0xC3,0x0C,0x3F,0xFF,0x0C,0x00,0x0C,0xFC,0xC0,0xC0,0x3F,0x33,0x0C,0xCC,0x00,0x0C,0xFC,0xC0,0xC0,0x3F,
  0x33,0x0C,0xCC,0x00,0x0C,0xFC,0xCF,0x33,0xF0,0x33,0x0C,0xFC,0x00,0x0C,0xFC,0xCF,0x33,0xF0,0x33,0x0C,
  0xFC,0x00,0x0C,0x00,0xC0,0x30,0x30,0xCF,0x0F,0x00,0x00,0x0C,0x00,0xC0,0x30,0x30,0xCF,0x0F,0x00,0x00,
  0x0F,0xFF,0xCF,0xC0,0xCC,0x0C,0x3C,0x0C,0x00,0x0F,0xFF,0xCF,0xC0,0xCC,0x0C,0x3C,0x0C,0x00,0x00,0x00,
  0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,
  0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,
};

const uint8_t LOGO_PO[] PROGMEM = {
  0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x3F,0xFC,0x00,0x00,
  0x00,0x00,0x7F,0xFE,0x00,0x00,0x00,0x00,0x7F,0xFE,0x00,0x00,
  0x00,0x00,0x7F,0xFE,0x00,0x00,0x00,0x00,0x7F,0xFE,0x00,0x00,
  0x00,0x07,0xFF,0xFF,0xE0,0x00,0x00,0x1F,0xFF,0xFF,0xF8,0x00,
  0x00,0x3F,0xFF,0xFF,0xFC,0x00,0x00,0x7F,0xFF,0xFF,0xFE,0x00,
  0x00,0xFF,0xFF,0xFF,0xFF,0x00,0x00,0xF8,0x00,0x00,0x1F,0x00,
  0x00,0xF8,0x00,0x00,0x0F,0x00,0x00,0xF8,0x00,0x00,0x0F,0x00,
  0x00,0xF8,0x00,0x00,0x0F,0x00,0x00,0xF8,0x00,0x00,0x0F,0x00,
  0x00,0xF8,0x00,0x00,0x0F,0x00,0x00,0xF8,0x03,0x80,0x0F,0x00,
  0x00,0xF8,0x07,0xC0,0x0F,0x00,0x00,0xF8,0x07,0xC0,0x0F,0x00,
  0x00,0xF8,0x07,0xC0,0x0F,0x00,0x00,0xF8,0x0F,0xC0,0x0F,0x00,
  0x00,0xF0,0x0F,0xE0,0x0F,0x00,0x00,0x00,0x1F,0xE0,0x00,0x00,
  0x00,0x00,0x1F,0xE0,0x00,0x00,0x7F,0xFF,0xFE,0xF1,0xFF,0xFE,
  0xFF,0xFF,0xFC,0xF3,0xFF,0xFF,0x7F,0xFF,0xFC,0xF3,0xFF,0xFF,
  0x7F,0xFF,0xFC,0xF7,0xFF,0xFE,0x00,0x00,0xF8,0x7F,0x80,0x00,
  0x00,0x00,0x78,0x7F,0x80,0x00,0x00,0xF8,0x70,0x7F,0x0F,0x00,
  0x00,0xF8,0x00,0x3F,0x0F,0x00,0x00,0xF8,0x00,0x3E,0x0F,0x00,
  0x00,0xF8,0x00,0x3E,0x0F,0x00,0x00,0xF8,0x00,0x1C,0x0F,0x00,
  0x00,0xF8,0x00,0x1C,0x0F,0x00,0x00,0xF8,0x00,0x00,0x0F,0x00,
  0x00,0xF8,0x00,0x00,0x0F,0x00,0x00,0xF8,0x00,0x00,0x0F,0x00,
  0x00,0xF8,0x00,0x00,0x0F,0x00,0x00,0xF8,0x00,0x00,0x1F,0x00,
  0x00,0xFF,0xFF,0xFF,0xFF,0x00,0x00,0x7F,0xFF,0xFF,0xFE,0x00,
  0x00,0x3F,0xFF,0xFF,0xFE,0x00,0x00,0x1F,0xFF,0xFF,0xF8,0x00,
  0x00,0x07,0xFF,0xFF,0xE0,0x00,0x00,0x00,0x00,0x00,0x00,0x00,
};

// Header bar for the current screen: clear the screen (BSL screens repaint whole), the shared bar
// with this screen's glyph, then the FIXTURE chip on the right while running the S0 canned decode
// (never mistake a bench read for a live pack). LAUNCHER / COMM_ERROR_MV: no glyph.
static void header(const char *title) {
  IconFn g = nullptr;
  switch (state) {
    case DASHBOARD:        g = iconBattery;  break;
    case CELLS_BANKS:      g = iconBanks;    break;
    case FAULTS:
    case FAULT_LIST_MV:
    case CONFIRM_RESET_MV:
    case RESET_RESULT_MV:  g = iconKey;      break;
    case USAGE:
    case TOOLS_MV:
    case TOOL_LIST_MV:     g = iconList;     break;
    case IDENTITY:
    case ABOUT_MV:         g = iconInfo;     break;
    case PC_BRIDGE_MV:     g = iconBridge;   break;
    case DEBUG_RAW_MV:     g = iconCode;     break;
    case SETTINGS_MV:      g = iconSettings; break;
    default:               break;
  }
  tft.fillScreen(COL_BG);
  drawHeader(title, g);
  if (bat.canned) drawBadge(SCREEN_W - 60, 8, tr(S_FIXTURE), COL_YELLOW);
}
// Page dots: they move left of the FIXTURE chip only while the chip is drawn (bat.canned).
static void pageDots(int active, int count) { drawPageDots(active, count, bat.canned ? 68 : SP_2); }

// Footer hints (D46 rule 1). The encoder board says Turn / Click / Back; the CYD has no encoder and
// no Back key, so its build says what a tap does and that the title bar is Back (D46 CYD amendment,
// PocketOBI's mapping). Every screen names its encoder hints; hint() swaps them for the touch wording,
// or drops them (-1: no touch equivalent, e.g. "Turn: select" when the items are tapped directly).
// On the ring pages the side edges page and the centre does what a click does (serviceTouch()).
static int hint(StrId id) {
#if BOARD_HAS_TOUCH
  switch (id) {
    case S_HINT_TURN:           return S_T_EDGES_PAGE;
    case S_HINT_TURN_SCROLL:    return S_T_EDGES_SCROLL;
    case S_HINT_TURN_SELECT:    return -1;
    case S_HINT_CLICK_OPEN:     return S_T_TAP_OPEN;
    case S_HINT_CLICK_BACK:     return S_T_TAP_BACK;
    case S_HINT_CLICK_CONTINUE: return S_T_TAP_CONTINUE;
    case S_HINT_TOGGLE:         return S_T_TAP_TOGGLE;
    case S_HINT_CLICK_ALL:      return S_T_CENTRE_ALL;
    case S_HINT_CLICK_TOOLS:    return S_T_CENTRE_TOOLS;
    case S_CLICK_CONFIRM:       return S_T_TAP_BUTTON;
    case S_TURN_CANCEL:
    case S_HINT_BACK:
    case S_HINT_BACK_TOOLS:     return S_T_TITLE_BACK;
    default:                    return id;
  }
#else
  return id;
#endif
}
// The left hint text: up to two hints joined by two spaces. A hint the touch build drops is skipped,
// the same hint twice is shown once. en = English even in the JA build (trEn, D33).
static void hintText(char *out, size_t n, StrId a, StrId b, bool en) {
  int l1 = hint(a), l2 = (b == S_COUNT) ? -1 : hint(b);
  if (l1 < 0) { l1 = l2; l2 = -1; }
  if (l2 == l1) l2 = -1;
  if (l1 < 0) out[0] = 0;
  else if (l2 < 0) snprintf(out, n, "%s", en ? trEn((StrId)l1) : tr((StrId)l1));
  else snprintf(out, n, "%s  %s", en ? trEn((StrId)l1) : tr((StrId)l1), en ? trEn((StrId)l2) : tr((StrId)l2));
}
// Up to two hints on the left, one on the right (dropped if it repeats a left one, e.g. on the CYD
// "Turn: cancel" and "Back: menu" both become "Title: back").
static void footer(StrId a, StrId b = S_COUNT, StrId right = S_COUNT, bool en = false) {
  char h[64];
  hintText(h, sizeof(h), a, b, en);
  int r = (right == S_COUNT) ? -1 : hint(right);
  if (r >= 0 && (r == hint(a) || (b != S_COUNT && r == hint(b)))) r = -1;
  drawFooterHint(h, r < 0 ? nullptr : (en ? trEn((StrId)r) : tr((StrId)r)));
}

// Cell bar colour by voltage (same policy as PocketOBI). Domain logic (voltage
// thresholds), not a shared drawing primitive, so it stays here rather than moving to
// ui_components.
uint16_t cellColor(float v) {
  if (v < CELL_V_DEAD) return COL_RED;                 // dead
  if (v < CELL_V_CRIT) return COL_ORANGE;              // critically low
  if (bat.cellSpreadL > DIFF_BAD && v <= (CELL_V_DEAD + 0.01f)) return COL_RED;
  if (bat.cellSpreadL > DIFF_WARN) return COL_YELLOW;
  return COL_GREEN;
}

// Verdict status card, shared by Dashboard and Faults (the design mockup, screens 2 and 4 draw the
// same card): bordered in the verdict's own color, a big verdict-colored dot, the verdict word
// (18pt when it FITS -- measured -- classic size 2 otherwise: "HARDWARE FIX"/"REPAR. MATERIEL"
// overrun 18pt), and one 9pt muted line under it (Dashboard: the reason, Faults: the action).
// Height and line positions are fixed so the layout never jumps between verdict states.
// `count` > 0 adds the red count badge in the top-right corner (Faults' logged-code count).
// The verdict flavour every ring page uses; the Repair result passes its own word/color.
static void statusCard(int y, const char *line2, int count = 0) {
  statusCardText(y, verdictText(verdict), verdictColor(verdict), line2, count);
}

// Dashboard, rebuilt on the design mockup: a
// status card (big verdict-colored dot, verdict word, reason) bordered in the verdict's own
// color, then the 2x2 KPI grid PACK / TEMPERATURE / CHARGES / MODEL. Captions are real facts
// only -- the mockup's temperature "(10-60)" is not a range this firmware enforces, so the
// caption says what the two numbers are instead. The header keeps the model name (same as
// PocketOBI's battery overview), as before.
void drawDashboard() {
  header(bat.valid ? bat.model : tr(S_DASHBOARD));
  pageDots((int)state - DASHBOARD, 5);
  char buf[24];

  const int cx = SP_3, cw = SCREEN_W - 2 * SP_3, cy = HEADER_H + 6, ch = STATUS_H;   // 38..94
  statusCard(cy, tr(verdictReason(bat, verdict)));

  // ---- 2x2 KPI grid ----
  const int kw = (cw - SP_2) / 2, kh = 52, kx1 = cx + kw + SP_2;
  int y = cy + ch + 6;                                    // 100..152, 158..210, footer 216
  snprintf(buf, sizeof(buf), "%.2f V", bat.packV);
  char soc[32];   // the state-of-charge estimate under the voltage (the nominal is on Banks)
  if (bat.socPct >= 0) snprintf(soc, sizeof(soc), "%s %d%%", tr(S_SOC_EST), (int)(bat.socPct + 0.5f));
  else                 snprintf(soc, sizeof(soc), "%s", bat.is18V ? tr(S_18V_NOM) : tr(S_36V_NOM));
  kpiCard(cx, y, kw, kh, iconBattery, tr(S_PACK), buf, COL_TEXT, soc);
  snprintf(buf, sizeof(buf), "%d C", (int)bat.tempC);   // one temperature (R1004[12,13])
  kpiCard(kx1, y, kw, kh, iconThermo, tr(S_TEMP), buf, COL_TEXT, tr(S_PACK));
  y += kh + 6;
  snprintf(buf, sizeof(buf), "%u", bat.chargeCount);
  kpiCard(cx, y, kw, kh, iconRefresh, tr(S_CHARGES), buf, COL_TEXT, tr(S_TOTAL_CYCLES));
  kpiCard(kx1, y, kw, kh, iconDoc, tr(S_MODEL), bat.model, COL_TEXT, "HiKOKI MultiVolt");

  footer(S_HINT_TURN, S_COUNT, S_HINT_BACK);
}

// Title + subtitle pair at the top-left of a bank card (the design mockup, screen 6: "Bank L" /
// "36V dual bank", "Bank H" / "total only") -- level-3 title, classic size-1 muted subtitle
// 5px under the title's baseline. Local to drawCellsBanks(), the only screen with this shape.
static void bankTitle(int x, int baseY, const char *title, const char *subtitle, uint16_t titleCol) {
  gfxText(FONT_LEVEL3, x, baseY, title, titleCol);
  tft.setFont(NULL); tft.setTextSize(1); tft.setTextColor(COL_MUTED);
  tft.setCursor(x, baseY + 5); tft.print(subtitle);
}

// Right-aligned level-3 text ending at xRight (GFX fonts have no right-align of their own).
static void gfxRight(int xRight, int baseY, const char *s, uint16_t col) {
  gfxText(FONT_LEVEL3, xRight - gfxWidth(FONT_LEVEL3, s), baseY, s, col);
}

// Cells/Banks page, rebuilt on the design mockup:
// ONE Bank L card holding title/subtitle, the per-cell bars (voltage above, C1..Cn below)
// and a nested spread card on the right; then a full-width Bank H row. Two deliberate
// departures from the picture, both forced by the real panel/data rather than taste:
//  - no separate "CELLS / BANKS" section strip: the mockup is ~340px tall, the panel's
//    content zone is 184px (240 - header 32 - footer 24), and the header already carries
//    the page title + bars icon -- the strip would repeat it at the cost of the bars.
//  - Bank H shows its measured total on the right instead of the mockup's ">" chevron:
//    there is no Bank H drill-down page, and a chevron that goes nowhere is a lie.
// Bar fill is solid cellColor() over a darker empty track (no gradient, design-system doc
// §1). The mockup's banded bars were tried as fixed 1/3-2/3 scale marks and dropped: when
// the fill top lands 1-2px above a mark it leaves a sliver that reads as a render glitch.
void drawCellsBanks() {
  header(tr(S_CELLS_BANKS));
  pageDots((int)state - DASHBOARD, 5);
  char buf[28];

  // ---- Bank L card ----
  const int cx = SP_3, cw = SCREEN_W - 2 * SP_3;        // 12..308
  const int cy = HEADER_H + 6, ch = 132;                 // 38..170
  const int inX = cx + SP_3, inR = cx + cw - SP_3;       // inner content edges 24..296
  drawCard(cx, cy, cw, ch, false, RADIUS_MD);

  const int titleBase = cy + 18;
  snprintf(buf, sizeof(buf), "%s %s", bat.is18V ? tr(S_18V) : tr(S_36V),
           bat.is18V ? tr(S_SINGLE) : tr(S_DUAL));
  bankTitle(inX, titleBase, tr(S_BANK_L), buf, COL_TEXT);

  // Bank L total, top-right (not in the mockup -- kept because it is the one integrity
  // check this page has: the 5 cells must sum to the bank voltage R1004 reports). The
  // total stays white; only the small verdict word under it carries the green/red.
  float sumL = 0; for (int i = 0; i < bat.cellCountL; i++) sumL += bat.cellL[i];
  bool sumOk = fabsf(sumL - bat.bankLV) < 0.05f;
  snprintf(buf, sizeof(buf), "%.2f V", bat.bankLV);
  gfxRight(inR, titleBase, buf, COL_TEXT);
  {
    const char *st = sumOk ? tr(S_SUM_OK) : tr(S_SUM_BAD);
    tft.setFont(NULL); tft.setTextSize(1); tft.setTextColor(sumOk ? COL_GREEN : COL_RED);
    tft.setCursor(inR - txtW(st, 1), titleBase + 5); tft.print(st);
  }

  // Spread card, nested at the right of the bars. Border + value take the imbalance
  // severity (same DIFF_WARN/DIFF_BAD thresholds cellColor() already uses) -- the mockup's
  // accent border is kept for the healthy case only, so color still means something.
  const int dw = 64, dx = inR - dw;
  const int barTop = cy + 54, barH = 58;                 // bars 92..150
  const int dh = 46, dy = barTop + (barH - dh) / 2;
  float sp = bat.cellSpreadL;
  uint16_t spc = sp > DIFF_BAD ? COL_RED : sp > DIFF_WARN ? COL_YELLOW : COL_ACCENT;
  tft.fillRoundRect(dx, dy, dw, dh, RADIUS_MD, COL_PANEL2);
  tft.drawRoundRect(dx, dy, dw, dh, RADIUS_MD, spc);
  // Delta drawn as a vector triangle, not a glyph: the GFX fonts are ASCII-only
  // (0x20-0x7E) and the design system forbids Unicode-as-icon anyway (doc §8).
  const int valBase = dy + 20, tx = dx + 8;
  tft.drawTriangle(tx + 5, valBase - 12, tx, valBase, tx + 10, valBase, spc);
  snprintf(buf, sizeof(buf), "%.2f", sp);
  gfxText(FONT_LEVEL3, tx + 14, valBase, buf, sp > DIFF_WARN ? spc : COL_TEXT);
  tft.setFont(NULL); tft.setTextSize(1); tft.setTextColor(COL_MUTED);
  tft.setCursor(tx + 14, valBase + 8); tft.print("V");

  // Per-cell bars: evenly spread over the space left of the spread card, voltage above
  // (level 3, the page's primary fact), cell index below (classic size 1, muted).
  const int n = bat.cellCountL > 0 ? bat.cellCountL : 1;
  const int barW = 26, areaR = dx - SP_3;
  const int pitch = n > 1 ? (areaR - inX - barW) / (n - 1) : 0;
  for (int i = 0; i < n; i++) {
    int x = inX + i * pitch, mid = x + barW / 2;
    float v = bat.cellL[i];
    bool dead = v < CELL_V_DEAD;
    uint16_t col = cellColor(v);
    float frac = (v - CELL_V_MIN) / (CELL_V_MAX - CELL_V_MIN);
    if (frac < 0) frac = 0; if (frac > 1) frac = 1;
    int fh = (int)(frac * barH);
    tft.fillRect(x, barTop, barW, barH - fh, COL_PANEL3);                    // empty track
    if (fh > 0) tft.fillRect(x, barTop + barH - fh, barW, fh, col);
    if (dead) tft.drawRect(x, barTop, barW, barH, COL_RED);                  // empty + ringed = dead

    snprintf(buf, sizeof(buf), "%.2f", v);
    int16_t bx, by; uint16_t tw, th;
    tft.setFont(FONT_LEVEL3); tft.setTextSize(1);
    tft.getTextBounds(buf, 0, 0, &bx, &by, &tw, &th);
    gfxText(FONT_LEVEL3, mid - (int)tw / 2 - bx, barTop - 5, buf, dead ? COL_RED : COL_TEXT);

    snprintf(buf, sizeof(buf), "C%d", i + 1);
    tft.setFont(NULL); tft.setTextSize(1); tft.setTextColor(COL_MUTED);
    tft.setCursor(mid - (int)strlen(buf) * 3, barTop + barH + 5); tft.print(buf);
  }

  // ---- Bank H row ----
  // 36 V dual bank: title + "total only" + the measured total. 18 V single bank: the row
  // stays (so the page doesn't change shape between packs) but reads muted, "--" for the
  // value, and the subtitle says why (an 18 V pack has no bank H at all).
  const int hy = cy + ch + 6, hh = 34;                   // 176..210, footer at 216
  drawCard(cx, hy, cw, hh, false, RADIUS_MD);
  if (!bat.is18V) {
    bankTitle(inX, hy + 16, tr(S_BANK_H), tr(S_TOTAL_ONLY), COL_TEXT);
    snprintf(buf, sizeof(buf), "%.2f V", bat.bankHV);
    gfxRight(inR, hy + 23, buf, COL_TEXT);
  } else {
    snprintf(buf, sizeof(buf), "%s %s", tr(S_18V), tr(S_SINGLE));
    bankTitle(inX, hy + 16, tr(S_BANK_H), buf, COL_MUTED);
    gfxRight(inR, hy + 23, "--", COL_MUTED);
  }

  footer(S_HINT_TURN, S_COUNT, S_HINT_BACK);
}

// One fault-list entry (the design mockup, screen 4): filled warning triangle in the entry's own
// errclass severity color (never fixed), a white 9pt title, then the register reference
// (muted -- the mockup's accent-colored reference was unreadable at size 1 in HiKOKI green)
// followed by dimmer context when there is any (spread, temperature, voltage). The mockup's
// ">" chevrons are left out: there is no per-fault detail page.
static const int FAULT_ROW_GAP = SP_1;   // FAULT_ROW_H: ui_theme.h
// Every issue the Faults page and the full list show, in display order: dead cells, fuse,
// each R1003 code named by OUR errclass family, the broken mask, the R1009 history flag.
// One builder for both screens so they can never disagree on what counts as a fault.
// Error family -> translated title (errclass.h order). The Faults page's own UI strings;
// errclass.cpp's mvErrFamilyLabel() stays the English label for anything not on screen.
static StrId famStr(MvErrFamily f) {
  switch (f) {
    case MVF_OVERCHARGE:    return S_FAM_OVERCHARGE;
    case MVF_SHORT:         return S_FAM_SHORT;
    case MVF_TEMP_SENSOR:   return S_FAM_TEMP_SENSOR;
    case MVF_OVERCHARGE1:   return S_FAM_OVERCHARGE1;
    case MVF_OVERCURRENT:   return S_FAM_OVERCURRENT;
    case MVF_HIGH_TEMP:     return S_FAM_HIGH_TEMP;
    case MVF_UNBALANCE:     return S_FAM_UNBALANCE;
    case MVF_CELL_ABNORMAL: return S_FAM_CELL_ABNORMAL;
    case MVF_SYSTEM:        return S_FAM_SYSTEM;
    case MVF_BROKEN_DETECT: return S_FAM_BROKEN;
    case MVF_OVERDISCHARGE: return S_FAM_OVERDISCHARGE;
    case MVF_PARTIAL_CHG:   return S_FAM_PARTIAL;
    default:                return S_FAM_NONE;
  }
}

struct FaultItem { char title[48]; char ref[24]; char ctx[28]; uint16_t color; };   // 3 B per JA char (D41)
static const int FAULT_LOCK_ROWS = 12;             // live lock bits listed (7 bytes x 8 bits max)
static const int FAULT_MAX = 5 + 1 + FAULT_LOCK_ROWS + 2 + 1 + 10 + 1;   // cells + fuse + lock bits + pack/maker + first trip + codes + history
static FaultItem faultItems[FAULT_MAX];

static int collectFaults() {
  int n = 0;
  for (int i = 0; i < bat.cellCountL && n < FAULT_MAX; i++) {
    if (bat.cellL[i] < CELL_V_DEAD) {
      FaultItem &f = faultItems[n++];
      snprintf(f.title, sizeof(f.title), tr(S_FLT_CELL_DEAD), i + 1);
      snprintf(f.ref, sizeof(f.ref), "R1004[%d]", i + 6);
      snprintf(f.ctx, sizeof(f.ctx), "%.2f V", bat.cellL[i]);
      f.color = COL_RED;
    }
  }
  if (bat.fuseBlown && n < FAULT_MAX) {
    FaultItem &f = faultItems[n++];
    snprintf(f.title, sizeof(f.title), "%s", tr(S_FLT_FUSE)); snprintf(f.ref, sizeof(f.ref), "R1004[25]");
    f.ctx[0] = 0; f.color = COL_RED;
  }
  // Every live lock BIT of the seven lock bytes, named by what it is about: a characterised
  // (model, bit) pair is the yellow REPAIRABLE candidate, any other set bit is orange
  // (uncharacterised, never unlocked).
  // Listed first: the live state outranks the logged history. At most FAULT_LOCK_ROWS rows.
  int lockRows = 0;
  for (int i = 0; i < 7 && n < FAULT_MAX; i++) {
    for (int bit = 0; bit < 8 && n < FAULT_MAX && lockRows < FAULT_LOCK_ROWS; bit++) {
      if (!((bat.lockFlags[i] >> bit) & 1)) continue;
      lockRows++;
      FaultItem &f = faultItems[n++];
      bool known = mvBitCharacterised(bat.modelId, i, bit);
      snprintf(f.title, sizeof(f.title), "%s", tr(mvLockClassStr(mvLockBitClass(i, bit))));
      if (i < 6) snprintf(f.ref, sizeof(f.ref), "R1004[%d] b%d", 17 + i, bit);
      else       snprintf(f.ref, sizeof(f.ref), "R1016[69] b%d", bit);
      snprintf(f.ctx, sizeof(f.ctx), "%s", known ? tr(S_CTX_CLEARABLE) : "");
      f.color = known ? COL_YELLOW : COL_ORANGE;
    }
  }
  // The pack's own lock and the maker's per-model mask: context lines, never the verdict.
  if (bat.lockedFw && n < FAULT_MAX) {
    FaultItem &f = faultItems[n++];
    snprintf(f.title, sizeof(f.title), "%s", tr(S_FLT_PACKLOCK)); snprintf(f.ref, sizeof(f.ref), "LED");
    f.ctx[0] = 0; f.color = COL_MUTED;
  }
  if (bat.makerKnown && bat.makerBroken && n < FAULT_MAX) {
    FaultItem &f = faultItems[n++];
    snprintf(f.title, sizeof(f.title), "%s", tr(S_FLT_MAKER)); snprintf(f.ref, sizeof(f.ref), "%s", bat.model);
    f.ctx[0] = 0; f.color = COL_MUTED;
  }
  // The first trip: what the pack's R1016 fault snapshot holds (the lock bytes at the first
  // qualifying logged event since the last reset), named by its most severe bit class. Shown even
  // when the live bytes have since cleared; history, never the verdict.
  if (bat.tripValid && n < FAULT_MAX) {
    MvLockClass tc = mvTripClass(bat.modelId, bat.tripFlags);
    if (tc != LC_NONE) {
      FaultItem &f = faultItems[n++];
      snprintf(f.title, sizeof(f.title), "%s", tr(mvLockClassStr(tc)));
      snprintf(f.ref, sizeof(f.ref), "R1016[16..21]");
      snprintf(f.ctx, sizeof(f.ctx), "%s", tr(S_CTX_FIRST_TRIP));
      f.color = COL_MUTED;
    }
  }
  for (int i = 0; i < bat.errorCodeCount && i < 10 && n < FAULT_MAX; i++) {
    FaultItem &f = faultItems[n++];
    MvErrFamily fam = (MvErrFamily)bat.errorFam[i];
    MvErrClass  cls = mvErrClass(fam);
    f.color = cls == MVC_FAULT ? COL_RED : (cls == MVC_SUSPECT ? COL_ORANGE : COL_MUTED);
    snprintf(f.title, sizeof(f.title), "%s", tr(famStr(fam)));
    snprintf(f.ref, sizeof(f.ref), "R1003:%u", bat.errorCode[i]);
    f.ctx[0] = 0;   // live measurement next to the logged code, where one exists
    if (fam == MVF_UNBALANCE)      snprintf(f.ctx, sizeof(f.ctx), tr(S_CTX_SPREAD), bat.cellSpreadL);
    else if (fam == MVF_HIGH_TEMP) snprintf(f.ctx, sizeof(f.ctx), tr(S_CTX_NOW), (int)bat.tempC);
  }
  if (bat.hasErrorHistory && n < FAULT_MAX) {
    FaultItem &f = faultItems[n++];
    snprintf(f.title, sizeof(f.title), "%s", tr(S_FLT_HISTORY)); snprintf(f.ref, sizeof(f.ref), "R1009");
    f.ctx[0] = 0; f.color = COL_MUTED;
  }
  return n;
}

int faultListCount() { return collectFaults(); }

// Faults page, rebuilt on the design mockup: the shared status card (verdict + ACTION line + the
// logged-code count badge), then as many fault rows as fit (3) and a "+N more" line for the
// rest -- a click opens the full, scrollable list (drawFaultList). The reset-confidence row
// stays on the Repair flow's Diagnose step: Faults says what is wrong, Diagnose what to do.
void drawFaults() {
  header(tr(S_FAULTS));
  pageDots((int)state - DASHBOARD, 5);
  int y = HEADER_H + 6;
  statusCard(y, tr(verdictAction(bat, verdict)), bat.errorCodeCount);
  y += STATUS_H + 4;                                        // rows 98..129, 133..164, 168..199

  const int footerTop = SCREEN_H - FOOTER_H;
  int total = collectFaults();
  // Reserve a 14px "+N more" line only when the list will actually overflow.
  const bool overflow = y + total * (FAULT_ROW_H + FAULT_ROW_GAP) - FAULT_ROW_GAP > footerTop - 2;
  const int bottom = overflow ? footerTop - 14 : footerTop - 2;
  int shown = 0;
  for (; shown < total && y + FAULT_ROW_H <= bottom; shown++) {
    const FaultItem &f = faultItems[shown];
    y = faultCard(y, f.color, f.title, f.ref, f.ctx) + FAULT_ROW_GAP;
  }

  tft.setFont(NULL); tft.setTextSize(1); tft.setTextColor(COL_MUTED);
  if (total > shown) {
    tft.setCursor(SP_3 + SP_2, y + 1); tft.printf(tr(S_MORE_FMT), total - shown);
  } else if (shown == 0) {
    tft.setCursor(SP_3 + SP_2, y + 8); tft.print(tr(S_NO_FAULT));
  }

  if (total > 0) footer(S_HINT_TURN, S_HINT_CLICK_ALL, S_HINT_BACK);
  else           footer(S_HINT_TURN, S_COUNT, S_HINT_BACK);
}

// Full fault list (click on Faults): the same rows as the page, all of them, FAULT_LIST_ROWS
// at a time; the encoder scrolls one row per detent (faultScroll, clamped in ui_nav.cpp).
// Position "first-last / total" sits at the right of the footer.
// Rows + footer only (no header, no fillScreen): what a scroll step repaints. Every visible
// slot is a full-width card that fills its own rectangle, and scrolling only happens when all
// FAULT_LIST_ROWS slots are occupied, so nothing stale can be left between them.
void drawFaultListBody() {
  int total = collectFaults();
  int maxScroll = total > FAULT_LIST_ROWS ? total - FAULT_LIST_ROWS : 0;
  if (faultScroll > maxScroll) faultScroll = maxScroll;
  if (faultScroll < 0) faultScroll = 0;
  int y = HEADER_H + 6;                                     // 38..69 ... 178..209, footer 216
  int k = faultScroll;
  for (; k < total && k < faultScroll + FAULT_LIST_ROWS; k++) {
    const FaultItem &f = faultItems[k];
    y = faultCard(y, f.color, f.title, f.ref, f.ctx) + FAULT_ROW_GAP;
  }
  if (total > FAULT_LIST_ROWS) {
#if BOARD_HAS_TOUCH
    const StrId back = S_T_CENTRE_BACK;     // the edges scroll, so it is the centre that goes back
#else
    const StrId back = S_HINT_CLICK_BACK;
#endif
    char h[64], pos[16];
    hintText(h, sizeof(h), S_HINT_TURN_SCROLL, back, false);
    snprintf(pos, sizeof(pos), "%d-%d / %d", faultScroll + 1, k, total);
    drawFooterHint(h, pos);
  } else {
    footer(S_HINT_CLICK_BACK);
  }
}

void drawFaultList() {
  header(tr(S_FAULTS));
  drawFaultListBody();
}

// Usage page (R1010 telemetry) — the richer data HiKOKI exposes over Makita (S4 point 7).
// Kept DIGESTIBLE: the lifetime charge count as the headline, then a compact per-tool
// table. Tool IDs are RAW (names resolve in PackScope, D26) — shown as #/ID/Uses.
// h:mm from a whole-seconds duration (the R1010 work-time fields).
static void fmtHM(uint32_t s, char *out, size_t n) {
  snprintf(out, n, "%luh%02lu", (unsigned long)(s / 3600), (unsigned long)((s % 3600) / 60));
}

// Most-used-first order over the populated R1010 slots -- a view order, the slot table in
// `bat` is not reordered. Shared by the Usage hero (top 2) and the full list.
static int toolsByUse(int *order) {
  int n = bat.toolUsageCount < 10 ? bat.toolUsageCount : 10;
  for (int i = 0; i < n; i++) order[i] = i;
  for (int i = 1; i < n; i++)                       // insertion sort, n <= 10
    for (int j = i; j > 0 && bat.toolCount[order[j]] > bat.toolCount[order[j - 1]]; j--) {
      int t = order[j]; order[j] = order[j - 1]; order[j - 1] = t;
    }
  return n;
}

// Usage page (R1010 telemetry), rebuilt on the design mockup: a CHARGES hero card, then the four work-time totals as a 2x2
// grid of icon cards. One addition the mockup doesn't have, required by D30 (tool ID + our
// own category label ship on this page): the hero's right half, empty in the mockup, holds
// the two most-used tools (category + uses, ID under it) and a "+N" when more slots are
// populated. The old full-width ID/Category/Uses table under the grid is gone -- at the
// mockup's card sizes it only ever had room for one row anyway.
void drawUsage() {
  header(tr(S_USAGE));
  pageDots((int)state - DASHBOARD, 5);
  char buf[48], lb[24];

  // ---- Hero: charges (left) + top tools (right) ----
  const int hx = SP_3, hw = SCREEN_W - 2 * SP_3, hy = HEADER_H + 6, hh = 62;   // 38..100
  drawCard(hx, hy, hw, hh, false, RADIUS_MD);
  iconRefresh(hx + 24, hy + hh / 2, COL_ACCENT, ICON_SCALE_TILE);
  const int tx = hx + 52;
  tft.setFont(NULL); tft.setTextSize(1); tft.setTextColor(COL_MUTED);
  tft.setCursor(tx, hy + 8); tft.print(upperLabel(tr(S_CHARGES), lb, sizeof(lb)));
  snprintf(buf, sizeof(buf), "%u", bat.chargeCount);
  gfxText(FONT_LEVEL2, tx, hy + 45, buf, COL_TEXT);
  tft.setFont(NULL); tft.setTextSize(1); tft.setTextColor(COL_MUTED);
  tft.setCursor(tx, hy + 50); tft.print(tr(S_TOTAL_CYCLES));

  const int divX = hx + 150, rx = divX + SP_2, rr = hx + hw - SP_2;   // tools column 170..300
  tft.drawFastVLine(divX, hy + SP_2, hh - 2 * SP_2, COL_BORDER);
  tft.setTextColor(COL_MUTED);
  tft.setCursor(rx, hy + 8 - wideDy(2)); tft.print(upperLabel(tr(S_LAUNCHER_TOOLS), lb, sizeof(lb)));
  if (bat.toolUsageCount == 0) {
    tft.setCursor(rx, hy + 24); tft.print(tr(S_NO_USAGE));
  } else {
    // Two most-used slots; the rest is one click away (drawToolList).
    int order[10];
    int n = toolsByUse(order), shown = n < 2 ? n : 2;
    int more = n - shown;
    if (more > 0) {
      snprintf(buf, sizeof(buf), "+%d", more);
      tft.setCursor(rr - txtW(buf, 1), hy + 8); tft.print(buf);
    }
    for (int k = 0; k < shown; k++) {
      int i = order[k], ry = hy + 20 - wideDy(1) + k * 21;   // JA/KO: 12 px glyphs need 2 px more room (D41)
      tft.setTextColor(COL_TEXT);
      tft.setCursor(rx, ry + wideDy(1)); tft.print(toolCategoryNameFor(bat.toolId[i]));
      snprintf(buf, sizeof(buf), "%u", bat.toolCount[i]);
      tft.setCursor(rr - txtW(buf, 1), ry + wideDy(1)); tft.print(buf);
      tft.setTextColor(COL_MUTED2);
      snprintf(buf, sizeof(buf), "%s %u", tr(S_ID), bat.toolId[i]);
      tft.setCursor(rx, ry + 9 + wideDy(2)); tft.print(buf);
    }
  }

  // ---- Work-time grid ----
  char t1[10], t2[10], t3[10], t4[10];
  fmtHM(bat.wakeTimeS, t1, sizeof(t1));
  fmtHM(bat.workTime36S, t2, sizeof(t2));
  fmtHM(bat.workTime18BrushlessS, t3, sizeof(t3));
  fmtHM(bat.workTime18BrushS, t4, sizeof(t4));
  const int kw = (hw - SP_2) / 2, kh = 48, kx1 = hx + kw + SP_2;
  int y = hy + hh + 6;                                    // 106..154, 160..208, footer 216
  kpiCard(hx,  y, kw, kh, iconClock, tr(S_WAKE_TIME), t1, COL_TEXT);
  kpiCard(kx1, y, kw, kh, iconClock, tr(S_WORK_36V), t2, COL_TEXT);
  y += kh + 6;
  kpiCard(hx,  y, kw, kh, iconBrush, tr(S_WORK_18_BL), t3, COL_TEXT);
  kpiCard(kx1, y, kw, kh, iconBrush, tr(S_WORK_18_BRUSH), t4, COL_TEXT);

  // Click opens the full tool list (drawToolList) whenever there is one to open.
  if (bat.toolUsageCount > 0) footer(S_HINT_TURN, S_HINT_CLICK_TOOLS, S_HINT_BACK);
  else                        footer(S_HINT_TURN, S_COUNT, S_HINT_BACK);
}

// Full tool list (click on Usage): every populated slot, most-used first -- rank, our own
// category label, raw ID, uses (D30: ID + category, never the vendor model name). Ten slots
// max at a 14px pitch fit the content zone as-is, so there is no scrolling to manage.
void drawToolList() {
  header(tr(S_LAUNCHER_TOOLS));
  char buf[24], lb[24];
  const int cx = SP_3, cw = SCREEN_W - 2 * SP_3, cy = HEADER_H + 6, ch = 172;   // 38..210
  const int xRank = cx + SP_3, xCat = xRank + 20, xId = cx + 158, xR = cx + cw - SP_3;
  drawCard(cx, cy, cw, ch, false, RADIUS_MD);

  tft.setFont(NULL); tft.setTextSize(1); tft.setTextColor(COL_MUTED);
  int y = cy + 8;
  tft.setCursor(xRank, y); tft.print(tr(S_RANK));
  tft.setCursor(xCat, y);  tft.print(upperLabel(tr(S_CATEGORY), lb, sizeof(lb)));
  tft.setCursor(xId, y);   tft.print(upperLabel(tr(S_ID), lb, sizeof(lb)));
  upperLabel(tr(S_USES), lb, sizeof(lb));
  tft.setCursor(xR - txtW(lb, 1), y); tft.print(lb);
  tft.drawFastHLine(cx + SP_2, y + 12, cw - 2 * SP_2, COL_BORDER);

  int order[10];
  int n = toolsByUse(order);
  y += 20;
  if (n == 0) { tft.setCursor(xCat, y); tft.print(tr(S_NO_USAGE)); }
  for (int k = 0; k < n; k++, y += 14) {
    int i = order[k];
    tft.setTextColor(COL_MUTED2);
    snprintf(buf, sizeof(buf), "%d", k + 1);     tft.setCursor(xRank, y); tft.print(buf);
    tft.setTextColor(COL_TEXT);
    tft.setCursor(xCat, y); tft.print(toolCategoryNameFor(bat.toolId[i]));
    tft.setTextColor(COL_MUTED2);
    snprintf(buf, sizeof(buf), "%u", bat.toolId[i]); tft.setCursor(xId, y); tft.print(buf);
    tft.setTextColor(COL_TEXT);
    snprintf(buf, sizeof(buf), "%u", bat.toolCount[i]);
    tft.setCursor(xR - (int)strlen(buf) * 6, y); tft.print(buf);
  }
  footer(S_HINT_CLICK_BACK);
}

// Identity page -- the ring's 5th page, rebuilt on the design mockup: four stacked drawField() cards,
// MODEL / SW VERSION / SERIAL / PRODUCED. SW VERSION (R1001[4], BMS firmware) stands where
// the mockup has "DEVICE ID / id 2": that placeholder is the model's own numeric code, a
// duplicate of the line above, not a per-unit ID. Cards are 40px with 5px
// gaps -- 38..213, the footer starts at 216 (the doc's literal 44px cards overflow 240).
void drawIdentity() {
  header(tr(S_IDENTITY));
  pageDots((int)state - DASHBOARD, 5);
  char buf[24];

  const int fx = SP_3, fw = SCREEN_W - 2 * SP_3, fh = 40, fgap = 5;
  int y = HEADER_H + 6;

  drawField(fx, y, fw, fh, iconBattery, tr(S_MODEL), bat.model);
  y += fh + fgap;
  snprintf(buf, sizeof(buf), "v%u", bat.swVersion);
  drawField(fx, y, fw, fh, iconCode, tr(S_SW_VERSION), buf);
  y += fh + fgap;
  drawField(fx, y, fw, fh, iconBarcode, tr(S_SERIAL), bat.serial[0] ? bat.serial : tr(S_UNKNOWNV));
  y += fh + fgap;
  // Plausible only if month/day are in range; the register can read all-zero on a pack
  // that never had this field written (same honest-"?" convention as PocketOBI/LXT).
  if (bat.mfgM >= 1 && bat.mfgM <= 12 && bat.mfgD >= 1 && bat.mfgD <= 31)
    snprintf(buf, sizeof(buf), "20%02u-%02u-%02u", bat.mfgY, bat.mfgM, bat.mfgD);
  else
    snprintf(buf, sizeof(buf), "%s", tr(S_UNKNOWNV));
  drawField(fx, y, fw, fh, iconCalendar, tr(S_MFG_DATE), buf);

  footer(S_HINT_TURN, S_COUNT, S_HINT_BACK);
}

// ---- Launcher (2x2 big tiles) ----
// D35 §1 lockstep screen: same tile geometry, same bitmap icon set (icons_bitmaps.h,
// literally identical asset to PocketOBI's), same fixed offsets (icon y+6, tile-0
// status line y+48, label y+74, v2.5: TILE_ICON_Y/INFO_Y/LABEL_Y of the shared tokens) as PocketOBI/display.cpp's drawLauncher() — tw/th come
// out numerically identical on both trees (same 320x240 panel, same HEADER_H, same gap),
// so mirroring the fixed offsets instead of BSL's own th-relative ones is what actually
// keeps the two screens structurally identical. Only the per-tile accent colors and the
// strings differ (BSL's own COL_* palette / i18n table).
// One Launcher tile, complete (chrome + icon + status line + label). Drawn on its own so a
// selection change repaints just the two tiles involved (redrawSelection) instead of the
// whole screen -- the full fillScreen() per encoder detent was a visible black flash (bench,
// 2026-09-25). Each tile's fill covers its own rectangle, so no separate clear is needed.
// v2.5 (lockstep with PocketOBI): the grid sits in the content zone (gutter 12, 6 below the
// header) so the footer hint fits under it; 144x82 tiles, PocketOBI's TILE_W/TILE_H. Shared with
// touchHit(), so a tap lands on the tile that is drawn there.
static const int LT_GAP = 8, LT_TOP = HEADER_H + 6, LT_BOTTOM = SCREEN_H - FOOTER_H - 6;
static const int LT_W = (SCREEN_W - 2 * SP_3 - LT_GAP) / 2, LT_H = (LT_BOTTOM - LT_TOP - LT_GAP) / 2;
static void drawLauncherTile(int i) {
  const int gap = LT_GAP, top = LT_TOP, tw = LT_W, th = LT_H;
  int x = (i % 2) ? SP_3 + tw + gap : SP_3, y = (i / 2) ? top + th + gap : top;
  bool sel = (launcherIndex == i);
  drawTile(x, y, tw, th, sel);
  int cx = x + tw / 2;
  const uint8_t *ic = (i == 0) ? ICON_BATTERY : (i == 1) ? ICON_REPAIR
                     : (i == 2) ? ICON_TOOLS  : ICON_INFO;
  uint16_t icc = (i == 0) ? (bat.valid ? verdictColor(verdict) : COL_MUTED)
               : (i == 1) ? COL_ORANGE : (i == 2) ? COL_ACCENT : COL_CYAN;
  tft.drawBitmap(cx - ICON_W / 2, y + 6, ic, ICON_W, ICON_H, icc);
  if (i == 0) {   // Battery: V + verdict under the icon (verdict colour)
    char ms[48];    // 2-byte script: RU "НУЖНА РАЗБЛОКИРОВКА" alone is 37 bytes
    if (bat.valid) { snprintf(ms, sizeof(ms), "%.1fV %s", bat.packV, verdictText(verdict));
                      if (txtW(ms, 1) > tw - 8) snprintf(ms, sizeof(ms), "%s", verdictText(verdict));  // too wide (RU, BG): verdict only (as PocketOBI)
                      tft.setTextColor(verdictColor(verdict)); }
    else           { snprintf(ms, sizeof(ms), "%s", tr(S_NO_PACK)); tft.setTextColor(COL_MUTED); }
    tft.setFont(NULL); tft.setTextSize(1);
    tft.setCursor(cx - txtW(ms, 1) / 2, y + 48); tft.print(ms);
  }
  StrId label = (i == 0) ? S_LAUNCHER_BATTERY : (i == 1) ? S_LAUNCHER_REPAIR
              : (i == 2) ? S_LAUNCHER_TOOLS  : S_LAUNCHER_ABOUT;
  gfxCenter(FONT_LEVEL3, cx, y + 74, tr(label), sel ? COL_HEAD : COL_TEXT);
}

void drawLauncher() {
  header("PocketOBI");
  for (int i = 0; i < 4; i++) drawLauncherTile(i);
  footer(S_HINT_TURN_SELECT, S_HINT_CLICK_OPEN);
}

// ---- Repair flow: Diagnose -> Confirm -> (busy) -> Result around resetLockout(), matching
// PocketOBI's wizard shape (D35 lockstep shell: same three steps, same dots, same click/turn
// roles). Rebuilt 2026-09-25 on the ring pages' components (statusCard, icon-well cards,
// drawButton) -- the flow and every decision it shows are
// unchanged; only the composition is. ----

// Confidence rating -> color / word / one-line why. One place, used by Diagnose and Confirm.
static uint16_t rcColor(ResetConfidence rc) {
  return rc == RC_LIKELY ? COL_GREEN : (rc == RC_POSSIBLE || rc == RC_FUTILE) ? COL_YELLOW : COL_MUTED;
}
static StrId rcWord(ResetConfidence rc) {
  return rc == RC_LIKELY ? S_RC_LIKELY_W : rc == RC_POSSIBLE ? S_RC_POSSIBLE_W
       : rc == RC_FUTILE ? S_RC_FUTILE_W : S_RC_NONE_W;
}
static StrId rcWhy(ResetConfidence rc) {
  return rc == RC_LIKELY ? S_RC_LIKELY_WHY : rc == RC_POSSIBLE ? S_RC_POSSIBLE_WHY
       : rc == RC_FUTILE ? S_RC_FUTILE_WHY : S_RC_NONE_WHY;
}

// Small uppercase muted card label (classic size 1) -- the kpiCard/drawField label style.
static void cardLabel(int x, int y, StrId s) { cardLabel(x, y, tr(s)); }

// Step 1/3: what the engine concluded, what to do, and how likely a reset is to help.
void drawDiagnoseReset() {
  header(tr(S_LAUNCHER_REPAIR));
  pageDots(0, 3);
  const int cx = SP_3, cw = SCREEN_W - 2 * SP_3;
  int y = HEADER_H + 6;
  statusCard(y, tr(verdictReason(bat, verdict)));                     // 38..94
  y += STATUS_H + 6;

  // Recommended action: icon well + label + the geste (same shape as drawField).
  drawCard(cx, y, cw, 50, false, RADIUS_MD);                          // 100..150
  const int well = 28, wx = cx + SP_2, wy = y + 11;
  tft.fillRoundRect(wx, wy, well, well, RADIUS_SM, COL_PANEL2);
  tft.drawRoundRect(wx, wy, well, well, RADIUS_SM, COL_BORDER);
  iconKey(wx + well / 2, wy + well / 2, COL_ACCENT, ICON_SCALE_HEADER);
  cardLabel(wx + well + SP_3, y + 11, S_LBL_ACTION);
  gfxText(FONT_LEVEL3, wx + well + SP_3, y + 36, tr(verdictAction(bat, verdict)), COL_TEXT);
  y += 50 + 6;

  // Reset confidence, bordered in its own color (D28, D83: LIKELY / POSSIBLE go on to Confirm).
  ResetConfidence rc = resetConfidence(bat, verdict);
  uint16_t rcc = rcColor(rc);
  // A locked pack the reset does not apply to (it re-locked, or a hardware fault): name that, never
  // "no lockout flag set".
  const bool heldLock = rc == RC_NONE && mvAnyLock(bat.lockFlags);
  tft.fillRoundRect(cx, y, cw, 54, RADIUS_MD, COL_PANEL);            // 156..210
  tft.drawRoundRect(cx, y, cw, 54, RADIUS_MD, rcc);
  cardLabel(cx + SP_3, y + 9, S_LBL_CONFIDENCE);
  tft.fillCircle(cx + 17, y + 29 - wideDy(2), 4, rcc);
  gfxText(FONT_LEVEL3, cx + 28, y + 34 - wideDy(2), tr(heldLock ? S_WARN_NORESET : rcWord(rc)), rcc);
  tft.setFont(NULL); tft.setTextSize(1); tft.setTextColor(COL_MUTED2);
  tft.setCursor(cx + SP_3, y + 41 - wideDy(3)); tft.print(tr(heldLock ? verdictReason(bat, verdict) : rcWhy(rc)));

  footer(S_HINT_CLICK_CONTINUE, S_COUNT, S_TURN_CANCEL);
}

// Confirm's button row (drawButtonPair), shared with touchHit(): on the CYD only the Reset button
// itself may run the write (D46 safety rule).
static const int CONFIRM_BTN_Y = HEADER_H + 6 + 72 + 6 + 36 + 8;   // 160

// Step 2/3: what the write does (worded cautiously: it clears the lockout flag, nothing
// more is claimed), the confidence reminder, and the two choices as real buttons.
void drawConfirmReset() {
  header(tr(S_RESET_LOCKOUT_Q));
  pageDots(1, 3);
  const int cx = SP_3, cw = SCREEN_W - 2 * SP_3;
  int y = HEADER_H + 6;

  drawCard(cx, y, cw, 72, false, RADIUS_MD);                          // 38..110
  cardLabel(cx + SP_3, y + 9, S_LBL_WHAT);
  gfxText(FONT_LEVEL3, cx + SP_3, y + 32, tr(S_WHAT_LINE1), COL_TEXT);
  tft.setFont(NULL); tft.setTextSize(1); tft.setTextColor(COL_MUTED2);
  tft.setCursor(cx + SP_3, y + 40); tft.print(tr(S_WHAT_LINE2));
  tft.setTextColor(MV_RESET_DRYRUN ? COL_YELLOW : COL_MUTED);
  tft.setCursor(cx + SP_3, y + 56); tft.print(MV_RESET_DRYRUN ? "R1012: DRY RUN, no write" : "R1012: 50, 51");
  y += 72 + 6;

  ResetConfidence rc = resetConfidence(bat, verdict);
  uint16_t rcc = rcColor(rc);
  lineCard(y, 36, nullptr, tr(rcWord(rc)), rcc, rcc);                 // 116..152
  y += 36 + 8;

  drawButtonPair(CONFIRM_BTN_Y, tr(S_BTN_CANCEL), tr(S_BTN_RESET));   // 160..208 (= y here)

  footer(S_CLICK_CONFIRM, S_COUNT, S_TURN_CANCEL);
}

// While resetLockout() runs (several seconds: apply -> re-wake -> re-read, up to MV_RESET_ATTEMPTS).
// full=true draws the whole screen once; later calls (the progress callback) repaint only
// the attempt line and the bar inside the card, so there is no flash per attempt.
void drawResetBusy(int attempt, int total, bool full) {
  const int y = HEADER_H + 22;                                        // card 54..164
  if (full) {
    header(tr(S_RESET_LOCKOUT_Q));
    pageDots(1, 3);
    busyCard(y, 110, tr(S_RESETTING), tr(S_KEEP_PACK));
    drawFooterHint(tr(S_PLEASE_WAIT));
  }
  char buf[32]; buf[0] = 0;
  if (attempt > 0) snprintf(buf, sizeof(buf), "%s %d/%d", tr(S_ATTEMPT), attempt, total);
  busyProgress(y, buf, attempt, total);
}

// #94 B3: called when a run ends (ui_nav.cpp), after resetStatus / resetMask* are set. Written, then
// mute or swapped (after = 0xFF): `bat` / `verdict` are still the pre-write read, so there is no
// verdict to show "now" (L33) and the next step is a re-read.
void resetResultCapture() {
  // Only RS_NO_PACK means "written, then no answer" by 0xFF: a run that survived can OR its lock bytes
  // to 0xFF too (review of #94 B3).
  const bool unknown = (resetStatus == RS_NO_PACK && resetMaskAfter == 0xFF);
  resetVerdictAfter = unknown ? V_UNKNOWN : verdict;
  resetNextAfter = unknown ? S_ACT_INVESTIGATE : verdictAction(bat, verdict);
  resetRelockHAfter = !unknown && mvRelockHiddenBank(bat, verdict);
}

// Step 3/3: outcome, before -> after on the register the reset targets (R1004[20],
// refreshed in place by resetLockout()), then the verdict now or the next geste.
void drawResetResult() {
  header(tr(S_RESET_RESULT_HDR));
  pageDots(2, 3);
  const int cx = SP_3, cw = SCREEN_W - 2 * SP_3;
  int y = HEADER_H + 6;

  StrId word, line; uint16_t col;
  const bool lateLock = resetStatus == RS_NO_PACK && resetLastRefusal() == RR_LATE_LOCK;  // it answered (reset.h)
  // #91: on a 36 V pack whose visible cells all passed, the re-lock may be a low cell in bank H,
  // which reports a total only: say so instead of "real fault" alone (the next step names the DMM).
  // #94 B3: everything below the status comes from what the run left (resetVerdictAfter...,
  // ui_nav.cpp), never from the live `bat` / `verdict`, which a bridge reset or a mute end can change.
  const StrId relocks = resetRelockHAfter ? S_RES_RELOCKS_H : S_RES_RELOCKS;
  switch (resetStatus) {
    case RS_CLEARED:  word = S_RES_CLEARED;  line = S_RESET_DONE;   col = COL_GREEN;  break;
    case RS_SURVIVED: word = S_RES_STILL;    line = relocks;        col = COL_YELLOW; break;  // F5: survived every try
    case RS_NOTHING:  word = S_RES_NONE;     line = S_NO_LOCKOUT;   col = COL_MUTED;  break;  // live mask read 0
    case RS_NO_PACK:                                                                          // pack mute
      if (lateLock)               { word = S_CE_PARTIAL_W; line = S_CE_PARTIAL_L2; }          // written, a read missed before
      else if (resetMaskAfter == 0xFF) { word = S_NO_RESPONSE; line = S_KEEP_PACK; }          // written, then mute
      else                        { word = S_RES_NOT_SENT; line = S_NO_RESPONSE; }            // nothing written
      col = COL_YELLOW; break;
    case RS_BAD_REQUEST:                                                                      // refused, nothing written
      word = S_RES_NOT_SENT; col = COL_YELLOW;                                                // re-lock only if it did (L33)
      line = (resetLastRefusal() == RR_SURVIVED) ? relocks : S_RESET_NA;
      break;
    default:          word = S_RES_NOT_SENT; line = S_RESET_BENCH;  col = COL_MUTED;  break;  // write path gated
  }
  statusCardText(y, tr(word), col, tr(line));                         // 38..94
  y += STATUS_H + 6;

  // Before -> After.
  char cbf[24], caf[24];
  snprintf(cbf, sizeof(cbf), "lock 0x%02X", resetMaskBefore);   // OR of the seven lock bytes (reset.h)
  const bool afterMute = (resetStatus == RS_NO_PACK && resetMaskAfter == 0xFF);   // written, then never read again
  if (afterMute) snprintf(caf, sizeof(caf), "lock --");
  else           snprintf(caf, sizeof(caf), "lock 0x%02X", resetMaskAfter);
  beforeAfterCard(y, resetMaskBefore ? tr(S_LOCKEDV) : tr(S_OKSTATE), resetMaskBefore ? COL_YELLOW : COL_GREEN,
                  lateLock ? "--" : afterMute ? tr(S_NO_RESPONSE) : (resetMaskAfter ? tr(S_LOCKEDV) : tr(S_OKSTATE)),
                  afterMute ? COL_MUTED : (resetMaskAfter ? COL_YELLOW : COL_GREEN),
                  cbf, caf);                                          // 100..156
  y += STATUS_H + 6;

  // Verdict now (after the re-read) -- or, when the lockout survived, the next geste; written then
  // never read again: no verdict now (the cached one predates the write), re-read is the next geste.
  if (resetStatus == RS_SURVIVED)                                      // 162..208
    lineCard(y, 46, tr(S_LBL_NEXT), tr((StrId)resetNextAfter), col, col, false);
  else if (afterMute)
    lineCard(y, 46, tr(S_LBL_NEXT), tr((StrId)resetNextAfter), COL_MUTED, COL_BORDER, false);
  else
    lineCard(y, 46, tr(S_LBL_VERDICT_NOW), verdictText((Verdict)resetVerdictAfter),
             verdictColor((Verdict)resetVerdictAfter), COL_BORDER);

  footer(S_HINT_CLICK_BACK);
}

// ---- Tools: PC Bridge / Debug / Settings ----
// Tools / Settings rows, one at a time -- same reason as drawLauncherTile(): a selection
// change repaints two rows, not the screen.
// LIST_ROW_H 40 / LIST_ROW_PITCH 46 (ui_theme.h): rows 38..78, 84..124, 130..170
static void drawToolRow(int i) {
  static const StrId items[3] = { S_TOOL_BRIDGE, S_TOOL_DEBUG, S_TOOL_SETTINGS };
  int y = HEADER_H + 6 + i * LIST_ROW_PITCH;
  bool sel = (toolIndex == i);
  drawListRow(SP_3, y, SCREEN_W - 2 * SP_3, LIST_ROW_H, sel);
  int gx = SP_3 + 22, gy = y + LIST_ROW_H / 2;
  uint16_t ic = sel ? COL_TEXT : COL_ACCENT;
  if      (i == 0) iconBridge(gx, gy, ic);
  else if (i == 1) iconCode(gx, gy, ic);
  else              iconSettings(gx, gy, ic);
  gfxText(FONT_LEVEL3, SP_3 + 44, y + 26, tr(items[i]), sel ? COL_HEAD : COL_TEXT);
}
void drawTools() {
  header(tr(S_LAUNCHER_TOOLS));
  for (int i = 0; i < toolCount; i++) drawToolRow(i);
  footer(S_HINT_TURN_SELECT, S_HINT_CLICK_OPEN, S_HINT_BACK);
}
// Settings rows: same row as Tools (icon + label), the current value as a pill on the right
// (ON green / OFF muted / language code in the accent / bridge ALWAYS green, ON DEMAND muted).
// 3 rows, 4 on the CYD (Calibrate touch): then the pitch tightens so the 4th row clears the footer.
static int settingsPitch() { return settingsCount > 3 ? LIST_ROW_H + FIELD_GAP : LIST_ROW_PITCH; }
static void drawSettingsRow(int i) {
  static const StrId items[4] = { S_SET_FLIP, S_SET_LANG, S_SET_BRIDGE, S_SET_CALIBRATE };
  int y = HEADER_H + 6 + i * settingsPitch();
  bool sel = (settingsIndex == i);
  drawListRow(SP_3, y, SCREEN_W - 2 * SP_3, LIST_ROW_H, sel);
  int gx = SP_3 + 22, gy = y + LIST_ROW_H / 2;
  uint16_t ic = sel ? COL_TEXT : COL_ACCENT;
  if (i == 0) iconRefresh(gx, gy, ic); else if (i == 1) iconDoc(gx, gy, ic);
  else if (i == 2) iconBridge(gx, gy, ic); else iconSettings(gx, gy, ic);
  gfxText(FONT_LEVEL3, SP_3 + 44, y + 26, tr(items[i]), sel ? COL_HEAD : COL_TEXT);
  if (i == 3) {   // Calibrate touch: an action row that opens the calibration, no value pill
    gfxText(FONT_LEVEL3, SCREEN_W - 2 * SP_3 - SP_2, y + 26, ">", COL_ACCENT);
    return;
  }
  const char *val = (i == 0) ? (cfgFlip ? "ON" : "OFF")
                  : (i == 1) ? langCode(lang)
                  : tr(cfgBridgeAlways ? S_BRIDGE_ALWAYS : S_BRIDGE_DEMAND);
  uint16_t pc = (i == 0) ? (cfgFlip ? COL_GREEN : COL_MUTED) : (i == 1) ? COL_ACCENT
              : (cfgBridgeAlways ? COL_GREEN : COL_MUTED);
  drawBadge(SCREEN_W - SP_3 - SP_3 - badgeWidth(val), y + (LIST_ROW_H - 13) / 2, val, pc,
            (i == 1) ? COL_TEXT : COL_BG);
}
void drawSettings() {
  header(tr(S_TOOL_SETTINGS));
  for (int i = 0; i < settingsCount; i++) drawSettingsRow(i);
  // Same footer shape as every other screen: what turning, clicking and Back do here.
  footer(S_HINT_TURN_SELECT, S_HINT_TOGGLE, S_HINT_BACK_TOOLS);
}

// Encoder moved the cursor on a list screen: repaint only the item that lost the selection
// and the one that gained it. Screens without per-item drawing fall back to render().
void redrawSelection(int prev, int cur) {
  switch (state) {
    case LAUNCHER:    drawLauncherTile(prev); drawLauncherTile(cur); break;
    case TOOLS_MV:    drawToolRow(prev);      drawToolRow(cur);      break;
    case SETTINGS_MV: drawSettingsRow(prev);  drawSettingsRow(cur);  break;
    default:          render();                                      break;
  }
}

#if BOARD_HAS_TOUCH
// Which item a tap at (sx, sy) selects on a cursor screen, -1 = none (a gap, or under the last row).
// Geometry stays owned by this file (the same constants that draw the items), so a layout change
// cannot desynchronise the hit-testing. Confirm: 1 = Reset, 0 = Cancel, -1 = anywhere else -- a
// stray tap must never write to the pack. Other screens return 0 (activate() ignores idx there).
int touchHit(UiState s, int sx, int sy) {
  switch (s) {
    case LAUNCHER: {
      const int col = (sx >= SCREEN_W / 2) ? 1 : 0;
      const int row = (sy >= LT_TOP + LT_H + LT_GAP / 2) ? 1 : 0;
      return row * 2 + col;
    }
    case TOOLS_MV: {
      if (sy < HEADER_H + 6) return -1;
      const int i = (sy - (HEADER_H + 6)) / LIST_ROW_PITCH;
      return i < toolCount ? i : -1;
    }
    case SETTINGS_MV: {
      if (sy < HEADER_H + 6) return -1;
      const int i = (sy - (HEADER_H + 6)) / settingsPitch();
      return i < settingsCount ? i : -1;
    }
    case CONFIRM_RESET_MV: {
      const int bw = (CONTENT_W - SP_2) / 2;   // drawButtonPair's split
      if (sy < CONFIRM_BTN_Y || sy >= CONFIRM_BTN_Y + BTN_H) return -1;
      if (sx >= GUTTER && sx < GUTTER + bw) return 0;
      if (sx >= GUTTER + bw + SP_2 && sx < GUTTER + CONTENT_W) return 1;
      return -1;
    }
    default: return 0;
  }
}
#endif

// ---- PC Bridge status ----
// Informational only — unlike PocketOBI's menu-gated PC_BRIDGE, serviceBridge() always
// runs in the background regardless of the displayed page (D29), so there is no
// active/inactive toggle here, just a "seen Ns ago" activity readout.
// PC Bridge: link status, how to connect, and the bridge mode (Settings: always in the
// background, or on demand = only while this page is open) + the contract version PackScope checks.
void drawPcBridge() {
  header(trEn(S_TOOL_BRIDGE));
  char buf[40];
  // "Connected" = a bridge frame within the last 5 s; otherwise waiting (never an error).
  bool linked = bridgeLastMs != 0 && (millis() - bridgeLastMs) < 5000UL;
  if (bridgeLastMs == 0) snprintf(buf, sizeof(buf), "%s", trEn(S_NO_PC_YET));
  else snprintf(buf, sizeof(buf), trEn(S_LAST_SEEN_FMT), (unsigned long)((millis() - bridgeLastMs) / 1000));
  int y = HEADER_H + 6;
  statusCardText(y, trEn(linked ? S_PC_LINKED : S_PC_WAITING), linked ? COL_GREEN : COL_MUTED, buf);
  y += STATUS_H + 6;
  const int cx = SP_3, cw = SCREEN_W - 2 * SP_3;
  drawInfoCard(y, 50, iconBridge, tr(S_LBL_HOWTO), trEn(S_PC_HELP2), trEn(S_PC_HELP1));   // 100..150
  y += 50 + 6;
  snprintf(buf, sizeof(buf), "%s - v%d", trEn(cfgBridgeAlways ? S_BRIDGE_ALWAYS_ON : S_BRIDGE_ON_PAGE), PROTOCOL_VERSION);
  drawField(cx, y, cw, 40, iconCode, trEn(S_LBL_BRIDGE), buf);           // 156..196
  footer(S_HINT_CLICK_BACK, S_COUNT, S_COUNT, true);
}

// ---- Debug / raw: the bench view, register facts, never a verdict input ----
// Debug / raw: the decoded fields as the bench sees them, one key/value per line inside a
// card. Deliberately English and register-level (a bench tool, not a user screen).
static void dbgRow(int y, const char *k, const char *v) { monoKv(SP_3 + SP_3, y, SP_3 + 84, k, v); }
void drawDebugRaw() {
  header(trEn(S_TOOL_DEBUG));
  const int cx = SP_3, cw = SCREEN_W - 2 * SP_3, cy = HEADER_H + 6, ch = 172;   // 38..210
  drawCard(cx, cy, cw, ch, false, RADIUS_MD);
  if (!bat.valid) {
    gfxText(FONT_LEVEL3, cx + SP_3, cy + 26, trEn(S_NO_DATA), COL_MUTED);
    footer(S_HINT_CLICK_BACK, S_COUNT, S_COUNT, true);
    return;
  }
  char v[48];
  int y = cy + 8;
  const int dy = 12;
  snprintf(v, sizeof(v), "%s  id %u  sw v%u", bat.model, bat.modelId, bat.swVersion); dbgRow(y, "MODEL", v); y += dy;
  snprintf(v, sizeof(v), "L %.2fV  H %.2fV  pack %.2fV", bat.bankLV, bat.bankHV, bat.packV); dbgRow(y, "BANKS", v); y += dy;
  snprintf(v, sizeof(v), "%.2f %.2f %.2f %.2f %.2f", bat.cellL[0], bat.cellL[1], bat.cellL[2], bat.cellL[3], bat.cellL[4]);
  dbgRow(y, "CELLS L", v); y += dy;
  snprintf(v, sizeof(v), "spread %.3fV  soc~%d%%", bat.cellSpreadL, (int)(bat.socPct + 0.5f)); dbgRow(y, "", v); y += dy;
  // One temperature (R1004[12,13]) and the signed live current (R1004[3,4], raw units).
  snprintf(v, sizeof(v), "%d C  I %ld", (int)bat.tempC, bat.currentRaw); dbgRow(y, "TEMP/I", v); y += dy;
  snprintf(v, sizeof(v), "fuse %d  led %u", bat.fuseBlown, bat.ledCode); dbgRow(y, "R1004", v); y += dy;
  // The seven lock bytes (R1004[17..22], R1016[69]), then the pack's own lock (P) and the
  // maker's mask (M, '?' = no mask for this model). R1016 not read: its byte shows "--", not a
  // clear 00 (#94 B-3: the reading counts it as 0, the bench must see that it was never read).
  char b7[4];
  if (bat.answered1016) snprintf(b7, sizeof(b7), "%02X", bat.lockFlags[6]);
  else                  strcpy(b7, "--");
  snprintf(v, sizeof(v), "%02X %02X %02X %02X %02X %02X %s P%d M%c", bat.lockFlags[0], bat.lockFlags[1],
           bat.lockFlags[2], bat.lockFlags[3], bat.lockFlags[4], bat.lockFlags[5], b7,
           bat.lockedFw, bat.makerKnown ? (bat.makerBroken ? '1' : '0') : '?');
  dbgRow(y, "LOCK", v); y += dy;
  // The R1016 fault snapshot (the first qualifying event since the last reset, not the live
  // reading): banks, temperature, current, then its six lock bytes (R1004[17..22] order).
  if (bat.storedValid)
    snprintf(v, sizeof(v), "L %.2fV H %.2fV %dC I %ld", bat.storedBankLV, bat.storedBankHV,
             (int)bat.storedTempC, bat.storedCurrentRaw);
  else
    strcpy(v, bat.answered1016 ? "-" : "not read");
  dbgRow(y, "R1016", v); y += dy;
  if (bat.tripValid)
    snprintf(v, sizeof(v), "%02X %02X %02X %02X %02X %02X  io %u/%u f%d", bat.tripFlags[0], bat.tripFlags[1],
             bat.tripFlags[2], bat.tripFlags[3], bat.tripFlags[4], bat.tripFlags[5], bat.tripIo[0],
             bat.tripIo[1], (int)bat.tripFuse);
  else
    strcpy(v, "-");
  dbgRow(y, "1ST TRIP", v); y += dy;
  // R1003 codes, all ten slots on two lines (code:family).
  for (int line = 0; line < 2; line++) {
    v[0] = 0;
    for (int i = line * 5; i < line * 5 + 5 && i < bat.errorCodeCount; i++) {
      char one[12]; snprintf(one, sizeof(one), "%u:%u ", bat.errorCode[i], bat.errorFam[i]);
      strncat(v, one, sizeof(v) - strlen(v) - 1);
    }
    if (line == 0 && bat.errorCodeCount == 0) strcpy(v, "-");
    if (line == 0 || v[0]) { dbgRow(y, line == 0 ? "R1003" : "", v); y += dy; }
  }
  snprintf(v, sizeof(v), "sus %d(%u)  flt %d(%u)  ocv %d", bat.codeSuspect, bat.suspectFam, bat.codeFault,
           bat.faultFam, bat.criticalOverCharge);
  dbgRow(y, "FLAGS", v); y += dy;
  // R1009 grouped counters  -- cross-checked against R1003
  // + physical pack state on both bench packs, not live-triggered.
  snprintf(v, sizeof(v), "OC%u OD%u OI%u HT%u UB%u DE%u", bat.histOverChargeCount, bat.histOverDischargeCount,
           bat.histOverCurrentCount, bat.histHighTempCount, bat.histUnbalanceCount, bat.histDetectErrCount);
  dbgRow(y, "R1009", v); y += dy;
  tft.setTextColor(COL_MUTED2); tft.setCursor(SP_3 + 84, y); tft.print("(cross-checked, not live-tested)");
  footer(S_HINT_CLICK_BACK, S_COUNT, S_COUNT, true);
}

// ---- About: logo + name, no protocol credit (D27) ----
// ---- About easter egg ----
// Same mechanic as PocketOBI's About: each encoder turn replaces the credits with the next line,
// one turn past the last one shows the mock Amiga Guru Meditation, a click dismisses. BSL twist:
// the order is reshuffled on every About entry (each line once, then the crash). ASCII only (the
// classic font has no em dash).
static const char *const ABOUT_EGG[] = {
  "Kickstart your battery.",
  "Workbench Battery Repair System.",
  "Copper list full. Battery empty.",
  "A500 mode: ENABLED. Battery mode: RECOVERED.",
  "Guru Meditation: 0xBATT0001 - insert charged pack.",
  "68000 instructions. 18V battery. Zero regrets.",
  "No batteries were harmed. Some were resurrected.",
  "Amiga would have used NiCd anyway.",
  "Cell detected. Voltage acceptable. Carry on.",
  "Charging... please insert another 18650.",
  "ERROR 0xDEADBAT: cell not found.",
  "Guru Meditation: battery too low.",
  "Guru Meditation 0xBATT3RY.",
  "68000 cells detected.",
};
const int ABOUT_EGG_N = sizeof(ABOUT_EGG) / sizeof(ABOUT_EGG[0]);
static uint8_t aboutOrder[sizeof(ABOUT_EGG) / sizeof(ABOUT_EGG[0])];

void aboutEggShuffle() {
  for (int i = 0; i < ABOUT_EGG_N; i++) aboutOrder[i] = (uint8_t)i;
  for (int i = ABOUT_EGG_N - 1; i > 0; i--) {          // Fisher-Yates
    int j = (int)random(i + 1);
    uint8_t t = aboutOrder[i]; aboutOrder[i] = aboutOrder[j]; aboutOrder[j] = t;
  }
}

// Classic font, word-wrapped and centered from row y (same helper as PocketOBI's, but UTF-8
// safe, D41): the line is built character by character, measured with txtW(), and broken at
// the last space that fits -- or, for text with no space (Japanese), at the last whole
// character that fits. A multi-byte character is never cut.
static void drawWrapCentered(const char *s, int y, uint16_t col, uint8_t size) {
  tft.setFont(NULL); tft.setTextSize(size); tft.setTextColor(col);
  const int maxPx = SCREEN_W - 6 * size, ch = 8 * size;   // = the old "SCREEN_W / cw - 1" characters
  char line[60];
  int n = strlen(s), i = 0;
  while (i < n) {
    int take = 0, lastSpace = -1, w = 0;
    while (i + take < n) {                       // grow the line one character at a time
      int cl = cjkCharLen(s + i + take);
      if (cl > 4) cl = 4;                        // one[] holds a 4-byte UTF-8 sequence at most
      if (cl > n - (i + take)) cl = n - (i + take);   // never read past the terminator
      char one[5]; memcpy(one, s + i + take, cl); one[cl] = 0;
      int cw = txtW(one, size);
      if (w + cw > maxPx || take + cl > (int)sizeof(line) - 1) break;
      if (cl == 1 && s[i + take] == ' ') lastSpace = take;
      w += cw; take += cl;
    }
    if (take == 0) take = 1;                     // pathological: always make progress
    if (i + take < n && s[i + take] != ' ' && lastSpace > 0) take = lastSpace;   // break at the last space that fits (a full line followed by a space breaks there)
    memcpy(line, s + i, take); line[take] = 0;
    tft.setCursor((SCREEN_W - txtW(line, size)) / 2 > 0 ? (SCREEN_W - txtW(line, size)) / 2 : 0, y);
    tft.print(line);
    y += ch + 4; i += take;
    while (i < n && s[i] == ' ') i++;            // eat the break space
  }
}

// Mock Amiga "Guru Meditation": black screen, blinking red border, red text.
static void drawGuruCrash() {
  const uint16_t BLACK = 0x0000;
  if (!aboutCrashDrawn) {                       // blink only on entry
    for (int k = 0; k < 4; k++) {
      tft.fillScreen(BLACK);
      uint16_t bc = (k & 1) ? BLACK : COL_RED;
      for (int t = 0; t < 4; t++) tft.drawRect(16 + t, 60 + t, 288 - 2 * t, 118 - 2 * t, bc);
      delay(220);
    }
    aboutCrashDrawn = true;
  }
  tft.fillScreen(BLACK);
  for (int t = 0; t < 4; t++) tft.drawRect(16 + t, 60 + t, 288 - 2 * t, 118 - 2 * t, COL_RED);
  tft.setFont(NULL); tft.setTextSize(2); tft.setTextColor(COL_RED);
  const char *l1 = "Software Failure.";
  const char *l2 = "Click to continue.";
  tft.setCursor((SCREEN_W - (int)strlen(l1) * 12) / 2, 80);  tft.print(l1);
  tft.setCursor((SCREEN_W - (int)strlen(l2) * 12) / 2, 104); tft.print(l2);
  tft.setTextSize(1);
  const char *l3 = "Guru Meditation #00000004.00C0FFEE";
  tft.setCursor((SCREEN_W - (int)strlen(l3) * 6) / 2, 134); tft.print(l3);
}

// The area under the divider: credits normally, the current egg line once turning started.
// Also what a turn repaints on its own (no full-screen flash).
void drawAboutEggBody() {
  tft.fillRect(0, 137, SCREEN_W, SCREEN_H - FOOTER_H - 137, COL_BG);
  if (aboutEgg == 0) {
    // Credits (left column, 12 px pitch) + QR code (right), PocketOBI's About layout: what this
    // build is, under which terms, and where it lives -- facts only, no protocol credit (D27).
    char built[40]; snprintf(built, sizeof(built), "%s %s", trEn(S_BUILT), __DATE__);
    const int line = FONT_LEVEL4_LINE_H + SP_1, dy = 136;
    int cy = dy + SP_2;
    cardLabel(SP_2, cy, "Decoder");                                     cy += line;
    drawCaption(SP_2, cy, trEn(S_ABOUT_DECODER), COL_TEXT);             cy += line;
    drawCaption(SP_2, cy, "PolyForm Noncommercial 1.0.0", COL_MUTED);   cy += line;
    drawCaption(SP_2, cy, built, COL_MUTED);                            cy += line;
    drawCaption(SP_2, cy, "therepairforge.github.io", COL_MUTED);       cy += line;   // = the QR target
    drawCaption(SP_2, cy, "/hikoki-bsl", COL_MUTED);
    qrBlock(SCREEN_W - QR_PX - SP_6 - SP_2, dy + SP_2, QR_URL, QR_PX, "scan");
#if BOARD_HAS_TOUCH
    footer(S_HINT_BACK, S_COUNT, S_COUNT, true);   // a tap advances the egg, the title bar is Back
#else
    footer(S_HINT_CLICK_BACK, S_COUNT, S_COUNT, true);
#endif
  } else {
    drawWrapCentered(ABOUT_EGG[aboutOrder[aboutEgg - 1]], 150, COL_TEXT, 2);
#if BOARD_HAS_TOUCH
    drawFooterHint("keep tapping...");   // same teaser as PocketOBI, no count on purpose
#else
    drawFooterHint("keep turning...");   // same teaser as PocketOBI, no count on purpose
#endif
  }
}

void drawAbout() {
  // Same composition as PocketOBI's About: logo mark left in its box, "Pocket"+"OBI" name to its right, version + maker
  // line, the house tagline, a divider, then the credits. BSL-specific differences, all
  // deliberate: the gamme line ("HiKOKI BSL") under the name; no protocol credit
  // (D27: nothing here derives from a third-party protocol project); the URL and QR name this repo;
  // the easter egg has its own BSL line list, in random order.
  if (aboutEgg > ABOUT_EGG_N) { drawGuruCrash(); return; }   // one turn past the last line
  header(trEn(S_LAUNCHER_ABOUT));
  const int bx0 = 10, by0 = HEADER_H + 6, bs = 56;                        // box 38..94
  drawLogoBox(bx0, by0, LOGO_PO, LOGO_W, LOGO_H);
  // Name + gamme line, stacked and centered in the region right of the box.
  const int rx0 = bx0 + bs + 10, rcx = rx0 + (SCREEN_W - rx0) / 2;
  drawWordmark(rcx, by0 + 30);
  gfxCenter(FONT_LEVEL3, rcx, by0 + 50, "HiKOKI BSL", COL_TEXT);

  tft.setFont(NULL); tft.setTextSize(1);
  const char *vl = "v" FW_VERSION "   -   The Repair Forge";
  tft.setTextColor(COL_MUTED); tft.setCursor((SCREEN_W - (int)strlen(vl) * 6) / 2, 106); tft.print(vl);
  const char *tag = ". No Guru Meditation required .";
  tft.setTextColor(COL_ACCENT); tft.setCursor((SCREEN_W - (int)strlen(tag) * 6) / 2, 120); tft.print(tag);
  tft.drawFastHLine(10, 136, SCREEN_W - 20, COL_BORDER);

  drawAboutEggBody();
}

// ---- Comm error: readAllData() failed -- no pack / no response ----
// Comm error: the pack did not answer. Attention (yellow), not a fault (red is reserved for a
// real pack fault, D3/D28), then the three things that actually fix it on the bench.
// #77: what the failed wake saw (mvLastWake, protocol.h) picks the screen. T held low with no
// answer = something on the T line but no data: a pack asleep (LED button), a pack this tool cannot
// wake or read (no LED button: not supported), or the wiring -- the tips say all three, the screen
// claims none of them.
// An Old-protocol answer is a pack this firmware does not read: say that, not "no response".
// #94 B1: a wake that answered, then a register that did not come back whole (mvLastRead, decode.h)
// is "read incomplete", never "no response": the pack answered.
void drawCommError() {
  header(tr(S_COMM_ERROR_HDR));
  char w[28];
  int y = HEADER_H + 6;
  const MvCommErrorClass ce = mvCommErrorClass();                 // decode.cpp, host-tested (#94 B-1)
  if (ce == CE_PARTIAL) {                                         // #94 B1: it answered, a register did not
    statusCardText(y, tr(S_CE_PARTIAL_W), COL_YELLOW, tr(S_CE_PARTIAL_L2));
    y += STATUS_H + 6;
    const char *tips[3] = { tr(S_CE_TIP3), tr(S_CHECK_WIRING), tr(S_CE_TIP1) };
    stepListCard(y, 110 - 6, tr(S_LBL_TRY), tips, 3);                // 100..204
  } else if (ce == CE_OLD) {
    statusCardText(y, tr(S_CE_OLD_W), COL_YELLOW, tr(S_CE_OLD_L2));
    y += STATUS_H + 6;
    lineCard(y, 46, tr(S_LBL_NEXT), tr(S_CE_OLD_NEXT), COL_MUTED, COL_BORDER, false);
  } else if (ce == CE_HELD_LOW) {
    statusCardText(y, tr(S_CE_SILENT_W), COL_YELLOW, tr(S_CE_SILENT_L2));
    y += STATUS_H + 6;
    const char *tips[3] = { tr(S_CE_TIP1), tr(S_CE_NOBUS_TIP), tr(S_CHECK_WIRING) };
    stepListCard(y, 110 - 6, tr(S_LBL_TRY), tips, 3);                // 100..204
  } else {
    statusCardText(y, upperLabel(tr(S_NO_RESPONSE), w, sizeof(w)), COL_YELLOW, tr(S_CE_LINE2));
    y += STATUS_H + 6;
    const char *tips[3] = { tr(S_CE_TIP1), tr(S_CHECK_WIRING), tr(S_CE_TIP3) };
    stepListCard(y, 110 - 6, tr(S_LBL_TRY), tips, 3);                // 100..204
  }
  footer(S_HINT_CLICK_BACK);
}

void render() {
  switch (state) {
    case SPLASH:           drawSplash();       break;
    case LAUNCHER:          drawLauncher();     break;
    case DASHBOARD:         drawDashboard();    break;
    case CELLS_BANKS:       drawCellsBanks();   break;
    case FAULTS:            drawFaults();       break;
    case USAGE:             drawUsage();        break;
    case IDENTITY:          drawIdentity();     break;
    case DIAGNOSE_RESET_MV: drawDiagnoseReset(); break;
    case CONFIRM_RESET_MV:  drawConfirmReset(); break;
    case RESET_RESULT_MV:   drawResetResult();  break;
    case TOOLS_MV:           drawTools();        break;
    case SETTINGS_MV:        drawSettings();     break;
    case PC_BRIDGE_MV:       drawPcBridge();     break;
    case DEBUG_RAW_MV:       drawDebugRaw();     break;
    case ABOUT_MV:            drawAbout();        break;
    case TOOL_LIST_MV:        drawToolList();     break;
    case FAULT_LIST_MV:       drawFaultList();    break;
    case COMM_ERROR_MV:      drawCommError();   break;
    default:                drawLauncher();     break;
  }
}

// Boot splash: PocketOBI logo + two-tone name, "Pocket" (teal) + "OBI" (orange), same
// idiom as PocketOBI/display.cpp's drawSplash. House brand big (D27), gamme as
// descriptive subtext (HiKOKI BSL). This splash carries only the house-brand logo mark,
// which is product branding, not a protocol attribution (D27). The
// full name/version/credits now live on the About screen; this splash keeps the
// short version so a screen is never fully blank between "power on" and "first render".
void drawSplash() {
  tft.fillScreen(COL_BG);
  tft.drawBitmap((SCREEN_W - LOGO_W) / 2, 20, LOGO_PO, LOGO_W, LOGO_H, COL_ORANGE);
  drawWordmark(SCREEN_W / 2, 116);
  gfxCenter(FONT_LEVEL3, 160, 146, "HiKOKI BSL", COL_TEXT);
  char v[24]; snprintf(v, sizeof(v), "v%s", FW_VERSION);
  gfxCenter(FONT_LEVEL3, 160, 168, v, COL_MUTED);
  gfxCenter(FONT_LEVEL3, 160, 190, "The Repair Forge", COL_ORANGE);
}
// Under the splash while setup() reads the pack.
void drawSplashReading() { gfxCenter(FONT_LEVEL3, 160, 222, tr(S_CONNECT_MSG), COL_YELLOW); }
