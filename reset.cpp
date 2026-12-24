// SPDX-License-Identifier: PolyForm-Noncommercial-1.0.0
// Copyright (c) 2026 TheRepairForge
// PocketOBI-BSL — R1012 lockout reset. Gated by MV_RESET_ENABLED. On our bench, the 50/51
// sequence cleared R1004[20] 128->0 on a locked BSL36A18 (held through a power-cycle), and
// again after a control (time, wake, charger and a single 50/51 pass all left the battery
// locked; the retry loop cleared it on its 2nd application). Validated on a small sample of
// one model, broader validation pending. Every release env ships it enabled
// (DECISIONS.md D71), so the UI says "likely", never "will".
//
// The sequence is the one that cleared the controlled case on the bench: 6 (50,51) pairs at a
// 500 ms gap per application, re-wake + re-read after each, and a clear is only believed
// after 3 more reads 1 s apart. It cleared on its 2nd application (24 writes).
//
// WRITE CAP / safety: resetLockoutEx does up to MV_RESET_ATTEMPTS (4)
// applications = a hard ceiling of 48 R1012 writes per run, twice what cleared the pack.
// A BMS write is potentially irreversible; whether that many repeated 50/51 writes are
// themselves harmless is UNTESTED (D71 pt 3). Runs are bounded too: a pack whose lockout
// survived is refused for the rest of the session, on-device and over the bridge alike
// (rstSurvived below); the bridge adds its own cooldown (bridge.cpp).
//
// Isolation-by-construction (DECISIONS.md D26, "the ONLY write path to the pack"):
// this file owns its OWN private TX primitives rather than reusing protocol.cpp's —
// so "grep protocol.cpp for a write" staying empty is a structural guarantee, not a
// convention someone has to remember. Reads (mvWake/mvReadRegister) are shared via
// protocol.h; only the write bit-bang is duplicated, deliberately.
#include "pocketobi_bsl.h"
#include "protocol.h"
#include "verdict.h"
#include "decode.h"    // readAllData(): the fresh read before any write
#include "reset.h"

#if MV_RESET_ENABLED
// ---- Private write-only TX (mirrors protocol.cpp's timing exactly; MV_TX_PIN /
// MV_TX_INV_PIN from board_config.h) ----
static const uint32_t RST_BIT_US = 104;   // 9600 8N1

static inline void rstSetInv(int level) {
#if MV_TX_INV_PIN >= 0
  digitalWrite(MV_TX_INV_PIN, level);
#else
  (void)level;
#endif
}
static inline void rstTxIdle() { digitalWrite(MV_TX_PIN, LOW); rstSetInv(HIGH); }

static void rstTxByte(uint8_t b) {
  digitalWrite(MV_TX_PIN, HIGH); rstSetInv(LOW);          // start bit
  delayMicroseconds(RST_BIT_US);
  for (uint8_t m = 1; m; m <<= 1) {                       // 8 data bits, LSB first
    if (b & m) { digitalWrite(MV_TX_PIN, LOW);  rstSetInv(HIGH); }
    else       { digitalWrite(MV_TX_PIN, HIGH); rstSetInv(LOW);  }
    delayMicroseconds(RST_BIT_US);
  }
  rstTxIdle();                                            // stop bit + idle
  delayMicroseconds(RST_BIT_US);
}
static void rstTxStr(const char *s) { while (*s) rstTxByte((uint8_t)*s++); }

static void rstEnsurePins() {
  pinMode(MV_TX_PIN, OUTPUT);
#if MV_TX_INV_PIN >= 0
  pinMode(MV_TX_INV_PIN, OUTPUT);
#endif
  rstTxIdle();
}

// Write frame, byte-exact with the sequence validated on the bench:
// "R{reg}\r\n{N:03}\r\n{value:03}\r\n{checksum:05}\r\n\r\n". N=2 (one data field at
// index 2); checksum = the single data value. ONLY 50 and 51 are ever sent to R1012 —
// do not fuzz this register.
static void rstWriteFrame(int reg, int value) {
  char buf[40];
  snprintf(buf, sizeof(buf), "R%d\r\n%03d\r\n%03d\r\n%05d\r\n\r\n", reg, 2, value, value);
  rstTxStr(buf);
}

