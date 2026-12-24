// SPDX-License-Identifier: PolyForm-Noncommercial-1.0.0
// Copyright (c) 2026 TheRepairForge
#pragma once
#include "pocketobi_bsl.h"

// R1012 lockout reset — the ONLY write path to the pack (DECISIONS.md D26).
// The 50/51 -> R1012 sequence (cleared locked batteries on the bench, including after a
// control; broader validation pending) is implemented in
// reset.cpp, behind a UI confirm, with the
// apply -> re-wake -> re-read -> retry loop the bench found necessary. Mirrors how
// PocketOBI isolates unlock.*.
//
// GATED by MV_RESET_ENABLED, 0 by default: while 0, resetLockout() returns false and
// resetLockoutEx() RS_DISABLED without touching the bus, so no write ships unless a
// build opts in with -DMV_RESET_ENABLED=1.
#ifndef MV_RESET_ENABLED
#define MV_RESET_ENABLED 0
#endif

// Bench / filming aids, both 0 by default and never in a release env (platformio.ini *-reset envs):
//   MV_RESET_LOG    — a serial record of the reset: full R1001/1003/1004/1009/1010 dump before any
//                     write, the lock bytes after each attempt, the same dump after. One locked
//                     pack = one take; this keeps the data even if the camera misses it. Shares the
//                     USB serial with the bridge, so PackScope must NOT be connected (COMM_DEBUG rule).
//   MV_RESET_DRYRUN — the whole flow (reads, attempts, timings, screens) WITHOUT a single R1012
//                     write: rehearse the take on the locked pack as often as needed. The confirm
//                     screen says DRY RUN; the result will read "survived" because nothing was sent.
#ifndef MV_RESET_LOG
#define MV_RESET_LOG 0
#endif
#ifndef MV_RESET_DRYRUN
#define MV_RESET_DRYRUN 0
#endif

// Applications per run (each = 6 (50,51) pairs, then re-wake + re-read; reset.cpp): 4 = at most
// 48 R1012 writes, twice what cleared the second bench pack. The UI shows it ("Attempt n/4").
#define MV_RESET_ATTEMPTS 4

// Attempt the lockout reset. Returns true only if the flag was observed cleared.
// S0/bring-up (MV_RESET_ENABLED 0): always false, no bus activity.
// `progress` (optional) is called before each attempt with (attempt 1..total, total) so the
// UI can show where it is -- display only, it never influences the sequence.
typedef void (*ResetProgressFn)(int attempt, int total);
bool resetLockout(ResetProgressFn progress = nullptr);

// Richer result of the same reset, for the PC bridge (opcode 0x11, bridge.cpp): the outcome as a
// status code plus the live lockout mask read before and after. `resetLockout()` above is exactly
// `resetLockoutEx(...) == RS_CLEARED`; the on-device Repair flow keeps calling that.
// The values are WIRE VALUES (the response's status byte) — never renumber them.
//   RS_DISABLED    build has MV_RESET_ENABLED 0: no bus activity at all, nothing was written.
//   RS_CLEARED     the seven lock bytes (R1004[17..22], R1016[69]; R1004[18] b0 masked) read 0 after
//                  an application, and none of 3 more reads saw a bit set again (a mute hold read is skipped, as on the bench, but
//                  at least one must answer).
//   RS_SURVIVED    after the run (every application, a hold read that saw it again, or a lock flag
//                  the run was not gated on appearing), a flag still set on a valid read of the same
//                  pack: rule 5 / F5, a real
//                  fault (maskSurvivedReset). The pack is refused for the rest of the session.
//   RS_NOTHING     no lockout flag was set, so nothing was written.
//   RS_NO_PACK     the pack did not answer. after == 0: before any write (nothing was written);
//                  after == 0xFF: it was written, then never answered again, another pack answered
//                  instead, no hold read confirmed a clear, or R1016[69] was first read, set,
//                  after the write (RR_LATE_LOCK): outcome unknown.
//   RS_BAD_REQUEST refused, nothing written: the request lacked the confirm byte (bridge), the bridge
//                  cooldown, or the gate below (resetLastRefusal(): another pack than expected, a
//                  pack that already survived a run, or a verdict rated RC_NONE / RC_FUTILE).
//   RS_READY       bridge only: answer to the QUERY request (no write, no bus): the reset is enabled in this
//                  build, so an armed request WILL write. A disabled build answers RS_DISABLED instead.
// `before` / `after` are the OR of the seven lock bytes before / after the run (0 = no lock bit;
// before 2026-11-22 they were R1004[20] alone); 0xFF in `after` = the pack went mute and the final
// bytes could not be read.
enum ResetStatus : uint8_t {
  RS_DISABLED = 0, RS_CLEARED = 1, RS_SURVIVED = 2, RS_NOTHING = 3, RS_NO_PACK = 4,
  RS_BAD_REQUEST = 5, RS_READY = 6
};
// Whoever asks (screen or bridge 0x11), resetLockoutEx() first re-reads the WHOLE pack (identity,
// live state, error log) into `bat` and runs the same verdict + confidence gate as the screen:
// nothing is written unless the pack attached NOW is rated RC_LIKELY or RC_POSSIBLE (a lock that is
// not a FAULT and holds no over-voltage bit, D83) and it did not survive a run. Then, before every
// application and on every read after one, it re-reads the identity (R1001) and the lock bytes
// (R1004, and R1016 when the pack answers it) under one wake: a pack whose
// identity changed is never written again, and the run ends RS_NO_PACK with after = 0xFF (the pack
// that was written is gone, its outcome unknown). Every RS_BAD_REQUEST below is decided before the
// first write. `expect` (optional) = the pack the user diagnosed: a different pack is refused.
struct ResetExpect { uint8_t model; char serial[16]; };
ResetStatus resetLockoutEx(uint8_t &before, uint8_t &after, ResetProgressFn progress = nullptr,
                           const ResetExpect *expect = nullptr);

