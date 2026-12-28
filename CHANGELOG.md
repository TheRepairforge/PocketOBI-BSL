# Changelog

All notable changes to PocketOBI-BSL, the HiKOKI BSL (MultiVolt) firmware line of PocketOBI.
Versioned independently of the Makita PocketOBI firmware and of the PackScope desktop app.

## [1.2.1] — 2026-12-28 — ILI9341 CYD display fix

### Fixed
- CYD boards (ESP32-2432S028R) fitted with an ILI9341 panel instead of the ST7789 showed a mirrored
  image with red and blue swapped on the standard CYD build. A new `cyd-ili9341` build writes the
  correct ILI9341 screen orientation, so the text reads the right way round and the colours are
  correct. Use it if your CYD shows a mirrored display; the standard `cyd` build is unchanged for
  ST7789 boards.

## [1.2.0] — 2026-12-24 — Clearer no-answer screens, safer reset check

### Changed
- A 36 V pack whose lock comes back after a full reset run, while every cell it reports and both
  bank totals look fine, now says a cell of bank H may be low: bank H reports only its total, so a
  single low cell there is invisible on the screen. The next step reads "Measure bank H cells"
  instead of "Likely unrecoverable". The 18 V line keeps the plain re-lock message.
- The fuse flag (`R1004[25]`) no longer reads as a blown fuse: its action is "Re-read; if set,
  open" (the pack stays a hardware fault and the reset is still refused).
- When the pack does not answer, the error screen now tells apart a T line held low with no data
  (press the LED button; a pack with no LED button is not supported; check the wiring) and a pack
  that answers an older protocol (not supported yet) from the plain "no response" case.
- "Connecting..." is shown while a battery is being read, at power-up too, instead of a screen that
  looks frozen for a few seconds.
- New strings in every language; the Polish, Russian, Bulgarian, Japanese, Korean, Chinese and
  Vietnamese ones are ours and provisional.

### Fixed
- A missed `R1016` read no longer counts as "seventh lock byte clear": the read tries again, a pack
  that answered `R1016` earlier gives no reading rather than a wrong one, and a reset asks for
  `R1016` again before it writes and before it reports a clear. A reset could report "Cleared"
  while `R1016[69]` was still set. The retry checks first that the same pack is still there. It
  adds a few seconds to each reading of a pack that never answers `R1016`.
- A pack that answers the wake but then misses a register now shows "Read incomplete" instead of
  "No response", also when the wake before a retry fails.
- Reset: an `R1016[69]` bit seen for the first time after the write (the pack had not answered
  `R1016` before it) no longer ends the run as "Still locked" with a fault recorded against the
  pack; the outcome is unknown, shown as "Read incomplete", and the next reading judges it. The Debug screen shows `--` for
  the seventh lock byte when `R1016` was not read.
- The Repair screen no longer says "No lockout flag set" on a locked pack the reset does not apply
  to (it locked again, or it has a hardware fault): it says "Reset won't clear" and why.
- PC bridge: a register read whose wake gets no answer returns "no reply" at once, instead of
  trying the register on a silent bus.
- The reset result screen shows what the run left: after a write with no answer afterwards it no
  longer shows the verdict read before the write as the verdict now, and a later re-read (a bridge
  reset) no longer changes the result of the run on screen.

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
