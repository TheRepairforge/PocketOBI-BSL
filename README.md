<div align="center">

<img src="docs/logo.png" alt="PocketOBI logo" width="480">

<h2>HiKOKI BSL</h2>

**A standalone, screen-based unlocker / reader and diagnostic tool for HiKOKI MultiVolt batteries (18 V / 36 V, BSL series)** — no PC required.

[![Release](https://img.shields.io/github/v/release/TheRepairforge/PocketOBI-BSL?label=release&color=2f81f7)](https://github.com/TheRepairforge/PocketOBI-BSL/releases)
[![License: PolyForm Noncommercial 1.0.0](https://img.shields.io/badge/license-PolyForm--NC--1.0.0-blue)](LICENSE)
[![Platform](https://img.shields.io/badge/platform-ESP32--C3%20%7C%20CYD-lightgrey)](#wiring)
[![Build with](https://img.shields.io/badge/build-Arduino%20%7C%20PlatformIO-blue)](#build)
[![Ko-fi](https://img.shields.io/badge/Ko--fi-support%20the%20project-ff5e5b?logo=ko-fi&logoColor=white)](https://ko-fi.com/therepairforge)

[Website](https://therepairforge.github.io/hikoki-bsl/) · [What it does](#what-it-does) · [Build one](#build-one) · [Build guide](docs/BUILD_GUIDE.md) · [Parts](#parts) · [Status](#status) · [Wiring](#wiring) · [Lockout reset](#the-lockout-reset) · [Enclosure](#enclosure) · [Build](#build) · [License](LICENSE)

</div>

---

**PocketOBI — HiKOKI BSL.** A handheld reader for **HiKOKI MultiVolt** battery packs (18 V / 36 V slide-pack,
BSL series): a small box with a screen, no PC needed. It shows cell voltages, temperature, charge count, the error
log and the lock state, and ends in one verdict — **HEALTHY / UNLOCK / CHECK / HARDWARE FIX** — so a still-good
pack held back by a false lockout is not thrown away, while a real fault is reported honestly.

> **Not affiliated with or endorsed by Koki Holdings (HiKOKI).** "HiKOKI", "MultiVolt" and
> the BSL model names are their trademarks, used here only to describe pack compatibility.

## What it does

[![My Makita battery tool now works on HiKOKI! Time to save some batteries](https://img.youtube.com/vi/eqWX17eT-5o/maxresdefault.jpg)](https://youtu.be/eqWX17eT-5o)

[**My Makita battery tool now works on HiKOKI! Time to save some batteries**](https://youtu.be/eqWX17eT-5o): four
locked packs, four outcomes, and how the tool decides.

## Build one

[![Locked HiKOKI battery? Build the tool that reads it and can unlock it!](https://img.youtube.com/vi/fMwiSUdIvqA/maxresdefault.jpg)](https://youtu.be/fMwiSUdIvqA)

[**Locked HiKOKI battery? Build the tool that reads it and can unlock it!**](https://youtu.be/fMwiSUdIvqA): how to build it, on video.
Both versions, rotary knob and touchscreen (CYD), from parts to flashing.

**→ [The build guide](docs/BUILD_GUIDE.md)**: every step in order, from bare board to first reading, with a check
at the end of each step. Three paths: the carrier board v2.1, a spare Makita PocketOBI v1 board, or a CYD.

- **What it reads, wiring, the reset:** <https://therepairforge.github.io/hikoki-bsl/>
- **Flash it from your browser** (Chrome or Edge on a computer): <https://therepairforge.github.io/pocketobi/#flash-bsl>
- **On a PC:** [PackScope](https://github.com/TheRepairforge/PackScope/releases/latest) 2.0 and later reads these
  packs over the PC bridge, keeps a history of every reading, and can run the lockout reset through the device.
- Support the project: [Ko-fi](https://ko-fi.com/therepairforge).

## Parts

The shop links below are affiliate links: buying through them supports the project, at no extra cost to you.
The [build guide](docs/BUILD_GUIDE.md) says which part goes where, path by path.

**Carrier board v2.1 (path A)**
- The board: [PocketOBI-BSL carrier v2.1 on PCBWay](https://www.pcbway.com/project/shareproject/PocketOBI_BSL_HiKOKI_MultiVolt_battery_diagnostic_tool_ESP32_C3_carrier_PCB_v_6c3b5b9e.html) (Gerbers attached; HiKOKI population)
- [ESP32-C3 SuperMini](https://s.click.aliexpress.com/e/_c39VtIA1) (usually delivered with its female headers)
- [2.4" ST7789 TFT + EC11 rotary encoder](https://s.click.aliexpress.com/e/_c3gDEVBj) module (usually delivered with its 1x12 female header)
- Resistors, through-hole: one 4.7 kΩ, two 100 Ω. Four stranded wires, about 26 AWG.

A spare **Makita PocketOBI v1** board (path B) takes the same SuperMini and screen, one 4.7 kΩ and four wires.

**CYD (path C)**
- A CYD (ESP32-2432S028R) with its `CN1` cable
- The [CYD adapter PCB on PCBWay](https://www.pcbway.com/project/shareproject/PocketOBI_BSL_CYD_adapter_PCB_for_the_HiKOKI_MultiVolt_battery_diagnostic_tool_c0436e99.html):
  MMBT3904 (SOT-23), 4.7 kΩ, 10 kΩ, 2.2 kΩ (0805), two 4-pin 2.54 mm headers. Or a perfboard, see [On the CYD](#on-the-cyd).

**Case and battery side** (either board)
- The printed case: see [Enclosure](#enclosure)
- Four [M3 brass threaded inserts](https://s.click.aliexpress.com/e/_c3JQ7a4D), M3 × L5 × OD4, and four M3 × 8 mm screws
- Four [7.8 mm male connectors](https://s.click.aliexpress.com/e/_c3p1OCxj): the tabs that touch the battery
- A little heat-shrink tube

**Tools**
- A soldering iron with a fine tip ([FNIRSI HS-03, portable](https://www.fnirsi.com/products/hs-03?sca_ref=12258778.elt3r1xkqk7sL7sV&utm_source=af&utm_medium=12258778&utm_campaign=standard-affiliate-commission)), [solder](https://s.click.aliexpress.com/e/_c4BJj91Z), [flux](https://s.click.aliexpress.com/e/_c322KCTX)
- A [multimeter](https://s.click.aliexpress.com/e/_c3dXrpSX) (continuity and resistance)
- Optional: a [crimping tool](https://s.click.aliexpress.com/e/_c3p0vHRr) for the tabs (or solder them)
- Side cutters, wire strippers, a loupe; a computer with Chrome or Edge and a USB **data** cable

## Status

The firmware reads a **real pack** and runs the full **decode → verdict → UI** chain; during development it was
tested on about ten packs: BSL36A18, BSL36B18 (36 V MultiVolt) and BSL1820M (18 V). The battery's charge-level
button must be pressed before a read: it wakes the battery's management board. UI languages: English, French,
German, Spanish, Polish, Russian and Bulgarian in the standard build; English, Japanese, Korean, Simplified and Traditional Chinese and
Vietnamese in the Asia build (see [Build](#build)).

A 36 V MultiVolt pack is two 5S banks: **only bank L exposes its five cells, bank H is a total only**, so the
screen draws five bars and one total, never invented numbers.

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
confirmation, then reads the battery again and shows the lock state before and after.

- It clears the lockout flag only: never the error log, the charge count or the usage history.
- It is refused on a battery with a real fault (dead cell, fuse, short) or an over-charge. A battery that locks
  again is reported as a real fault.
- Tested during development on about ten different batteries: not exhaustive, so the screen says "likely",
  never "will". Step by step: [the build guide, step 11](docs/BUILD_GUIDE.md#11-the-lockout-reset).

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
- **Standard build (English, French, German, Spanish, Polish, Russian, Bulgarian)** — the two envs above, and the
  Arduino IDE build with no language define. Settings > Language cycles EN, FR, DE, ES, PL, RU, BG. The
  Polish, Russian and Bulgarian words shared with PocketOBI are reused from it; the HiKOKI-only lines and the tool
  categories are our own translations, **not reviewed by a native speaker**; corrections are welcome.
  Drop one with `-D ENABLE_PL=0`, `-D ENABLE_RU=0` or `-D ENABLE_BG=0` in the env's `build_flags` (Arduino
  IDE: `#define ENABLE_PL 0` etc. in `board_local.h`); dropping both Russian and Bulgarian also takes the
  Cyrillic letters out of the image.
- **Asia build (English, Japanese, Korean, Simplified and Traditional Chinese, Vietnamese)** —
  `pio run -e esp32-c3-asia` / `-e cyd-asia` (`ENABLE_CJK=1 ENABLE_EU=0 ENABLE_VI=1`; in the Arduino IDE
  put `#define ENABLE_CJK 1`, `#define ENABLE_EU 0` and `#define ENABLE_VI 1` in `board_local.h`; drop a
  CJK language with `#define ENABLE_KO 0` etc., like PocketOBI). Settings > Language then cycles EN, JA,
  KO, ZH, TW, VI; French, German, Spanish, Polish, Russian and Bulgarian are not offered in this build.
  The Chinese and Vietnamese wording shared with PocketOBI comes from its native translators; the
  HiKOKI-only lines, and the Japanese and Korean text, are best-effort translations **not reviewed by a
  native speaker**; corrections are welcome. Debug, PC Bridge and About stay in English. The generated
  glyph tables `glyphs_<lang>.h` are committed; to change `strings_<lang>.h` or `toolcat_<lang>.h`,
  the glyph tables are regenerated by the maintainer; open an issue or a pull request with the text change.

The packless demo (`-DMV_CANNED=1`) replays a real bench capture (a BSL36A18 with a dead cell, verdict
**HARDWARE FIX**) under a yellow **FIXTURE** chip. The reset write ships enabled (`MV_RESET_ENABLED=1` in every
`platformio.ini` env); a build outside those envs gets `reset.h`'s default 0, a read-only diagnostic. The
`*-reset` and `*-reset-dry` envs are bench aids, not release builds.

## Layout

Real `.h`/`.cpp` module split — `protocol` (transport) · `decode` (two-bank model) ·
`verdict` (four states, single source of truth) · `reset` (R1012 write path, behind a UI
confirm) · `display` · `ui_nav` · `bridge`, over the shared spine `pocketobi_bsl.h`.
`board_config.h` is the one pin owner (ESP32-C3 + CYD).

## Facts

- `PocketOBI` is the house brand across battery brands; this repo is the **HiKOKI BSL line**, a separate firmware
  from the Makita PocketOBI (different protocol), sharing only the PC bridge contract and the verdict ideas.
- `gammeId = 4` in the shared bridge contract (opcode `0x02` → `[PROTOCOL_VERSION, gammeId, cellCount]`).
- License: **PolyForm Noncommercial 1.0.0** (see `LICENSE`); third-party notices in `THIRD-PARTY.md`.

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