// Why the last resetLockoutEx() answered RS_BAD_REQUEST (display only; the wire keeps the one
// status, D53 pt 3). RR_NONE after any other status, but for RR_LATE_LOCK.
enum ResetRefusal : uint8_t {
  RR_NONE = 0,
  RR_PACK_CHANGED,     // the pack attached is not the one expected / just read: nothing written
  RR_SURVIVED,         // this pack already survived a run this session
  RR_GATE,             // the fresh verdict rates the reset RC_NONE or RC_FUTILE (hardware fault,
                       // nothing to clear, or a live over-voltage bit)
  RR_LATE_LOCK         // not a refusal: RS_NO_PACK / after 0xFF where the pack DID answer, and gave
                       // R1016[69] set for the first time after the write (outcome unknown)
};
ResetRefusal resetLastRefusal();

// A run that may have written (CLEARED, SURVIVED, or written-then-mute), whichever path ran it:
// millis() of its end, so the bridge cooldown (D53) also follows a run started on the screen.
bool resetWroteSince(unsigned long windowMs);
// Some pack survived a full run since boot (the bridge then refuses armed requests until reboot, D53).
bool resetAnySurvived();

// True if `b` is the pack (model id + serial) whose lockout survived a run this session.
// readAllData() sets maskSurvivedReset from it, so a re-read keeps that pack's FAULT verdict.
bool resetSurvivedFor(const MVBatteryData &b);

// The tool is an ADVISOR, not a gatekeeper: the reset is ALWAYS attemptable — we never
// refuse the user the try. `resetConfidence()` is only how LIKELY it is to help, shown as
// a pill next to the (always-present) reset control:
//   RC_LIKELY   — every set lock bit is a bench-characterised (model, bit) pair: it cleared and held
//                 on the bench.
//   RC_POSSIBLE — any other lock on a pack that is not a FAULT (D83): offered, worded "may clear, may
//                 re-lock". A re-lock after a full run turns the pack FAULT (rule 5).
//   RC_FUTILE   — over-charge / over-voltage: won't clear; the write is refused.
//   RC_NONE     — nothing a reset could act on (healthy, or a pure hardware fault such as a
//                 dead cell or a broken sensor) — "no lockout to clear"; the write is refused.
// Values are internal (never on the wire); RC_POSSIBLE is appended so the others keep theirs.
enum ResetConfidence : uint8_t { RC_NONE = 0, RC_LIKELY, RC_FUTILE, RC_POSSIBLE };
// True iff the rating lets the write run (RC_LIKELY or RC_POSSIBLE): the one gate of every path.
inline bool resetOffered(ResetConfidence rc) { return rc == RC_LIKELY || rc == RC_POSSIBLE; }
ResetConfidence resetConfidence(const MVBatteryData &b, Verdict v);

// Pre-reset WARNING rule: an over-charge / over-voltage
// condition is NOT clearable by the 50/51 reset — the UI must warn and never present
// the reset as a confident fix. It fires on the MVF_OVERCHARGE family (Over-Charge-2
// {8,9,108,109} + Protect Over-Voltage {216,217}), which errclass sets via
// criticalOverCharge and which already forces V_FAULT. Independent of MV_RESET_ENABLED:
// it is a truth about the pack, shown even in a read-only build.
bool resetNonResettableWarning(const MVBatteryData &b);
