#pragma once
// Board selection + per-board pin map for PocketOBI-BSL (fresh header, DECISIONS.md
// D26/C2 — the D16 MECHANISM ported, not PocketOBI's pins copied). This lives in a
// real .h ON PURPOSE: PlatformIO's .ino->.cpp converter relocates #define
// directives, which breaks an #if/#elif pin chain that sits inside the .ino (both
// board blocks compile, last-wins -> wrong pinout — PocketOBI). A .h is
// included verbatim by both toolchains, so the chain stays exclusive.

// ================= BOARD SELECTION =================
// Exactly one carrier board, as a plain #define so "open PocketOBI-BSL.ino in the
// Arduino IDE and flash" works with no external build config; a PlatformIO/CI
// build overrides it with -DPOCKETOBI_BSL_BOARD=BOARD_xxx. A board differs only in the
// BOARD HEADER (pins) and in its input device (capability flags), never in logic.
#define BOARD_BSL_C3 1   // ESP32-C3 SuperMini + ST7789 + EC11 encoder (shipping target, DECISIONS.md D26 §Boards)
#define BOARD_CYD   2   // "Cheap Yellow Display" ESP32-2432S028R: ST7789 + XPT2046 touch (dev/alt)

// Optional LOCAL board override (gitignored, never committed): drop a file
// "board_local.h" next to this header containing e.g.
//     #define POCKETOBI_BSL_BOARD BOARD_CYD
// to build for a non-default board WITHOUT editing this tracked file. An explicit
// build flag (-DPOCKETOBI_BSL_BOARD=... from a PlatformIO env or CI) always wins;
// board_local.h is consulted only when nothing defined the board yet, so a per-env
// build is deterministic. The Arduino IDE (no build flag) honours the file.
#if !defined(POCKETOBI_BSL_BOARD) && defined(__has_include)
#  if __has_include("board_local.h")
#    include "board_local.h"
#  endif
#endif

#if !defined(POCKETOBI_BSL_BOARD)
#  define POCKETOBI_BSL_BOARD BOARD_BSL_C3   // default = the shipping target; override via board_local.h
#endif

// Capability flags — test the CAPABILITY, not the board id, in the logic below.
#define BOARD_HAS_ENCODER (POCKETOBI_BSL_BOARD == BOARD_BSL_C3)
#define BOARD_HAS_TOUCH   (POCKETOBI_BSL_BOARD == BOARD_CYD)

// ================= BOARD HEADER =================
// Every GPIO assignment lives here, nowhere else. A new board adds one branch.
// Sub-blocks per board: HiKOKI comm bus / input device / display.
//
// HiKOKI MV COMM BUS (VALIDATED on a BSL36A18): a 3-wire
// complementary interface — T = RX (4.7k pull-up to 3V3), LS = TX true, V = TX
// inverted (the logical complement of LS). 9600 8N1 inverted line, direct 3.3 V
// GPIO, no transistor. NEVER wire C+ / B+ to the MCU.
//   - The SHIPPING design needs only 2 MCU pins:
//     RX(T) + TX(LS), generating V in HARDWARE from LS (one inverter). Set
//     MV_TX_INV_PIN to -1 to mean "V is produced by the HW inverter, not a GPIO".
//   - The bench design drives V from a 3rd GPIO. Kept as an
//     option for a bare-board bring-up.
// These pins are driven by the live transport (protocol.cpp, the default build) and
// the gated reset write (reset.cpp); a -DMV_CANNED=1 build declares them unused.
#if POCKETOBI_BSL_BOARD == BOARD_BSL_C3
// --- PocketOBI-BSL on the ESP32-C3 SuperMini (shipping target) ---
// --- HiKOKI comm bus ---
// Reuse PocketOBI's bus pins on the C3 SuperMini:
// GPIO3 (ex-DATA) -> RX(T), GPIO4 (ex-ENABLE) -> TX(LS). Avoid the C3 UART/USB-CDC
// trap: do NOT put a hardware Serial1 TX on GPIO18/19 (native USB) — the transport
// bit-bangs pure GPIO.
#define MV_RX_PIN       3    // T blade  (pack -> reader), external 4.7k pull-up to 3V3
#define MV_TX_PIN       4    // LS blade (reader -> pack, true)
// V blade on GPIO8 -- CONFIRMED 2026-09-25 on the bench (BSL36A18, both the dead-cell and
// resurrected packs): 3/3 wake+read cycles, all 5 registers (R1001/1003/1004/1009/1010)
// checksum-valid on the first attempt, ENC_A/encoder rotation confirmed working again now
// that GPIO5 is free. GPIO9 was tried first and failed outright
// (total silence) -- GPIO8 has no onboard-BOOT-button loading on this board family (just
// the onboard LED, which may flicker during comm -- cosmetic only). This closes the "3rd
// MCU pin costs the encoder" problem on the C3 SuperMini WITHOUT the HW inverter
// RX=3, TX=4, V=8, encoder stays on 5/6/7, no
// conflict with TFT (0,1,10,20,21) or BACK_BTN (2).
#define MV_TX_INV_PIN   8    // V blade (reader -> pack, inverted complement of LS)
// --- Input: rotary encoder (EC11) + secondary "back" button ---
#define ENC_A    5
#define ENC_B    6
#define ENC_BTN  7
#define BACK_BTN 2   // secondary button: short = back, long = home (GPIO2 is a strapping pin)
// --- Display: ST7789 TFT (SPI) ---
#define TFT_CS   21
#define TFT_DC   20
#define TFT_RST  10
#define TFT_MOSI 1   // SDA
#define TFT_SCLK 0   // SCL
// ST7789 panel, standard orientation (no ILI9341 variant on this board).
#define PANEL_ILI9341 0

#elif POCKETOBI_BSL_BOARD == BOARD_CYD
// --- CYD ESP32-2432S028R (dev/alt target) ---
// Its pack header CN1 = {GND, IO22, IO27, 3V3} is a 2-signal connector, which fits
// the 2-MCU-pin HiKOKI design (RX + TX, V from the HW inverter).
// --- HiKOKI comm bus (CN1) ---
#define MV_RX_PIN      22    // CN1 IO22 -> T blade, + 4.7k pull-up to 3V3
#define MV_TX_PIN      27    // CN1 IO27 -> LS blade
#define MV_TX_INV_PIN  -1    // V blade generated by the HW inverter from LS
// --- Input: resistive touch (XPT2046, its OWN SPI bus). No encoder. ---
#define TOUCH_CLK  25
#define TOUCH_MOSI 32
#define TOUCH_MISO 39
#define TOUCH_CS   33
#define TOUCH_IRQ  36
// --- Display: ST7789 TFT (HSPI) ---
#define TFT_CS   15
#define TFT_DC    2
#define TFT_RST  -1   // tied to the board reset on this carrier
#define TFT_MOSI 13
#define TFT_SCLK 14
#define TFT_BL   21   // backlight: driven HIGH in setup(), else the panel stays black
// Some dual-USB CYDs ship with an ILI9341 panel instead of the ST7789. The ST7789
// init drives it fine, but its MADCTL reads the other way: mirrored image, red/blue
// swapped. Set CYD_ILI9341 1 (board_local.h, or -D from the cyd-ili9341 env) for those
// boards; the firmware then writes the ILI9341 MADCTL orientation (applyRotation()).
#ifndef CYD_ILI9341
#define CYD_ILI9341 0
#endif
#define PANEL_ILI9341 CYD_ILI9341

#else
#  error "POCKETOBI_BSL_BOARD must be BOARD_BSL_C3 or BOARD_CYD"
#endif
