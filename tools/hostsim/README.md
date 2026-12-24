# hostsim: the reset path on a PC

Compiles the firmware's real `reset.cpp`, `decode.cpp`, `verdict.cpp`, `errclass.cpp` and `bridge.cpp` with
`MV_RESET_ENABLED=1` against `shim/` (empty Arduino/display headers) and a fake pack bus, then runs
scripted packs through `resetLockoutEx()` and `computeVerdict()`:

    python tools/hostsim/test_reset.py

The fake bus answers `mvWake()` / `mvReadRegister()` from register arrays and decodes the R1012
frames back from the levels `reset.cpp` drives on `MV_TX_PIN`, so a counted write is exactly what
would leave the board. Scenarios: pack swapped mid-run, mute reads after a write, the fresh-read gate
(dead cell, fuse, internal short, no error log), other lock flags of `R1004[17..22]`, hold reads,
the survived-pack refusal, the write record the bridge cooldown reads, a missed R1016 read (#94 B1),
the bridge's `0x10` read after a failed wake (#94 B2, `serviceBridge()` fed through a fake `Serial`).
`CXX="g++ -DHOSTSIM_NO_READ_STATE"` skips the checks that need `mvLastRead` (decode.h).

`--fw-dir <tree> --old-api` runs the same checks against an older tree (the checks that need the
newer `reset.h` API are skipped), to show which ones it fails.

- Needs `g++` (MinGW-w64 on Windows); `CXX` overrides it. Output: `tools/hostsim/out/` (gitignored).
- `reset_test_main.cpp` is wrapped whole in `#ifdef POCKETOBI_HOSTSIM`: PlatformIO compiles every
  `.cpp` under the firmware root, the runner is the only place that defines it.

## Real packs: `test_packs.py`

    python tools/hostsim/test_packs.py [--show] [--desk <PackScope checkout>]

`packs.json` holds the register frames of real packs read on the bench (36 V and
18 V, healthy, locked, reset, collapsed cells; serial tail scrubbed) and, per pack, the expected
decode and verdict (`expect`) with the reason in one line (`why`). `packs_test_main.cpp` answers the
firmware's real `readAllData()` from those frames; the script checks the firmware against `expect`,
PackScope's `decode_all()` + verdict against `expect`, and the two sides against each other.
PackScope's `tests/test_bsl_packs.py` runs its side on the same file.

A decode or verdict change that moves one of these packs fails here. If the move is intended, change
that pack's `expect` and `why` in the same commit, and say why in the commit message.
