# Build your PocketOBI-BSL — step by step

**A HiKOKI MultiVolt battery reader you build yourself, from bare board to first reading.**

PocketOBI-BSL is a small handheld box with a screen. You clip a HiKOKI MultiVolt (BSL) battery on, and it shows
what the battery's management board knows: cell voltages, temperature, charge count, error log, lock state. It
ends in one verdict, and when a still-good battery is only held back by a lockout, it can try to clear it.

This guide takes one path from start to finish. Do the steps in order; each one ends with a check, and you do
not go further until the check passes.

**On video:** [the whole build, both versions](https://youtu.be/fMwiSUdIvqA), from parts to flashing.

> **Not affiliated with or endorsed by Koki Holdings (HiKOKI).** "HiKOKI", "MultiVolt" and the BSL model names
> are their trademarks, used here only to say which batteries this works with.

---

## Contents

0. [Before you start](#0-before-you-start)
1. [Choose your path](#1-choose-your-path)
2. [Path A: the carrier board v2.1](#2-path-a-the-carrier-board-v21)
3. [Path B: you already have a Makita PocketOBI v1 board](#3-path-b-you-already-have-a-makita-pocketobi-v1-board)
4. [Path C: the CYD](#4-path-c-the-cyd)
5. [Checks before the first power-up](#5-checks-before-the-first-power-up)
6. [Flash the firmware](#6-flash-the-firmware)
7. [The case](#7-the-case)
8. [The battery side](#8-the-battery-side)
9. [Your first reading](#9-your-first-reading)
10. [Reading the verdict](#10-reading-the-verdict)
11. [The lockout reset](#11-the-lockout-reset)
12. [Troubleshooting](#12-troubleshooting)
13. [Going further](#13-going-further)

---

## 0. Before you start

### What it does, and what it does not

- It **reads** a battery and gives one of four verdicts: **HEALTHY**, **UNLOCK**, **CHECK** or **HARDWARE FIX**.
- On **UNLOCK** it can **try** to clear the lockout. That is a likely fix, never a promised one: a battery with a
  real fault locks itself again, and the tool then says so.
- It never repairs a broken part. A dead cell stays dead.
- Batteries tested during development: BSL36A18, BSL36B18 (36 V MultiVolt) and BSL1820M (18 V). Other BSL
  batteries **with a charge-level button** should read the same way. Older 18 V batteries without that button
  cannot be woken by the reader and are not supported.

### The one safety rule

> ⚠️ **Never connect the battery's `C+` or `+` terminal to anything on your board.** They carry the battery's
> power, many times what the ESP32 survives. The board runs on **USB power only**. Only four battery
> terminals are ever wired: `T`, `V`, `LS` and `−`.

![The battery terminal block, seen from the front (drawing)](img/bsl_pack_terminals.png)

Seen from the front, left to right, the battery has seven terminals: `C+`, `+`, **`T`, `V`, `LS`, `−`**, `LD`.
The four in the middle are the ones you wire, in that order; the drawings in this guide list them top to
bottom in the same order. `C+`, `+` and `LD` stay free.

### Tools

> The shop links in this guide are affiliate links: buying through them supports the project, at no extra
> cost to you.

- [ ] A soldering iron with a fine tip ([FNIRSI HS-03, portable](https://www.fnirsi.com/products/hs-03?sca_ref=12258778.elt3r1xkqk7sL7sV&utm_source=af&utm_medium=12258778&utm_campaign=standard-affiliate-commission)), [solder](https://s.click.aliexpress.com/e/_c4BJj91Z),
  [flux](https://s.click.aliexpress.com/e/_c322KCTX)
- [ ] A **[multimeter](https://s.click.aliexpress.com/e/_c3dXrpSX)** (continuity and resistance modes). You will use it before every power-up.
- [ ] Side cutters, wire strippers, a loupe (to inspect the joints), hot glue or small cable ties (strain relief)
- [ ] A little heat-shrink tube for the battery-side tabs. Optional: a [crimping tool](https://s.click.aliexpress.com/e/_c3p0vHRr) for them (or solder them)
- [ ] A screwdriver for the four M3 case screws
- [ ] Path B on a board already built: desoldering braid or a solder pump. Path C, adapter board: fine tweezers.
- [ ] A computer with **Chrome or Edge**, and a USB cable that carries **data** (not a charge-only cable)
- [ ] Optional: a 3D printer for the case (or order the printed case, see [step 7](#7-the-case))

---

## 1. Choose your path

| You have… | Your path | Then |
|---|---|---|
| Nothing yet, you start from scratch | **A — carrier board v2.1** (the reference build) | [Step 2](#2-path-a-the-carrier-board-v21) |
| A spare **Makita PocketOBI v1** board (the PCBWay order came in fives) | **B — convert the v1 board** | [Step 3](#3-path-b-you-already-have-a-makita-pocketobi-v1-board) |
| A **CYD** (ESP32-2432S028R, "Cheap Yellow Display") | **C — CYD and a small adapter board** (or a perfboard) | [Step 4](#4-path-c-the-cyd) |

Paths A and B end on the same electronics (an ESP32-C3 SuperMini, a 2.4" screen with a rotary knob) and run the
same firmware. Path C uses the CYD's touch screen instead of the knob. From [step 5](#5-checks-before-the-first-power-up)
on, the three paths meet again.

---

## 2. Path A: the carrier board v2.1

### 2.1 Order the parts

- [ ] **The board.** The ready-to-order project on PCBWay has the Gerbers attached:
  [PocketOBI-BSL carrier v2.1 on PCBWay](https://www.pcbway.com/project/shareproject/PocketOBI_BSL_HiKOKI_MultiVolt_battery_diagnostic_tool_ESP32_C3_carrier_PCB_v_6c3b5b9e.html).
  The same board serves the Makita build; you build it in its **HiKOKI population**.
- [ ] **[ESP32-C3 SuperMini](https://s.click.aliexpress.com/e/_c39VtIA1)** (usually delivered with its header
  pins and two 1x8 female headers).
- [ ] **[2.4" ST7789 TFT + EC11 rotary encoder](https://s.click.aliexpress.com/e/_c3gDEVBj)** module (the 12-pin
  two-in-one module; usually delivered with its header pins and a 1x12 female header).
- [ ] Only if they were not in the bags: female headers, 2.54 mm, two 1x8 and one 1x12.
- [ ] Resistors, through-hole: **one 4.7 kΩ**, **two 100 Ω**.
- [ ] Four flexible stranded wires (about 26 AWG), four colours. Suggested, as on the drawings: `T` yellow,
  `V` violet, `LS` blue, `GND` black (the photos use other colours: any colour works if you note it).
- [ ] The case and its hardware: [step 7](#7-the-case).

### 2.2 Check the bare board

- [ ] The marking reads **`PocketOBI v2.1 - rev A`** and mentions both **LXT** and **BSL**.
- [ ] Next to the resistors, the silkscreen gives the two populations: `R1 470 LXT / 4k7 BSL`, `R2 470 LXT / empty BSL`,
  `R3 100 BSL`, `R4 100 BSL`. You build the **BSL** column.
- [ ] With the multimeter: **3V3 to GND is not a short**.

### 2.3 What goes where

![Carrier v2.1, BSL build, wired to the battery](img/bsl_carrier_wiring.png)

| Position | Part | Fit it? |
|---|---|---|
| R1 | **4.7 kΩ** (yellow-violet-red) | **yes** |
| R2 | — | **leave it empty** |
| R3 | 100 Ω (brown-black-brown) | yes |
| R4 | 100 Ω | yes |
| J4 | four wires `T`, `LS`, `V`, `GND`, soldered into the pads (no connector) | yes |
| JST-PH 6-pin | — | **leave it empty** (it is for the Makita lead) |
| 2-pin screw terminal | — | optional, not needed (ground goes through J4) |

> **R1 is the one trap.** The Makita build uses 470 Ω there, and 470 is printed first. With 470 Ω the battery
> cannot pull the line low and the reader sees nothing. **Measure the resistor before you solder it:** about
> 4.7 kΩ.

**Why R3 and R4, when the Makita build has none?** They are not a filter. On a HiKOKI battery the reader
**drives** two lines, `LS` and `V`, straight from two ESP32 pins, and those lines run on bare wires to battery
terminals. A 100 Ω resistor in series with each limits the current to about 30 mA if a wire touches
ground or another signal line, or if the battery drives the line at the same moment: the pin survives. It does
not protect against `C+` or `+`: those stay unconnected. At the battery's
9600 baud they change nothing in the signal. They are a safety margin, not a requirement: the v1 board of
[path B](#3-path-b-you-already-have-a-makita-pocketobi-v1-board) has no place for them, and the reader was
developed on exactly that board, without them. The Makita build keeps its own proven circuit (a data line held
up by a resistor, and an enable line) through the Makita lead, and leaves these two positions empty.

### 2.4 Solder, in this order

1. [ ] **Female headers for the SuperMini.** If the SuperMini's own header pins came loose in the bag, solder
   them onto it first (short end into the SuperMini). Plug the SuperMini into the female headers so they stay
   straight, solder two corner pins, check they sit square, then solder the rest. Take the SuperMini out.
2. [ ] **Female 1x12 header for the screen**, same way, using the screen module as a jig (its header pins
   soldered first, if they came loose).
3. [ ] **R1 = 4.7 kΩ**, lying flat. Measure it in place: about 4.7 kΩ.
4. [ ] **R3 = 100 Ω**, lying flat.
5. [ ] **R4 = 100 Ω**, lying flat.
6. [ ] R2 and the JST-PH: **nothing**.
7. [ ] **The four J4 wires**, soldered into pads 1 to 4: `T`, `LS`, `V`, `GND`, as marked on the silkscreen.
   Leave them long enough to reach the floor of the case; you trim them in [step 8](#8-the-battery-side). One
   colour per wire, and write down which is which. A dot of hot glue or a cable tie as strain relief.
   The battery's own order is `T`, `V`, `LS`, `−`: the `LS` and `V` wires swap places on the way. Match
   each wire by its name, never by its position.
8. [ ] Clean the flux. Inspect every joint under a loupe, especially the SuperMini's pins **8 and 9**, which sit
   side by side: they must not touch.

![The v2.1 board, BSL population: R1 4.7 kΩ, R3 and R4 100 Ω, R2 and the JST-PH empty, the four J4 wires crimped onto their tabs](img/build-a-populated.jpg)

**Next:** [step 5, the checks](#5-checks-before-the-first-power-up).

---

## 3. Path B: you already have a Makita PocketOBI v1 board

The v1 board was made for Makita only. It already connects GPIO3 and GPIO4 to the battery side, and the HiKOKI
firmware uses those same two pins. The third line, `V` on GPIO8, is not routed on v1: you add it with one wire.

**Once converted, the board reads HiKOKI batteries only.** Going back to Makita means putting R1 and R2 back to
470 Ω, removing the extra wire and flashing the Makita firmware.

### 3.1 Identify your board

- [ ] The marking reads **`PocketOBI v1.0 - rev A`** (2026-08).
- [ ] It has two resistor positions (R1, R2), a 6-pin JST-PH footprint and a 2-pin screw terminal.

### 3.2 Two cases

**Your v1 board is bare** (never populated): fit only what the list below says. **Do not fit the JST-PH
connector**: it is for the Makita lead, and the HiKOKI wires go straight into its pads.

**Your v1 board is already built as a Makita reader:**

- [ ] **Desolder R1** (470 Ω) and fit a **4.7 kΩ** instead.
- [ ] **Desolder R2** (470 Ω) and leave its place **empty**. In the HiKOKI build the ESP32 drives that line
  itself; a 470 Ω pull-up left there would fight it.
- [ ] **Desolder the JST-PH connector** and clear its pads: the HiKOKI wires are soldered into them.

### 3.3 Fit and wire

1. [ ] Bare board only: SuperMini and screen female headers first, as in
   [path A, step 2.4](#24-solder-in-this-order) items 1 and 2.
2. [ ] **R1 = 4.7 kΩ** (not the 470 Ω printed next to it). Measure it in place. **R2: empty.** **JST-PH: empty.**
3. [ ] **`T` wire** → the JST-PH pad marked **Data** (pad 5, GPIO3).
4. [ ] **`LS` wire** → the JST-PH pad marked **Enable** (pad 1, GPIO4). Both go in like any through-hole lead:
   from the side where `Data` and `Enable` are printed (the SuperMini side), soldered on the screen side,
   trimmed flush.
5. [ ] **`V` wire** → the **GPIO8 pin of the SuperMini**, soldered on the pin itself (the SuperMini's own
   silkscreen reads **8**, in the row with 7, 9 and 10), where the pin comes out on top of the SuperMini.
   The wire then stays with the SuperMini when you unplug it. Optional: a **100 Ω** resistor in series in
   this wire, like R4 on the v2.1 board.
   > ⚠️ **Pin 9, right next to it, is BOOT.** Your joint must not touch it. Check under a loupe, then with the
   > multimeter: 8 to 9 must read **open**.
6. [ ] **`GND` wire** → the 2-pin screw terminal.

![The V wire soldered on the SuperMini's pin 8, on a v1 board](img/build-b-v-wire.jpg)

### 3.4 The case

The v1 board has the same outline and the same four mounting holes as the v2.1 board, so it goes into the
**HiKOKI case** of [step 7](#7-the-case), on the same two spacers and their locating pins.

**Next:** [step 5, the checks](#5-checks-before-the-first-power-up). Use the **Path B** column.

---

## 4. Path C: the CYD

The CYD (ESP32-2432S028R) has only two free signal pins on its `CN1` connector, so the `V` line is made from
`LS` by one transistor, on a small board between the CYD and the battery. Two ways to build that stage, same
circuit, same firmware:

- **The adapter board** (the reference build, the one the CYD case is drawn for): a 25 × 16 mm PCB with the
  transistor and the three resistors, a 4-pin header to `CN1` and a 4-pin header to the battery wires.
- **A perfboard**, if you would rather not order a board.

### 4.1 Parts

- [ ] A CYD (ESP32-2432S028R), with its `CN1` cable
- [ ] Four wires to the battery, as in path A
- [ ] **Adapter board:** the CYD adapter v1 PCB, and its parts:

  | Position | Part |
  |---|---|
  | Q1 | MMBT3904 (SOT-23) |
  | R1 | 4.7 kΩ, 0805 |
  | R2 | 10 kΩ, 0805 |
  | R3 | 2.2 kΩ, 0805 |
  | J1 (`CYD CN1`) | 4-pin male header, 2.54 mm (the CYD cable's other end plugs on it) |
  | J2 (`PACK`) | 4-pin male header, 2.54 mm, or the four battery wires soldered straight in |

  Order it, Gerbers included: [CYD adapter PCB on PCBWay](https://www.pcbway.com/project/shareproject/PocketOBI_BSL_CYD_adapter_PCB_for_the_HiKOKI_MultiVolt_battery_diagnostic_tool_c0436e99.html). The pads are sized for hand-soldering; tweezers and flux help.

- [ ] **Or perfboard:** a small piece of perfboard, any small NPN transistor (2N3904, BC547), resistors
  **4.7 kΩ**, **10 kΩ**, **2.2 kΩ**

The cable that comes with the CYD (JST 1.25 on the CYD side) usually ends in Dupont sockets, which plug
straight onto J1. If yours does not, use another JST 1.25 to Dupont cable, or cut the ends off and crimp
Dupont sockets on.

### 4.2 The adapter board

1. [ ] **Q1** first (the smallest part): tack one pin, check it sits flat and square, solder the other two.
2. [ ] **R1 = 4.7 kΩ**, **R2 = 10 kΩ**, **R3 = 2.2 kΩ**. Measure each before you solder it: 0805 parts carry no
   colour bands.
3. [ ] **J1**, the header marked `CYD CN1`: `GND`, `T`, `LS`, `+3V3`, to the CYD's `CN1` (GND, IO22, IO27, 3.3V).
4. [ ] **J2**, the header marked `PACK`: the battery wires, in order `T`, `V`, `LS`, `−`.

> ⚠️ Follow the labels printed next to `CN1` on the CYD (GND, IO22, IO27, 3.3V), **not the colours of the
> cable** that comes with the board: they do not always match.

![The CYD adapter v1, populated (KiCad render): J1 to the CYD on the left, J2 to the battery on the right](img/cyd-adapter-render.png)

### 4.3 Or: a perfboard

![CYD wiring: CN1 to the battery, V made from LS by one NPN](img/cyd_npn_wiring.png)

| Battery terminal | CYD `CN1` | On the perfboard |
|---|---|---|
| `T` (the battery answers) | IO22 | 4.7 kΩ pull-up to 3V3 |
| `V` (the reader sends, inverted) | — | the transistor's collector |
| `LS` (the reader sends) | IO27 | straight through, and to the transistor's 10 kΩ |
| `−` | GND | — |

The inverter:

- [ ] IO27 (`LS`) → **10 kΩ** → base
- [ ] emitter → GND
- [ ] collector → `V`, with a **2.2 kΩ** pull-up to 3V3
- [ ] `CN1` 3.3V feeds the two pull-ups; `CN1` GND goes to the battery's `−`

When `LS` goes high the transistor pulls `V` low, and the other way round: `V` is always the opposite of `LS`.

> ⚠️ Same rule for `CN1`: follow its printed labels, not the cable colours.

> ⚠️ Check your transistor's pin order (emitter, base, collector) in its datasheet: it is not the same on
> every package.

![The NPN stage on a perfboard, top view](img/cyd_npn_perfboard.png)

Grey on the drawing = solder bridges underneath.

**Next:** [step 5, the checks](#5-checks-before-the-first-power-up). Use the **Path C** column.

---

## 5. Checks before the first power-up

Board **unpowered**, multimeter in continuity / resistance mode. For paths A and B, take the SuperMini and the
screen **out of their sockets** and measure on the socket pins. Path B exception: the `V` wire left with the
SuperMini, so do rows 6 and 7 on the SuperMini's own pins 8 and 9, and skip row 8.

| # | Between | Path A | Path B | Path C |
|---|---|---|---|---|
| 1 | 3V3 ↔ GND | not shorted | not shorted | not shorted |
| 2 | `T` wire ↔ GPIO3 (C: IO22) | ~0 Ω | ~0 Ω | ~0 Ω |
| 3 | `T` wire ↔ 3V3 | **~4.7 kΩ** | **~4.7 kΩ** | **~4.7 kΩ** |
| 4 | `LS` wire ↔ GPIO4 (C: IO27) | ~100 Ω | ~0 Ω | ~0 Ω |
| 5 | `LS` wire ↔ 3V3 | open | **open** (R2 removed) | open |
| 6 | `V` wire ↔ GPIO8 | ~100 Ω | ~0 Ω (or ~100 Ω with the optional resistor) | — |
| 7 | GPIO8 ↔ GPIO9 | open | **no beep** (not shorted) | — |
| 8 | GPIO8 ↔ GND | open (never add a pull-down there) | — | — |
| 9 | `GND` wire ↔ GND | ~0 Ω | ~0 Ω | ~0 Ω |
| 10 | `T`, `LS`, `V` ↔ each other | open | open | open (`V` ↔ `LS`: not 0 Ω) |
| 11 | each battery wire ↔ 5V | open | open | open |
| 12 | screen socket GND / VCC ↔ SuperMini socket GND / 3V3 | ~0 Ω each | ~0 Ω each | — |
| 13 | `V` wire ↔ 3V3 | — | — | **~2.2 kΩ** |

**Stop at the first wrong reading.** Row 3 at about 470 Ω means the wrong resistor is in R1.

Then, paths A and B: fit the SuperMini and the screen module, oriented as the silkscreen shows.

**First power, USB only, no battery:**

- [ ] Plug the USB cable in. Nothing gets warm in 10 seconds (a finger on the SuperMini and the screen).
- [ ] Measure **3V3 to GND: 3.2 to 3.4 V**.
The screen may stay blank or show garbage: there is no firmware yet. That is the next step.

**Path C, once flashed** ([step 6](#6-flash-the-firmware)), battery unplugged, CYD on USB, multimeter on volts:

- [ ] `T` reads **about 3.3 V** (its pull-up).
- [ ] `V` reads either **about 3.3 V** or **about 0.1 V**, always the opposite of `LS`.
- [ ] If you can, the transistor's base: **about 0.7 V** when `LS` is high. Around 0.35 V with `V` stuck at
  3.3 V means the 10 kΩ does not reach the base: one dry joint there is enough for the battery never to answer.

---

## 6. Flash the firmware

Nothing to install: the firmware is flashed from the browser.

1. [ ] **Unplug the battery** (or do not connect it yet). On the C3 board, GPIO8 must read high while flashing;
   a connected battery can hold it low and the flash fails.
2. [ ] Plug the board into the computer with a **data** USB cable.
3. [ ] Open **[the PocketOBI-BSL web flasher](https://therepairforge.github.io/pocketobi/#flash-bsl)** in Chrome
   or Edge.
4. [ ] Pick your board and your language set. Each firmware carries one set; you choose the language inside
   it later, on the device.

    | Language set | Languages on the device | On your board's row, click |
    |---|---|---|
    | **Standard** | English, Français, Deutsch, Español, Polski, Русский, Български | **Install standard** |
    | **Asia** | English, 日本語, 한국어, 简体中文, 繁體中文, Tiếng Việt | **Install Asia** |

    Paths A and B are the **ESP32-C3** row, path C is the **CYD** row.

    Polski, Русский and Български need firmware v1.1.0 or later. Missing yours, or a wrong word in one?
    [Offer a translation](https://github.com/TheRepairforge/PocketOBI-BSL/issues/new/choose).

5. [ ] Choose the board's port in the browser's list, then click **Install** and confirm. Wait for the end of
   the flash. Leave **Erase device** unticked for an update: it wipes the saved language and the touch
   calibration.
6. [ ] The board restarts on a splash screen, then the **Launcher**. Pick your language in
   **Tools > Settings**. The **About** screen shows the version.

**Moving around.** On the C3 board: turn the knob to move, push it to select, the **KO** button goes back. On
the CYD: tap. If taps land in the wrong place, run **Tools > Settings > Calibrate touch** once.

**CYD with a mirrored image** (text reads right to left)? Your board has the other screen: flash the ILI9341 build,
see [step 12](#12-troubleshooting).

**Board not detected?** On the ESP32-C3, hold the **BOOT** button while plugging it in. On Windows, the CYD may
need the **CH340** USB driver. Try another cable: many USB cables only charge.

**Prefer the command line?** The firmware files are in the
[latest release](https://github.com/TheRepairforge/PocketOBI-BSL/releases/latest), to flash with esptool, and
the [README](https://github.com/TheRepairforge/PocketOBI-BSL#build) explains how to build from source.

---

## 7. The case

Two 3D-printable cases, one per board. PLA or ABS, 0.4 mm nozzle, nothing else special.

| Board | Print it yourself | No printer |
|---|---|---|
| Carrier v2.1 or v1 board (paths A and B) | [Printables model 1940993](https://www.printables.com/model/1940993) — top, bottom, board spacer (print two), button cover | [Printed on PCBWay](https://www.pcbway.com/project/shareproject/PocketOBI_BSL_enclosure_3D_printed_case_for_the_HiKOKI_MultiVolt_battery_diagn_69667283.html) |
| CYD (path C) | [Printables model 1940994](https://www.printables.com/model/1940994) — top, bottom | [Printed on PCBWay](https://www.pcbway.com/project/shareproject/PocketOBI_BSL_enclosure_3D_printed_case_for_the_HiKOKI_MultiVolt_battery_diagn_4da6dc63.html) |

For either case (carrier for paths A and B, CYD for path C), the same hardware:

- [ ] Four [M3 brass threaded inserts](https://s.click.aliexpress.com/e/_c3JQ7a4D), M3 × L5 × OD4 (sold in packs)
- [ ] Four **M3 × 8 mm** screws

Carrier case only: the button cover (`coverbutton-final`, the plate around the knob). It clips into the top;
a drop of cyanoacrylate glue keeps it there for good.

For both: four [7.8 mm male connectors](https://s.click.aliexpress.com/e/_c3p1OCxj), the battery-side tabs
([step 8](#8-the-battery-side)).

Put it together:

1. [ ] Set the four inserts into the **top** with the soldering iron: rest the insert on its
   hole, press gently with the hot tip until it sinks flush, then let it cool before touching it.
   Carrier case: clip the button cover into the top, with a drop of cyanoacrylate.
2. [ ] Paths A and B: lay the board on its two spacers; their locating pins position it. No screw goes into the
   board.
3. [ ] Do the battery side first ([step 8](#8-the-battery-side)): the tabs go into the floor of the bottom
   half and the wires are trimmed to length with the case open. Then close the case with the four M3 screws,
   from below.

![The board on its two spacers, the screen module under it](img/case-board-in.jpg)
![The closed case](img/case-closed.jpg)

---

## 8. The battery side

The bottom of the printed case is the battery holder: it slides onto the battery like a tool does, on the
battery's own rails. In its floor sits a row of **four flat metal tabs** ([7.8 mm male connectors](https://s.click.aliexpress.com/e/_c3p1OCxj)), one per terminal used. When the battery
slides home, each tab enters the slot of its terminal.

![The underside of the case: the rails and the four tabs](img/carrier-05.jpg)

1. [ ] Trim the wires to length, then **crimp** each one onto its tab with a crimping tool. No crimping tool:
   solder the wire into the tab's crimp barrel instead. Either way, slide a short piece of **heat-shrink
   tube** over the joint and shrink it: it insulates the joint and holds the wire.

2. [ ] Push each tab into its slot in the floor of the case bottom, from the inside, until it clicks. The tab
   has a small spring latch: it passes a notch in the slot as you push, then cannot come back out. To free a
   tab later, press its latch down with something thin and pointed (a needle, a small screwdriver) and pull.
3. [ ] Put each wire in its slot by name, in the battery's terminal order: seen from the front of the battery,
   left to right, `T`, `V`, `LS`, `−` (drawing in [the safety rule](#the-one-safety-rule)). On path C the
   wires come from the adapter's `PACK` header, already in that order.
4. [ ] Route the wires up to the board without strain, then close the case ([step 7](#7-the-case), item 3).

Whatever holds the battery, the rule is the same:

- [ ] Only the battery's **`T`, `V`, `LS` and `−`** terminals are connected, each to the wire of the same name.
- [ ] **`C+` and `+` are connected to nothing.** If your holder has contacts at those places, tape them or
  remove them.
- [ ] Before the first battery: continuity from each contact to its wire, and **none** between the `C+` / `+`
  places and any wire.

![The case bottom above a battery: the four tabs face the battery's T, V, LS and − slots](img/battery-side.jpg)

---

## 9. Your first reading

1. [ ] The board is on, powered from USB (a computer, a charger or a power bank).
2. [ ] **Press the battery's charge-level button.** The LEDs light up: that wakes the battery's management
   board; without it the battery does not answer. It stays awake about a minute, then goes back to sleep.
3. [ ] Clip the battery on, then pick **Battery** in the Launcher. The Dashboard and its verdict come a few
   seconds later.
4. [ ] Turn the knob (or touch the screen on the CYD) to page through:
   **Dashboard → Cells / Banks → Faults → Usage → Identity**.

![A finished reader on a 36 V battery, Cells / Banks page](img/first-reading.jpg)

![Dashboard](https://therepairforge.github.io/assets/img/screens/bsl-dashboard-locked.png)

**About the 36 V batteries.** A 36 V MultiVolt battery is two banks of five cells. The battery reports the five
cells of one bank one by one, and only the total of the other. So the Cells / Banks page shows five bars and one
total: it never invents the missing numbers.

![Cells and banks](https://therepairforge.github.io/assets/img/screens/bsl-cells.png)

---

## 10. Reading the verdict

Every reading ends in one verdict, with the next thing to do written under it.

| Verdict | What it means | What you do |
|---|---|---|
| **HEALTHY** (green) | Nothing wrong measured now. | Use the battery. |
| **UNLOCK** (yellow) | The battery has locked itself, and nothing measured says it has a real fault. | Try the reset, [step 11](#11-the-lockout-reset). |
| **CHECK** (orange) | Something measured **right now** needs a second look, such as the two banks drifting apart. Past events in the error log are listed, not held against the battery. | Read the Faults page: it says what to look at. |
| **HARDWARE FIX** (red) | A part is broken: a dead cell group, a blown fuse, a failed temperature sensor, or the battery was over-charged. | No reset. The screen says what was found; a temperature sensor is a cheap part, a dead cell group usually means the battery is done. |

![Faults page](https://therepairforge.github.io/assets/img/screens/bsl-faults-locked.png)

The exact rules behind each verdict are in the
[README](https://github.com/TheRepairforge/PocketOBI-BSL#readme).

---

## 11. The lockout reset

Only on an **UNLOCK** verdict.

1. [ ] From the Launcher, open **Repair**.
2. [ ] The screen says how likely the reset is to help: on the lockouts tested on the bench it says it
   **should** clear it; on any other it says it **may** clear it, and may lock again.
3. [ ] Confirm. Nothing is written before you do.
4. [ ] The reader sends the reset, wakes the battery and reads it again, up to four times, then shows the lock
   state **before** and **after**.

![Confirm](https://therepairforge.github.io/assets/img/screens/bsl-confirm-reset.png)
![Result](https://therepairforge.github.io/assets/img/screens/bsl-reset-cleared.png)

What it never does:

- It never touches the error log, the charge count or the usage history.
- It is refused on a battery with a real fault (dead cell, fuse, short) or an over-charge.
- A battery that locks again is reported as a real fault, and the reset is not offered again for it until the
  reader restarts. That is the correct outcome: the management board was right.

---

## 12. Troubleshooting

| What you see | Look at |
|---|---|
| The battery never answers | Press the charge-level button again and read within the minute. Still nothing: unplug the reader, press the button, plug it back in, read again; the first wake of a session sometimes needs a second go. Then: is R1 really 4.7 kΩ (row 3 of [step 5](#5-checks-before-the-first-power-up))? Does each wire land on the right terminal? Is the `−` wire connected? Without a common ground nothing works. |
| The battery never answers (path C) | Do the voltage check at the end of [step 5](#5-checks-before-the-first-power-up). `V` stuck at 3.3 V whatever `LS` does: the transistor is not switching. Look at the 10 kΩ joint on the base first, then the transistor's pin order, then that you followed the `CN1` labels, not the cable colours. |
| The battery never answers (path B) | The `V` wire on pin 8: re-check its joint, and that it does not touch pin 9. R2 really removed? |
| The flash fails or the board is not seen | Battery unplugged? A data cable (try another one)? On the C3, hold BOOT while plugging in. |
| The board seems dead after a flash | Hold BOOT, press RESET, release BOOT, and flash again. |
| CYD: the image is mirrored or the colours look wrong | Some CYDs carry an ILI9341 screen instead of the ST7789. They have their own build since firmware v1.2.1: on the [web flasher](https://therepairforge.github.io/pocketobi/#flash-bsl), click **the ILI9341 build** (or **the ILI9341 Asia build**) in the note under the table, then run **Tools > Settings > Calibrate touch** once. Still wrong: [open an issue](https://github.com/TheRepairforge/PocketOBI-BSL/issues) with a photo of the board's back. |
| An old 18 V battery without a charge-level button | Not supported: the reader cannot wake it. Some of those batteries have no data line at all. |
| The reset runs, and the battery locks again | The reader reports a real fault and does not offer the reset again until it restarts. It is usually right. On a 36 V battery whose five visible cells look fine, the cause can be a low cell in the other bank, the one the battery only reports as a total (on one test battery, a single cell there sat at 2.46 V). Only opening the battery and measuring its cells finds it: a job for someone who knows how to handle lithium cells safely. |
| CHECK, banks out of balance | Not a wiring problem: the two banks are at different voltages right now, usually a weak cell in one of them. Charge the battery and read again; if the gap stays, it needs a look inside. |
| The verdict surprises you | Read the Faults page: it gives the reason. Then [open an issue](https://github.com/TheRepairforge/PocketOBI-BSL/issues) with the battery model and a photo of the screens. |

---

## 13. Going further

- **On a PC:** [PackScope](https://github.com/TheRepairforge/PackScope/releases/latest) 2.0 and later reads the
  battery through the device, keeps a history of every reading, and can run the reset through it.
- **Watch it built:** [the build video](https://youtu.be/fMwiSUdIvqA), rotary knob and CYD versions.
- **See it working:** [the video](https://youtu.be/eqWX17eT-5o), four locked batteries, four outcomes.
- **The project page:** <https://therepairforge.github.io/hikoki-bsl/>
- **The source, the wiring reference, the build from source:**
  <https://github.com/TheRepairforge/PocketOBI-BSL>
- **Support the project:** [Ko-fi](https://ko-fi.com/therepairforge)

PocketOBI-BSL is free and source-available for non-commercial use (PolyForm Noncommercial 1.0.0).
Built by The Repair Forge. Wiring drawings: Fritzing parts, CC-BY-SA 3.0; the battery drawing is ours.
