# PocketOBI-BSL

**PocketOBI — HiKOKI BSL.** A standalone handheld reader / diagnostic tool for **HiKOKI
MultiVolt** battery packs (18 V / 36 V slide-pack, BSL-series): a small box with a screen, no
PC needed. It shows pack state (two-bank cell voltages, temperature, charge count) and a
four-state verdict — **HEALTHY / UNLOCK / CHECK / HARDWARE FIX** — so a still-good pack held back by a
false lockout is not thrown away, while a real fault is reported honestly.

`PocketOBI` is the shared **house brand** across gammes; this repo is
the **HiKOKI BSL line** — a *separate firmware line* from the Makita PocketOBI (different
protocol), sharing only the **PC bridge contract** and the **verdict ideas**, never the
protocol code. The verdict lives here in the firmware and is mirrored into the PackScope
companion app, never re-guessed.

> **Not affiliated with or endorsed by Koki Holdings (HiKOKI).** "HiKOKI", "MultiVolt" and
> the BSL model names are their trademarks, used here only to describe pack compatibility.

- Product: the handheld + this firmware (PackScope is a helper).
- Board: **ESP32-C3 SuperMini** + ST7789 TFT + EC11 encoder (shipping target); the CYD
  (ESP32-2432S028R, resistive touch) is a dev/alt board.