// One application: the (50, 51) pair x RST_PAIRS, RST_GAP_MS after each pair (facts from the
// bench run that cleared the pack, not tuning: 6 pairs, 500 ms). 12 R1012 writes per call.
// MV_RESET_DRYRUN keeps every delay but sends nothing, so a rehearsal has the real timing.
static const int      RST_PAIRS        = 6;
static const uint32_t RST_GAP_MS       = 500;
static const int      RST_HOLD_READS   = 3;      // as on the bench: a clear must HOLD
static const uint32_t RST_HOLD_GAP_MS  = 1000;   // 1 s apart, as on the bench
#if MV_RESET_LOG
#define RST_LOG(...) Serial.printf(__VA_ARGS__)
#else
#define RST_LOG(...) do {} while (0)
#endif

static void rstWriteOrSkip(int value) {
#if MV_RESET_DRYRUN
  RST_LOG("   R1012 <- %d  (DRY RUN, not sent)\n", value);
#else
  rstWriteFrame(1012, value);
  RST_LOG("   R1012 <- %d\n", value);
#endif
}

static void rstSendSequence() {
  rstEnsurePins();
  for (int rep = 0; rep < RST_PAIRS; rep++) {
    rstWriteOrSkip(50); delay(30);
    rstWriteOrSkip(51); delay(30);
    delay(RST_GAP_MS);
  }
}

#if MV_RESET_LOG
// Raw fields of the registers the decode uses, one line each (index = out[] index), so a take
// can be tied out off-bench.
static void rstDumpRegisters(const char *tag) {
  static const int REGS[] = {1001, 1003, 1004, 1009, 1010};
  Serial.printf("--- %s ---\n", tag);
  if (!mvWake()) { Serial.println("   (pack mute)"); return; }
  long f[80];
  for (int r : REGS) {
    int nf = mvReadRegister(r, f, 80);
    Serial.printf("R%d n=%d:", r, nf);
    for (int i = 0; i < nf; i++) Serial.printf(" %ld", f[i]);
    Serial.println();
  }
}
#endif

// The live pack state, fresh off the bus, identity and lockout under ONE wake (so a swap between
// two wakes cannot pair one pack's identity with another's mask). `model` / `serial` = R1001, built
// exactly as decode.cpp builds bat.serial. `lk` = the seven lock bytes (mvLockFlagsFrom, the same
// read the verdict uses; [6] = R1016[69], read only when the pack answered R1016 on the fresh read).
// The run starts, stops and is judged on all of them; `m20` = R1004[20] is kept for the log.
// valid = false if the pack didn't answer.
// try1016: on a pack that has not answered R1016 in this run, ask it anyway (#94 B1): the fresh read
// may have missed it, and a clear judged on R1004 alone would hide an armed R1016[69]. Done on the
// read before the first write and on the hold reads that confirm a clear; once R1016 answers, it is
// required on every later read of the run.
struct RstState { bool valid; uint8_t model; char serial[16]; uint8_t m20; uint8_t lk[7]; };
static bool rstRead1016 = false;              // the pack answered R1016 in this run (fresh read or since)
static RstState rstReadState(bool try1016 = false) {
  RstState s;
  s.valid = false; s.model = 0; s.serial[0] = 0; s.m20 = 0;
  memset(s.lk, 0, sizeof(s.lk));
  mvLastRead = MR_OK;                         // a failed wake is mvLastWake's to explain (never a stale partial)
  if (!mvWake()) return s;
  mvLastRead = MR_PARTIAL;                    // the pack answered the wake: any miss below is a partial read
  long f[80];
  int nf = mvReadRegister(1001, f, 80);
  if (nf <= 2) return s;
  s.model = (uint8_t)f[2];
  if (nf > 13)
    snprintf(s.serial, sizeof(s.serial), "%02u%02u%02u%02u%02u%02u",
             (uint8_t)f[8], (uint8_t)f[9], (uint8_t)f[10],
             (unsigned)f[11], (unsigned)f[12], (unsigned)f[13]);
  nf = mvReadRegister(1004, f, 80);
  if (nf <= 21) return s;
  s.m20 = (uint8_t)f[19];
  mvLockFlagsFrom(f, nf, s.model, s.lk);
  if (rstRead1016 || try1016) {
    // Answered R1016 in this run: a miss now is a failed read, never "byte 6 clear". Not answered
    // yet: a miss leaves it a pack without R1016; a validated frame too short for [69] is a failed read.
    nf = mvReadRegister(1016, f, 80);
    if (nf > 68) {
      s.lk[6] = mvLockByte(f[68]);
      if (!rstRead1016) mvNote1016Seen(s.model, s.serial);   // a later Diagnose read must not miss it silently
      rstRead1016 = true;
    } else if (rstRead1016 || nf >= 0) {
      return s;
    }
  }
  mvLastRead = MR_OK;
  s.valid = true;
  RST_LOG("   lock bytes R1004[17..22] R1016[69] = %02X %02X %02X %02X %02X %02X  %02X\n",
          s.lk[0], s.lk[1], s.lk[2], s.lk[3], s.lk[4], s.lk[5], s.lk[6]);
  return s;
}

