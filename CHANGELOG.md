# Changelog

All notable changes to PocketOBI-BSL, the HiKOKI BSL (MultiVolt) firmware line of PocketOBI.
Versioned independently of the Makita PocketOBI firmware and of the PackScope desktop app.

## [1.1.0] — 2026-12-18 — Polish, Russian and Bulgarian

### Added
- Polish, Russian and Bulgarian in the standard build (Settings > Language: EN, FR, DE, ES, PL, RU,
  BG), the same language set as PocketOBI. Words shared with PocketOBI are reused from it; the HiKOKI-only lines
  and the tool categories are ours and provisional, a native review is welcome. The Asia build is
  unchanged.

### Fixed
- **CYD (touch): calibrating with Flip screen on no longer leaves the touch inverted.** The calibration
  already measured the rotated screen and the flip was then applied a second time. The calibration is
  now stored for the unrotated panel, so it stays right when Flip screen is toggled later. If you
  calibrated with Flip screen on, run Calibrate once more after updating.

## [1.0.0] — 2026-12-04 — First public release

A standalone reader and diagnostic tool for HiKOKI MultiVolt slide packs: a small box with a screen
and a rotary encoder (or a touch screen), no PC needed.

### What it reads
- Pack identity: model, serial number, manufacturing date.
- Cell voltages: the five cells of bank L one by one, and bank H as a total (a 36 V MultiVolt pack
  exposes only bank L's cells). Bank L is cross-checked against its reported total. An 18 V pack
  (BSL18xx) is read on its single bank.
- Temperatures, pack voltage, a charge estimate from the cell voltages, 18 V / 36 V mode, the fuse
  flag, the pack's own fault codes and lock state.
- Faults page: one row per active lock flag, named by what it is about (charge, over-discharge,
  imbalance, temperature, current, over-voltage, cell fault), plus the logged fault codes.
- Usage: lifetime charge count, work-time totals and a per-tool table (tool ID, a tool category in our
  own words, number of uses). No vendor model names are shipped.
- A Debug page with the raw register values, for anyone who wants to check the decode.

### Verdict
- Every reading ends in one of four states: **HEALTHY**, **UNLOCK** (a lockout a reset may clear:
  *should clear* on the lockouts tested on the bench, *may clear, may re-lock* on any other),
  **CHECK** (something measured right now needs a closer look: the two banks drifting apart, or a
  battery over-charged right now) or **HARDWARE FIX** (a real fault: dead cell, fuse flag set, critical
  over-charge, internal short, sensor fault).
- The battery's error log is history: its past events are listed on the Faults page, and a healthy
  battery with events in its log reads HEALTHY, "No fault, see log". Only the codes of a real fault
  (critical over-charge, internal short, sensor fault) change the verdict.
- Each verdict comes with a one-line reason and a one-line action (what to do next).
- A verdict is only ever given on a valid live reading; a failed read shows an error screen, never
  stale data.

### Lockout reset
- The Repair screen can clear a pack's lockout flag, after a confirmation. It clears the lockout flag
  only; it repairs nothing.
- Up to four attempts, then the pack is re-read. If it locks again, the pack is reported as a real
  fault, and the reset is not offered again for that pack until the device restarts.
- Before writing anything, the pack is read again in full and judged again, whether the reset was
  asked on the screen or from PackScope: a pack with a dead cell, a fuse flag, a fault code, or any
  live over-charge is refused, and nothing is sent. The pack's
  serial number is checked before every attempt: if the pack is swapped during a run, the run stops.
- **Honest limits:** the reset is rated *should clear* on the lockouts that cleared during testing;
  any other lockout is offered rated *may clear, may re-lock*. During development it was tested on about
  ten different packs: not exhaustive, so the tool says a lockout is *likely* clearable, never that it
  will be. A pack that also carries a bank-imbalance lock re-locks once it
  sees the imbalance again: the tool reports it, and a charge will not bring the banks back together. A pack locked by an over-charge is refused the reset: it would not help. A pack
  with a real fault locks again, and the tool says so.

### Languages
- Standard build: English, French, German, Spanish.
- Asia build (`esp32-c3-asia`, `cyd-asia`): English, Japanese, Korean, Simplified Chinese,
  Traditional Chinese (Taiwan forms), Vietnamese.
- The wording shared with the Makita PocketOBI comes from its native-speaker translators. The
  HiKOKI-only lines, the tool categories, and the Japanese and Korean text are best-effort
  translations **not yet reviewed by a native speaker**; corrections are welcome. Debug, PC Bridge and
  About stay in English.

### Boards
- **ESP32-C3 SuperMini** + ST7789 320x240 TFT + EC11 rotary encoder (the main target).
- **CYD** (ESP32-2432S028R, resistive touch): tap targets on every screen, Settings > Calibrate touch.
- Builds with PlatformIO (`pio run -e esp32-c3`, `-e cyd`, `-e esp32-c3-asia`, `-e cyd-asia`) or the
  Arduino IDE (see the README).

### PC bridge
- Over USB, the device answers the PackScope desktop app: pack identity, raw register reads and the
  lockout reset (refused for a pack that already locked again in the same session).

### Validation
- Tested during development on about ten packs: BSL36A18, BSL36B18 (36 V MultiVolt), BSL1820M (18 V). Other BSL
  models and older packs have not been tested yet; reports are welcome.

### License
- PolyForm Noncommercial 1.0.0 (see `LICENSE`). Third-party fonts are listed in `THIRD-PARTY.md`.
- Not affiliated with or endorsed by Koki Holdings (HiKOKI).