- License: **PolyForm Noncommercial 1.0.0** (see `LICENSE`).
- Support the project: [Ko-fi](https://ko-fi.com/therepairforge).
- `gammeId = 4` in the shared bridge contract (opcode `0x02` → `[PROTOCOL_VERSION, gammeId, cellCount]`).

## See it, get it

- **Video:** [My Makita battery tool now works on HiKOKI! Time to save some batteries](https://youtu.be/eqWX17eT-5o)
  (four locked packs, four outcomes).
- **What it reads, wiring, the reset:** <https://therepairforge.github.io/hikoki-bsl/>
- **Flash it from your browser** (Chrome or Edge on a computer): <https://therepairforge.github.io/pocketobi/#flash-bsl>
- **On a PC:** [PackScope](https://github.com/TheRepairforge/PackScope/releases/latest) 2.0 and later reads these
  packs over the PC bridge, keeps a history of every reading, and can run the lockout reset through the device.

## Status

The default build reads a **real pack** over the live 3-wire interface and runs the full
**decode → verdict → UI** chain; during development it was tested on about ten packs: BSL36A18, BSL36B18
(36 V MultiVolt) and BSL1820M (18 V). It
boots to a splash, then to the Launcher; on Battery the encoder (or touch on the CYD) pages
**Dashboard → Cells / Banks → Faults → Usage → Identity**. UI languages: English, French, German and
Spanish in the standard build; English, Japanese, Korean, Simplified and Traditional Chinese and
Vietnamese in the Asia build (see Build).

A **packless demo** is available as an opt-in (`-DMV_CANNED=1`): `protocol.cpp` then returns a
*canned* decode of a real bench capture — a BSL36A18 whose bank-L 5th cell reads **0 mV (a dead
cell)**, landing on the **HARDWARE FIX** verdict — and a yellow **FIXTURE** chip marks that the
data is not a live pack. The default (`MV_CANNED=0`) never shows that chip.

The lockout **reset write ships enabled** (`MV_RESET_ENABLED=1` in every `platformio.ini` env): it
is a likely fix, not a proven one (see [The lockout reset](#the-lockout-reset)). A build outside those
envs gets `reset.h`'s default 0, a read-only diagnostic. The `*-reset` and `*-reset-dry` envs are
bench aids (a serial log of the reset, and a rehearsal that writes nothing), not release builds.

## The two-bank model (36 V MultiVolt)

A 36 V MultiVolt pack is two 5S banks. **Only bank L exposes its five cells; bank H is a
total only** — so the Cells / Banks screen draws per-cell bars for bank L and a single
total-only tile for bank H. Bank-L integrity is cross-checked (Σ of the 5 cells vs the
reported bank voltage). The 18 V line is a single bank.

## Wiring

PocketOBI-BSL runs on the same ESP32-C3 SuperMini carrier as PocketOBI, built in its HiKOKI population. It talks
to the battery over four wires: two that send, one that listens, and ground. The CYD wiring is
[below](#on-the-cyd).

| Battery terminal | Carrier pad (J4) | ESP32-C3 GPIO | Part on the carrier |
|---|---|---|---|
| `T` (the battery answers) | 1 `T` | 3 | 4.7 kΩ pull-up to 3V3 (R1) |
| `LS` (the reader sends) | 2 `LS` | 4 | 100 Ω in series (R3) |
| `V` (the reader sends, inverted) | 3 `V` | 8 | 100 Ω in series (R4) |
| `−` | 4 `GND` | GND | — |

- The pull-up on `T` is **4.7 kΩ**. The 470 Ω of the Makita build is too strong for this battery.
- On the HiKOKI build, **R2 and the JST-PH connector stay empty**.
- **Never connect `C+` or `+`** (the battery's power terminals) to the board. Power comes from USB.
- GPIO8 must read high at boot: flash with the battery unplugged.
- To read, press the battery's charge-level button first: it wakes the battery's management board.

### On the CYD

The CYD (ESP32-2432S028R) has only two free signal pins on its `CN1` connector, so `V` is not driven by a
pin: one transistor makes it from `LS`, on a small board between the CYD and the battery. Two ways to build it,
same circuit, same firmware (the `cyd` build):

- **The CYD adapter board** (the one the CYD case is drawn for): a 25 × 16 mm PCB, ready to order with its
  Gerbers as a [PCBWay project](https://www.pcbway.com/project/shareproject/PocketOBI_BSL_CYD_adapter_PCB_for_the_HiKOKI_MultiVolt_battery_diagnostic_tool_c0436e99.html).
  Parts: Q1 MMBT3904 (SOT-23), R1 4.7 kΩ, R2 10 kΩ, R3 2.2 kΩ (0805, sized for hand-soldering), and two 4-pin
  2.54 mm headers. `J1` (marked `CYD CN1`) takes the CYD cable: GND, IO22, IO27, 3.3V, as printed beside it.
  `J2` (marked `PACK`) takes the battery wires in the battery's own order: `T`, `V`, `LS`, `−`.
  The board has not read a battery yet; the same stage on a perfboard has.
- **A perfboard**, with the same parts in through-hole, wired as below.

| Battery terminal | CYD `CN1` | On the adapter / perfboard |
|---|---|---|
| `T` (the battery answers) | IO22 | 4.7 kΩ pull-up to 3V3 |
| `LS` (the reader sends) | IO27 | wired straight through, and to the transistor's 10 kΩ |
| `V` (the reader sends, inverted) | — | the transistor's collector |
| `−` | GND | — |

The inverter, with any small NPN transistor (2N3904, BC547):

- IO27 (`LS`) → **10 kΩ** → base
- emitter → GND
- collector → `V`, with a **2.2 kΩ** pull-up to 3V3

When `LS` goes high the transistor pulls `V` low, and the other way round, so `V` is always the opposite of `LS`.

- Follow the labels printed next to `CN1` (GND, IO22, IO27, 3.3V), not the colours of the cable that comes with the board.
- **Never connect `C+` or `+`** here either. Power comes from the CYD's USB.
- Before plugging a battery, measure with nothing connected: `T` and `V` both read about 3.3 V. If the battery
  never answers, check the 10 kΩ really reaches the base: a missing joint there leaves `V` stuck at 3.3 V.
- As on the carrier, press the battery's charge-level button before a read.

## The lockout reset

When the verdict is **UNLOCK**, the Repair screen offers to clear the battery's lockout flag, after a
confirmation. It sends the reset, wakes the battery and reads it again, up to four times, then shows the lock
state before and after.

- It clears the lockout flag only. It never touches the error log, the charge count or the usage history.
- It is offered on any lockout of a battery with no real fault. On the lockouts tested on the bench (BSL36A18) the
  screen says the reset *should clear* it; on any other it says it *may clear* it and may lock again.
- It is refused on a battery with a real fault (dead cell, fuse, short) or an over-charge.
- A battery that locks again is reported as a real fault, and the reset is not offered again for it until the
  device restarts.
- How far it is tested: during development, on about ten different batteries. That is not exhaustive, but we did
  our best, so the screen says "likely", never "will".

## Enclosure

Two 3D-printable cases are on Printables, one per board. The STL files are not committed here; download
them from the Printables page.

- **ESP32-C3 carrier v2.1:** **<https://www.printables.com/model/1940993>**
  — "PocketOBI-BSL — HiKOKI MultiVolt battery diagnostic tool (case)", by The Repair Forge.
- **CYD:** **<https://www.printables.com/model/1940994>**
  — "PocketOBI-BSL — HiKOKI MultiVolt battery diagnostic tool (CYD case)", by The Repair Forge.

No printer? The same parts are ready-to-order projects on PCBWay:
[case for the carrier v2.1](https://www.pcbway.com/project/shareproject/PocketOBI_BSL_enclosure_3D_printed_case_for_the_HiKOKI_MultiVolt_battery_diagn_69667283.html) and [case for the CYD](https://www.pcbway.com/project/shareproject/PocketOBI_BSL_enclosure_3D_printed_case_for_the_HiKOKI_MultiVolt_battery_diagn_4da6dc63.html).
The carrier board itself (v2.1 Gerbers, HiKOKI population in the description) is a
[PCBWay project](https://www.pcbway.com/project/shareproject/PocketOBI_BSL_HiKOKI_MultiVolt_battery_diagnostic_tool_ESP32_C3_carrier_PCB_v_6c3b5b9e.html) too.

## Build

Both toolchains build the one root source tree (no mirror):

- **Arduino IDE / arduino-cli** — open `PocketOBI-BSL.ino`; board *ESP32C3 Dev Module*, *USB CDC
  On Boot: Enabled*. To build for the CYD without editing tracked files, drop a
  `board_local.h` next to `board_config.h` with `#define POCKETOBI_BSL_BOARD BOARD_CYD`.
- **PlatformIO** — `pio run -e esp32-c3` (shipping target) or `pio run -e cyd`.
- **Asia build (English, Japanese, Korean, Simplified and Traditional Chinese, Vietnamese)** —
  `pio run -e esp32-c3-asia` / `-e cyd-asia` (`ENABLE_CJK=1 ENABLE_EU=0 ENABLE_VI=1`; in the Arduino IDE
  put `#define ENABLE_CJK 1`, `#define ENABLE_EU 0` and `#define ENABLE_VI 1` in `board_local.h`; drop a
  CJK language with `#define ENABLE_KO 0` etc., like PocketOBI). Settings > Language then cycles EN, JA,
  KO, ZH, TW, VI; French, German and Spanish are not offered in this build.
  The Chinese and Vietnamese wording shared with PocketOBI comes from its native translators; the
  HiKOKI-only lines, and the Japanese and Korean text, are best-effort translations **not reviewed by a
  native speaker**; corrections are welcome. Debug, PC Bridge and About stay in English. The generated
  glyph tables `glyphs_<lang>.h` are committed; to change `strings_<lang>.h` or `toolcat_<lang>.h`,
  the glyph tables are regenerated by the maintainer; open an issue or a pull request with the text change.

## Layout

Real `.h`/`.cpp` module split — `protocol` (transport) · `decode` (two-bank model) ·
`verdict` (four states, single source of truth) · `reset` (R1012 write path, behind a UI
confirm) · `display` · `ui_nav` · `bridge`, over the shared spine `pocketobi_bsl.h`.
`board_config.h` is the one pin owner (ESP32-C3 + CYD).

## Credits

Japanese glyphs are rasterised from **Noto Sans JP** (16 px) and **Fusion Pixel 12px** `ja` (12 px);
Korean glyphs from **Noto Sans KR** (16 px) and **Fusion Pixel 12px** `ko` (12 px, its Hangul is
**Galmuri**); Simplified Chinese from **Noto Sans SC** and **Fusion Pixel 12px** `zh_hans`; Traditional
Chinese from **Noto Sans TC** and **Fusion Pixel 12px** `zh_tw` (Taiwan forms). All under the SIL Open
Font License 1.1.

The HiKOKI MultiVolt communication interface and register facts were established from
bench measurement on real packs and cross-referenced against community wiring notes. Only
**protocol facts** (interface parameters, register layout, decode formulas) are used here;
no third-party source is copied.