static bool rstSamePack(const RstState &s, uint8_t model, const char *serial) {
  return s.model == model && strcmp(s.serial, serial) == 0;
}

// No lock left: the run's success test.
static bool rstIsClear(const RstState &s) { return !mvAnyLock(s.lk); }
// A bit that was not set when the run started: not the lock this run was gated on, so stop
// writing; never CLEARED.
// pre1016: R1016 answered by the pre-write read; if not, pre.lk[6] is unknown, not 0, and byte 7
// is no evidence of a new lock (#94 B-2).
static bool rstNewLock(const RstState &s, const RstState &pre, bool pre1016) {
  for (int i = 0; i < (pre1016 ? 7 : 6); i++) if (s.lk[i] & ~pre.lk[i]) return true;
  return false;
}
// The mask reported in before / after: the OR of the seven lock bytes (0 = no lock).
static uint8_t rstMask(const RstState &s) {
  uint8_t o = 0;
  for (int i = 0; i < 7; i++) o |= s.lk[i];
  return o;
}
#endif  // MV_RESET_ENABLED

// The pack whose lockout survived a full run this session (one is enough: a repairer works
// on one pack at a time). Refused from then on, and its verdict stays FAULT across re-reads.
static bool    rstSurvivedSet = false;
static uint8_t rstSurvivedModel = 0;
static char    rstSurvivedSerial[16] = {0};
static ResetRefusal rstRefusal = RR_NONE;
static bool    rstWrote = false;              // a run that may have written ended since boot
static unsigned long rstWroteMs = 0;          // millis() at the end of that run

bool resetSurvivedFor(const MVBatteryData &b) {
  return rstSurvivedSet && b.modelId == rstSurvivedModel && strcmp(b.serial, rstSurvivedSerial) == 0;
}
ResetRefusal resetLastRefusal() { return rstRefusal; }
bool resetWroteSince(unsigned long windowMs) { return rstWrote && (millis() - rstWroteMs) < windowMs; }
bool resetAnySurvived() { return rstSurvivedSet; }

#if MV_RESET_ENABLED
static ResetStatus rstRefuse(ResetRefusal why) { rstRefusal = why; return RS_BAD_REQUEST; }
#endif

ResetStatus resetLockoutEx(uint8_t &before, uint8_t &after, ResetProgressFn progress,
                           const ResetExpect *expect) {
  before = 0;
  after = 0;
  rstRefusal = RR_NONE;
#if MV_RESET_ENABLED
  RST_LOG("\n=== R1012 reset%s, %lu ms ===\n", MV_RESET_DRYRUN ? " (DRY RUN)" : "", millis());
#if MV_RESET_LOG
  rstDumpRegisters("BEFORE");
#endif
  // 1. A fresh, complete reading of the pack attached NOW (identity, live state, error log), and the
  //    same verdict + confidence gate the screen applies, whoever asks: the bridge 0x11 used to write
  //    on (model, R1004[20]) alone, without the error log, the cells or the fuse (review #3). The
  //    cached `bat` becomes this pack's, so the result below never lands on another pack's data.
  bool readOk = readAllData();
  verdict = computeVerdict(bat);              // V_UNKNOWN on a failed read: `bat` was cleared
  if (!readOk) return RS_NO_PACK;             // pack mute or partial: nothing was written
  for (int i = 0; i < 7; i++) before |= bat.lockFlags[i];
  rstRead1016 = bat.answered1016;
  RST_LOG("model %u serial %s, lock bytes %02X %02X %02X %02X %02X %02X %02X, verdict %d\n",
          bat.modelId, bat.serial, bat.lockFlags[0], bat.lockFlags[1], bat.lockFlags[2],
          bat.lockFlags[3], bat.lockFlags[4], bat.lockFlags[5], bat.lockFlags[6], (int)verdict);
  if (expect && (bat.modelId != expect->model || strcmp(bat.serial, expect->serial) != 0))
    return rstRefuse(RR_PACK_CHANGED);        // not the pack the user diagnosed
  if (resetSurvivedFor(bat)) return rstRefuse(RR_SURVIVED);   // already survived a full run
  if (!mvAnyLock(bat.lockFlags)) return RS_NOTHING;           // no lock bit set -> nothing to clear
  // D83: any lock that is not a FAULT and holds no over-voltage bit is written (LIKELY or POSSIBLE).
  if (!resetOffered(resetConfidence(bat, verdict))) return rstRefuse(RR_GATE);
  const uint8_t idModel = bat.modelId;
  char idSerial[16];
  strncpy(idSerial, bat.serial, sizeof(idSerial) - 1);
  idSerial[sizeof(idSerial) - 1] = 0;

  // 2. Right before the first write: the same pack, still locked, and no over-voltage bit.
  RstState pre = rstReadState(true);          // asks R1016 even if the fresh read missed it (B1)
  if (!pre.valid) return RS_NO_PACK;          // mute: nothing was written
  if (!rstSamePack(pre, idModel, idSerial)) return rstRefuse(RR_PACK_CHANGED);
  if (rstIsClear(pre)) { before = 0; return RS_NOTHING; }
  if (mvLockOverVolt(pre.lk)) return rstRefuse(RR_GATE);
  before = rstMask(pre);
  // Did the pre-write read get R1016[69]? If not (a pack never seen answering it, missed again), its
  // seventh byte is unknown, not 0: a bit seen there later says nothing about what the write did.
  const bool pre1016 = rstRead1016;
  bool late1016 = false;                      // R1016[69] set, first answered after the pre-write read

  // 3. apply -> re-wake -> re-read -> retry, as the bench run that cleared the pack: ONE application
  //    is not reliable (the bench control showed it), repeated ones cleared it. Every application is
  //    preceded by a valid read of THIS pack: the previous attempt's read, or, if that one was mute,
  //    one more read (a pack mute twice in a row is not written blind, it may have been swapped).
  RstState last = pre;                        // the last valid read of this pack
  bool lastFresh = true;                      // `last` was read since the last application
  bool wrote = false, cleared = false, swapped = false, otherAppeared = false;
  for (int attempt = 0; attempt < MV_RESET_ATTEMPTS && !cleared; attempt++) {
    if (!lastFresh) {
      RstState s = rstReadState();
      RST_LOG("re-read before attempt %d: %s\n", attempt + 1, s.valid ? "ok" : "mute");
      if (!s.valid) break;                    // mute again: stop, outcome unknown
      if (!rstSamePack(s, idModel, idSerial)) { swapped = true; break; }
      last = s;
      lastFresh = true;                       // a valid read of this pack since the last application
      if (rstIsClear(s)) { cleared = true; break; }
      if (rstNewLock(s, pre, pre1016)) { otherAppeared = true; break; }   // a lock we did not gate on
    }
    if (progress) progress(attempt + 1, MV_RESET_ATTEMPTS);
    RST_LOG("attempt %d/%d\n", attempt + 1, MV_RESET_ATTEMPTS);
    rstSendSequence();
    wrote = true;
    lastFresh = false;
    delay(200);
    RstState a = rstReadState();              // re-wakes first: the write sleeps the pack
    RST_LOG("after attempt %d: lock OR = %d%s\n", attempt + 1, a.valid ? rstMask(a) : -1,
            a.valid ? "" : " (mute)");
    if (!a.valid) continue;                   // mute this time: re-read before the next attempt
    if (!rstSamePack(a, idModel, idSerial)) { swapped = true; break; }
    last = a;
    lastFresh = true;
    // A bit that was not set at the start (another flag, or R1004[20] turned into another value):
    // not the lock this run was gated on, so stop writing; never CLEARED.
    if (rstNewLock(a, pre, pre1016)) { otherAppeared = true; break; }
    cleared = rstIsClear(a);
  }

  // 4. A clear is believed only if it HOLDS over a few more reads of the same pack (as on the bench);
  //    a mute read proves nothing either way and is skipped, but at least one must answer.
  int heldReads = 0;
  for (int i = 0; cleared && !swapped && i < RST_HOLD_READS; i++) {
    delay(RST_HOLD_GAP_MS);
    RstState h = rstReadState(true);          // a clear is judged on all seven bytes it can get (B1)
    RST_LOG("hold read %d: lock OR = %d\n", i + 1, h.valid ? rstMask(h) : -1);
    if (!h.valid) continue;
    if (!rstSamePack(h, idModel, idSerial)) { swapped = true; cleared = false; break; }
    heldReads++;
    if (!rstIsClear(h)) {
      cleared = false; last = h; otherAppeared = rstNewLock(h, pre, pre1016);
      // B-2: only R1016[69] holds a lock, and it was unknown before the write. A re-lock on R1004
      // too stays a re-lock (SURVIVED), judged on the six bytes the run did know.
      bool r1004Lock = false;
      for (int k = 0; k < 6; k++) if (h.lk[k]) r1004Lock = true;
      if (!pre1016 && h.lk[6] && !r1004Lock) { late1016 = true; break; }
    }
  }
#if MV_RESET_LOG
  rstDumpRegisters(cleared ? "AFTER (cleared)" : "AFTER (not cleared)");
#endif
#if !MV_RESET_DRYRUN
  if (wrote) { rstWrote = true; rstWroteMs = millis(); }   // a dry run sent nothing: no cooldown
#endif

  if (late1016) {
    // R1004 cleared, then R1016 answered for the first time with R1016[69] set (#94 B-2): that byte
    // was never gated nor written against, and nothing says whether it was set before the write.
    // Not a re-lock, not a clear: the outcome is unknown, nothing is recorded, and the next reading
    // (which now knows the pack answers R1016, D84 session memory) judges the pack on all seven bytes.
    RST_LOG("R1016[69] = %02X first answered after the write: outcome unknown, re-read\n", last.lk[6]);
    after = 0xFF;
    rstRefusal = RR_LATE_LOCK;              // the pack answered: the screen must not say "no response"
    return RS_NO_PACK;
  }
  if (swapped || (cleared && heldReads == 0)) {
    // The pack that was written is no longer the one answering, or the clear was never confirmed
    // by a single hold read: the outcome is unknown. Nothing is recorded against either pack.
    RST_LOG("%s\n", swapped ? "pack changed during the run: stopped" : "clear not confirmed (hold reads mute)");
    after = 0xFF;
    return RS_NO_PACK;
  }
  if (cleared) {
    after = 0;
    memset(bat.lockFlags, 0, sizeof(bat.lockFlags));
    mvRefreshLockDerived(bat);
    bat.maskSurvivedReset = false;
    verdict = computeVerdict(bat);
    return RS_CLEARED;
  }
  if (!lastFresh && !otherAppeared) {
    // Written, but the pack never answered afterwards: the outcome is unknown. Not a FAULT
    // (no measurement says so); after = 0xFF tells both sides "written, then mute".
    after = 0xFF;
    return RS_NO_PACK;
  }
  // Still locked after the run, on a valid read of the same pack (R1004[20] still set, or another
  // lock flag appeared): rule 5 / F5 honest limit. Remember the pack so it is not hammered again
  // this session -- except in a dry run, which wrote nothing and must stay repeatable.
  after = rstMask(last);
#if !MV_RESET_DRYRUN
  memcpy(bat.lockFlags, last.lk, sizeof(bat.lockFlags));
  mvRefreshLockDerived(bat);
  bat.maskSurvivedReset = true;
  rstSurvivedSet = true;
  rstSurvivedModel = idModel;
  strncpy(rstSurvivedSerial, idSerial, sizeof(rstSurvivedSerial) - 1);
  verdict = computeVerdict(bat);
#endif
  return RS_SURVIVED;
#else
  (void)progress; (void)expect;
  return RS_DISABLED;   // bring-up: never writes, never touches the bus
#endif
}

// The on-device Repair flow's entry point: true only if the flag was observed cleared.
bool resetLockout(ResetProgressFn progress) {
  uint8_t before, after;
  return resetLockoutEx(before, after, progress) == RS_CLEARED;
}

// Pre-reset WARNING rule: over-charge / over-voltage is NOT resettable (see reset.h).
// One source of truth for both the UI warning and the RC_FUTILE confidence below.
bool resetNonResettableWarning(const MVBatteryData &b) {
  if (b.criticalOverCharge) return true;   // over-charge / over-voltage code in the log
  // A live over-voltage lock bit (R1004[17] b0, R1004[20] b1-b2): the cell is over-charged now.
  return mvLockOverVolt(b.lockFlags);
}

// The rating shown on Diagnose / Confirm, and the gate of every write path (resetOffered()).
// Independent of MV_RESET_ENABLED — the rating is a truth about the pack, shown even in a
// read-only build.
ResetConfidence resetConfidence(const MVBatteryData &b, Verdict v) {
  if (resetNonResettableWarning(b)) return RC_FUTILE;   // over-charge/over-voltage
  // A REPAIRABLE flat pack with no lock bit needs a charge, not a reset.
  if (v != V_REPAIRABLE || !mvAnyLock(b.lockFlags)) return RC_NONE;
  // D83: every set bit cleared and held on the bench -> LIKELY; any other lock -> POSSIBLE.
  return mvLockCharacterised(b.modelId, b.lockFlags) ? RC_LIKELY : RC_POSSIBLE;
}
