// SPDX-License-Identifier: PolyForm-Noncommercial-1.0.0
// Copyright (c) 2026 TheRepairForge
// PocketOBI-BSL — verdict engine.
#include "pocketobi_bsl.h"
#include "errclass.h"
#include "verdict.h"

// ---------------- Model classes ----------------
// Three pack families share one mask set each. Ids from the model list (decode.cpp modelName);
// an id outside the lists (12 V packs, unknown ids) gets no maker mask and the 36 V lock mask.
enum MvModelClass : uint8_t { MC_UNKNOWN, MC_36, MC_36B, MC_18M };
static MvModelClass mvModelClass(uint8_t id) {
  switch (id) {
    case 2: case 3: case 9: case 17: case 18: case 22: case 25: case 27: return MC_36;   // ...A18/B18/C18, X, MVT
    case 10: case 11: case 19: case 20: case 23: case 26: case 28:       return MC_36B;  // ...18B, BX, MVBT
    case 13: case 14: case 15: case 16:                                  return MC_18M;  // BSL18xxM
    default:                                                             return MC_UNKNOWN;
  }
}
bool mvIs18VModel(uint8_t id) { return mvModelClass(id) == MC_18M; }

// ---------------- The lock fingerprint (seven bytes) ----------------
// Index = register order: [0..5] = R1004[17..22], [6] = R1016[69]. One value rule for every byte:
// a missing or negative field reads 0, a value above a byte reads 0xFF (all bits: never a silent clear).
uint8_t mvLockByte(long v) { return v <= 0 ? 0 : (v > 0xFF ? 0xFF : (uint8_t)v); }
// R1004[18] b0 is masked out on the non-B families: it was set on unlocked BSL36A18 packs (one before
// and after its clear), not a lock. The B family keeps it: its lock mask holds the output on any bit.
static const uint8_t MV_R1004_18_STATUS_BIT = 0x01;
void mvLockFlagsFrom(const long *f, int nf, uint8_t modelId, uint8_t out[7]) {
  for (int i = 0; i < 6; i++) {                         // R1004[17..22] = out[16..21]
    uint8_t v = mvLockByte((16 + i < nf) ? f[16 + i] : 0);
    if (i == 1 && mvModelClass(modelId) != MC_36B) v &= (uint8_t)~MV_R1004_18_STATUS_BIT;
    out[i] = v;
  }
  out[6] = 0;                                           // R1016[69]: filled by the R1016 read
}

bool mvAnyLock(const uint8_t fl[7]) {
  for (int i = 0; i < 7; i++) if (fl[i]) return true;
  return false;
}

// The maker's per-model "broken" masks over the fingerprint: a pack is condemned when any set bit
// meets its mask. Shown as a line of its own, never the verdict.
static const uint8_t MV_MAKER_MASK[4][7] = {
  {0, 0, 0, 0, 0, 0, 0},                                // MC_UNKNOWN: no mask known
  {0x42, 0x00, 0xE0, 0x80, 0x00, 0x13, 0x03},           // MC_36
  {0x42, 0x00, 0xC0, 0x00, 0x00, 0x33, 0x03},           // MC_36B
  {0x02, 0x00, 0x00, 0x80, 0x00, 0x00, 0x03},           // MC_18M
};
bool mvMakerBroken(uint8_t modelId, const uint8_t fl[7], bool *known) {
  MvModelClass c = mvModelClass(modelId);
  if (known) *known = (c != MC_UNKNOWN);
  for (int i = 0; i < 7; i++) if (fl[i] & MV_MAKER_MASK[c][i]) return true;
  return false;
}

// The bits that hold the pack's own output off and light its fault LEDs. MC_36B: the B family's
// mask (R1004[18] any bit). MC_36 / MC_18M: INFERRED -- the maker mask, plus R1004[22] b7 (field
// reports of 36 V packs locked on it) and the imbalance bits R1004[20] b6 / R1016[69] b0-2. Bench
// 2026-11-22: it agreed with the blinking fault LEDs on every battery read (36 V, B18 and
// 18 V). Display only: the verdict judges every set bit (computeVerdict).
static const uint8_t MV_LOCK_MASK[4][7] = {
  {0x42, 0x00, 0xE0, 0xC0, 0x00, 0x93, 0x07},           // MC_UNKNOWN: as MC_36
  {0x42, 0x00, 0xE0, 0xC0, 0x00, 0x93, 0x07},           // MC_36
  {0x40, 0xFF, 0xCF, 0x3F, 0x00, 0x7C, 0x07},           // MC_36B
  {0x02, 0x00, 0x00, 0xC0, 0x00, 0x80, 0x07},           // MC_18M
};
bool mvPackLocked(uint8_t modelId, const uint8_t fl[7]) {
  MvModelClass c = mvModelClass(modelId);
  for (int i = 0; i < 7; i++) if (fl[i] & MV_LOCK_MASK[c][i]) return true;
  return false;
}

// Every value derived from lockFlags[]; call after anything rewrites them (decode, reset, the UI),
// so no screen shows a pack lock or a maker verdict the bytes no longer say.
void mvRefreshLockDerived(MVBatteryData &b) {
  b.brokenMask = b.lockFlags[3];
  b.lockOther = false;
  for (int i = 0; i < 7; i++) if (i != 3 && b.lockFlags[i]) b.lockOther = true;
  b.lockedFw = mvPackLocked(b.modelId, b.lockFlags);
  b.makerBroken = mvMakerBroken(b.modelId, b.lockFlags, &b.makerKnown);
}

// ---------------- What each lock bit is about ----------------
// One class per bit (our own labels): names the reason line and the Faults rows. Bits whose
// trigger is not pinned are LC_OTHER.
#define O LC_OTHER
static const uint8_t MV_BIT_CLASS[7][8] = {
  // b0           b1              b2  b3              b4              b5              b6            b7
  {LC_OVERVOLT,  LC_CHARGE,      O,  LC_THERMAL,     O,              LC_THERMAL,     LC_CELL,      O},           // R1004[17]
  {LC_OVERDISCH, LC_OVERDISCH,   O,  LC_OVERDISCH,   LC_CURRENT,     LC_CURRENT,     LC_CURRENT,   LC_CURRENT},  // R1004[18]
  {O,            LC_THERMAL,     LC_THERMAL, LC_CHARGE, LC_THERMAL,  LC_THERMAL,     LC_CHARGE,    LC_CHARGE},   // R1004[19]
  {LC_THERMAL,   LC_OVERVOLT,    LC_OVERVOLT, LC_CHARGE, O,          O,              LC_IMBALANCE, LC_OVERDISCH},// R1004[20]
  {LC_IMBALANCE, LC_IMBALANCE,   LC_IMBALANCE, LC_IMBALANCE, LC_IMBALANCE, LC_IMBALANCE, LC_IMBALANCE, LC_IMBALANCE}, // R1004[21]
  {O,            LC_OVERDISCH,   O,  O,              LC_CHARGE,      LC_CHARGE,      O,            O},           // R1004[22]
  {LC_IMBALANCE, LC_IMBALANCE,   LC_IMBALANCE, O,    O,              O,              O,            O},           // R1016[69]
};
#undef O
MvLockClass mvLockBitClass(int idx, int bit) {
  return (idx >= 0 && idx < 7 && bit >= 0 && bit < 8) ? (MvLockClass)MV_BIT_CLASS[idx][bit] : LC_OTHER;
}

bool mvLockOverVolt(const uint8_t fl[7]) {
  for (int i = 0; i < 7; i++)
    for (int bit = 0; bit < 8; bit++)
      if (((fl[i] >> bit) & 1) && mvLockBitClass(i, bit) == LC_OVERVOLT) return true;
  return false;
}

// Bench-characterised clearable (model, byte, bit) pairs (D26 amendment A3). They grade the reset
// offer (D83): all set bits in this list -> LIKELY; any other non-fault lock -> POSSIBLE.
//   BSL36A18, R1004[20] b7: cleared and held, negative control passed (2026-09/10).
//   BSL36A18, R1004[22] b4: cleared on the first application and held, fault LEDs off (2026-11-22;
//   the charge that confirms it is pending).
struct MvClearable { uint8_t model; uint8_t idx; uint8_t bits; };
static const MvClearable MV_CLEARABLE[] = {
  {2, 3, 0x80},
  {2, 5, 0x10},
};
static uint8_t mvClearableBits(uint8_t modelId, int idx) {
  uint8_t m = 0;
  for (const MvClearable &c : MV_CLEARABLE) if (c.model == modelId && c.idx == idx) m |= c.bits;
  return m;
}
bool mvBitCharacterised(uint8_t modelId, int idx, int bit) {
  return (mvClearableBits(modelId, idx) >> bit) & 1;
}
bool mvLockCharacterised(uint8_t modelId, const uint8_t fl[7]) {
  if (!mvAnyLock(fl)) return false;
  for (int i = 0; i < 7; i++) if (fl[i] & ~mvClearableBits(modelId, i)) return false;
  return true;
}

// The class that names a lock: the most severe class among the set bits that are NOT
// characterised (all characterised -> LC_NONE: the pack is a REPAIRABLE candidate).
MvLockClass mvLockReasonClass(uint8_t modelId, const uint8_t fl[7]) {
  static const MvLockClass ORDER[] = { LC_OVERVOLT, LC_CELL, LC_IMBALANCE, LC_OVERDISCH, LC_CHARGE,
                                       LC_CURRENT, LC_THERMAL, LC_OTHER };
  for (MvLockClass want : ORDER)
    for (int i = 0; i < 7; i++)
      for (int bit = 0; bit < 8; bit++)
        if (((fl[i] >> bit) & 1) && !mvBitCharacterised(modelId, i, bit) && mvLockBitClass(i, bit) == want)
          return want;
  return LC_NONE;
}

// The class that names the R1016 fault snapshot (the "first trip" line), R1004[18] b0 ignored off
// the B family as on the live read. LC_NONE when nothing is set. Display only, never a verdict input.
// Its own order, not the live reason's: the snapshot is taken on a cell-abnormal, unbalance, extreme
// over-discharge, short or high-temperature event, so those classes name it first; over-voltage is
// not such an event and ranks after them (on the bench, two snapshots taken on an extreme
// over-discharge also held R1004[17] b0, and read "over-voltage" under the live order).
MvLockClass mvTripClass(uint8_t modelId, const uint8_t fl[6]) {
  static const MvLockClass ORDER[] = { LC_CELL, LC_IMBALANCE, LC_OVERDISCH, LC_CURRENT, LC_THERMAL,
                                       LC_CHARGE, LC_OVERVOLT, LC_OTHER };
  for (MvLockClass want : ORDER)
    for (int i = 0; i < 6; i++) {
      uint8_t v = fl[i];
      if (i == 1 && mvModelClass(modelId) != MC_36B) v &= (uint8_t)~MV_R1004_18_STATUS_BIT;
      for (int bit = 0; bit < 8; bit++)
        if (((v >> bit) & 1) && mvLockBitClass(i, bit) == want) return want;
    }
  return LC_NONE;
}

// True iff at least one uncharacterised bit is set and every one of them is over-discharge class.
bool mvLockOnlyOverDischarge(uint8_t modelId, const uint8_t fl[7]) {
  bool any = false;
  for (int i = 0; i < 7; i++)
    for (int bit = 0; bit < 8; bit++) {
      if (!((fl[i] >> bit) & 1) || mvBitCharacterised(modelId, i, bit)) continue;
      if (mvLockBitClass(i, bit) != LC_OVERDISCH) return false;
      any = true;
    }
  return any;
}

StrId mvLockClassStr(MvLockClass c) {
  switch (c) {
    case LC_OVERVOLT:  return S_LC_OVERVOLT;
    case LC_CELL:      return S_LC_CELL;
    case LC_IMBALANCE: return S_LC_IMBALANCE;
    case LC_OVERDISCH: return S_LC_OVERDISCH;
    case LC_CHARGE:    return S_LC_CHARGE;
    case LC_CURRENT:   return S_LC_CURRENT;
    case LC_THERMAL:   return S_LC_THERMAL;
    default:           return S_SUSPECT_LOCK;
  }
}

// ---------------- State-of-charge estimate ----------------
// Linear between these 5S-bank breakpoints (V -> %). An estimate, labelled so on screen.
float mvSocPct(float bankV) {
  static const float V[] = {14.5f, 16.0f, 16.935f, 17.93f, 18.705f, 19.41f, 20.25f};
  static const float P[] = {0, 10, 20, 40, 60, 80, 100};
  if (bankV <= V[0]) return 0;
  if (bankV >= V[6]) return 100;
  for (int i = 0; i < 6; i++)
    if (bankV <= V[i + 1]) return P[i] + (bankV - V[i]) * (P[i + 1] - P[i]) / (V[i + 1] - V[i]);
  return 100;
}

// Top-down, first match wins.
//
//   V_FAULT (hardware fix)  if any of: fuse flag set (R1004[25]: a flag, not proof of a blown fuse); critical over-charge {8,9,108,109};
//     dead exposed cell (<CELL_V_DEAD); bank-L imbalance or bank-to-bank (L vs H) spread
//     > DIFF_BAD; a broken-mask flag that SURVIVES a reset (rule 5 / F5 — the honest
//     limit; only true after a bench reset attempt, maskSurvivedReset).
//   V_REPAIRABLE (the point of the project) if none of the above AND: any lock flag of the
//     seven bytes is set on cells that are not a FAULT above (healthy, flat or straddling
//     CELL_V_MIN) and none of them is an over-voltage bit -> offer the R1012 reset (D83: the
//     characterised (model, bit) pairs rate it LIKELY, any other lock POSSIBLE); or, with no
//     lock flag at all, a uniform over-discharge (all cells in [DEAD,MIN), balanced).
//   V_SUSPECT if a live over-voltage lock bit is set (reset rated FUTILE), so a pack with a
//     lock flag set never reads HEALTHY; or, on an unlocked pack, the two banks sit more than
//     DIFF_BANK_CHECK a cell apart (D85) — soft "investigate", no reset offered.
//   V_HEALTHY otherwise; the reason says "see log" when SUSPECT-class codes are logged (D85).
//
// Error-code binding (§6): the R1003 codes are classified by errclass.* into our own
// families; only FAULT-class codes (over-charge/over-voltage, internal short) force a
// FAULT. SUSPECT-class codes are history (D85, amends D28): the log never empties, so a
// repaired pack would read CHECK forever; they only change the HEALTHY reason line.
// The LIVE measurement stays authoritative — REPAIRABLE is driven by the mask/voltages,
// not the log. Logic tied out on 18 cases, all pass. Rule 5 (F5) keys on b.maskSurvivedReset, the honest-limit seam
// the reset module sets on the bench; false at S0, so a set mask stays a candidate.
bool mvBankGapCheck(const MVBatteryData &b) {
  if (b.is18V || b.cellCountL <= 0) return false;
  float avgL = b.bankLV / b.cellCountL, avgH = b.bankHV / 5.0f;   // bank H is a 5S total
  return fabsf(avgL - avgH) > DIFF_BANK_CHECK;
}

Verdict computeVerdict(const MVBatteryData &b) {
  if (!b.valid) return V_UNKNOWN;

  // --- V_FAULT ---
  if (b.fuseBlown) return V_FAULT;                        // R1004[25] > 0
  if (b.criticalOverCharge) return V_FAULT;              // over-charge/over-voltage code (§6)
  for (int i = 0; i < b.cellCountL; i++)
    if (b.cellL[i] < CELL_V_DEAD) return V_FAULT;         // dead exposed cell (0 mV qualifies)
  if (b.cellSpreadL > DIFF_BAD) return V_FAULT;           // imbalance within bank L
  // Bank-to-bank imbalance (per-cell average L vs H); bank H is total-only.
  if (!b.is18V && b.cellCountL > 0) {
    float avgL = b.bankLV / b.cellCountL;
    float avgH = b.bankHV / 5.0f;                         // bank H is a 5S string
    if (fabsf(avgL - avgH) > DIFF_BAD) return V_FAULT;
  }
  // Non-recoverable error-log code the measurement can't see, or a safety-critical one
  // (§6): internal short here — over-charge/over-voltage already returned above via
  // criticalOverCharge. A logged over-charge relaxes out of the voltages, so the code is
  // the only tell.
  if (b.codeFault) return V_FAULT;
  // Rule 5 (F5): a broken-mask flag that RE-LOCKS after reset+power-cycle+re-read is a
  // real fault, not a clearable lockout. The
  // survives-a-reset test is bench-only (reset.cpp); until it runs maskSurvivedReset
  // is false and a set mask falls through to the REPAIRABLE candidate below. This is the
  // interface; the flag can only ever be set after a real reset attempt.
  const bool anyLock = mvAnyLock(b.lockFlags);
  if (anyLock && b.maskSurvivedReset) return V_FAULT;

  // --- V_REPAIRABLE (driven by the LIVE mask / measured voltages, not the code log) ---
  bool allOverDischarge = true;
  for (int i = 0; i < b.cellCountL; i++)
    if (!(b.cellL[i] >= CELL_V_DEAD && b.cellL[i] < CELL_V_MIN)) allOverDischarge = false;
  bool balanced = (b.cellSpreadL <= DIFF_BAD);
  // A live lock flag is set and nothing above is a hardware fault (no dead cell, no spread, no
  // fuse, no fault code, not re-locked after a run). D83: it is a reset candidate whatever the
  // bit, except a live over-voltage bit (a cell over-charged now: SUSPECT, reset FUTILE). The
  // characterised pairs only grade the offer (resetConfidence: LIKELY vs POSSIBLE); a pack that
  // re-locks after a full run turns FAULT above (rule 5), which is the honest limit. The cells may
  // sit on either side of CELL_V_MIN: a locked, slightly over-discharged pack straddling it is the
  // target pack of the project (review 2026-11-12 #2).
  // CHARGE<->UNLOCK DEADLOCK: a locked flat pack cannot charge until unlocked, so the action is
  // unlock, not recharge (verdictAction); it may need current-limited external pre-charge while
  // flat. Detecting "locked + below charge-enable V" and that threshold is bench-gated.
  if (anyLock)
    return (balanced && !mvLockOverVolt(b.lockFlags)) ? V_REPAIRABLE : V_SUSPECT;
  // Recoverable over-discharge, no lock flag: recharge.
  if (allOverDischarge && balanced) return V_REPAIRABLE;

  // --- V_SUSPECT (D85): unlocked, but the banks measure apart now. A logged SUSPECT-class
  // code alone no longer lands here: it is history, the HEALTHY reason notes it. ---
  if (mvBankGapCheck(b)) return V_SUSPECT;

  // --- V_HEALTHY ---
  return V_HEALTHY;
}

const char* verdictText(Verdict v) {
  switch (v) {
    case V_HEALTHY:    return tr(S_HEALTHY);
    case V_REPAIRABLE: return tr(S_UNLOCK);
    case V_SUSPECT:    return tr(S_SUSPECT);
    case V_FAULT:      return tr(S_HARDWARE_FIX);
    default:           return tr(S_NO_PACK);
  }
}

// Traffic light by severity: FAULT red > SUSPECT orange > REPAIRABLE yellow > HEALTHY green.
uint16_t verdictColor(Verdict v) {
  switch (v) {
    case V_HEALTHY:    return COL_GREEN;
    case V_REPAIRABLE: return COL_YELLOW;
    case V_SUSPECT:    return COL_ORANGE;
    case V_FAULT:      return COL_RED;
    default:           return COL_MUTED;
  }
}

StrId verdictReason(const MVBatteryData &b, Verdict v) {
  if (v == V_FAULT) {
    // Mirror computeVerdict()'s top-down order so the reason names the FIRST match.
    if (b.fuseBlown) return S_FAULT_FUSE;
    if (b.criticalOverCharge) return S_FAULT_OVERCHG;    // over-charge / over-voltage (non-recoverable)
    for (int i = 0; i < b.cellCountL; i++) if (b.cellL[i] < CELL_V_DEAD) return S_FAULT_DEAD;
    if (b.cellSpreadL > DIFF_BAD) return S_FAULT_IMB;    // intra-bank-L spread
    // Bank-to-bank (L vs H) imbalance is also an imbalance fault, not a "hard lock".
    if (!b.is18V && b.cellCountL > 0) {
      float avgL = b.bankLV / b.cellCountL, avgH = b.bankHV / 5.0f;
      if (fabsf(avgL - avgH) > DIFF_BAD) return S_FAULT_IMB;
    }
    if (b.codeFault) {
      switch ((MvErrFamily)b.faultFam) {
        case MVF_SHORT:       return S_FAULT_SHORT;
        case MVF_TEMP_SENSOR: return S_FAULT_SENSOR;
        default:              return S_FAULT_CODE;
      }
    }
    if (mvAnyLock(b.lockFlags) && b.maskSurvivedReset) return S_FAULT_RELOCK;  // F5: re-locked after reset
    return S_FAULT_LOCK;
  }
  if (v == V_REPAIRABLE) {
    if (!mvAnyLock(b.lockFlags)) return S_REPAIR_OD;
    // An uncharacterised lock names the latch that holds it (D83); a characterised one keeps the
    // generic "lockout flag" line.
    MvLockClass lc = mvLockReasonClass(b.modelId, b.lockFlags);
    return lc != LC_NONE ? mvLockClassStr(lc) : S_REPAIR_LOCK;
  }
  if (v == V_SUSPECT) {
    // A LIVE lock flag outranks the error log: name the flag that holds the pack, not the first
    // logged code (a pack locked by an uncharacterised flag with old unbalance codes in its log
    // used to read "Unbalance logged" while every live cell and bank measured balanced).
    MvLockClass lc = mvLockReasonClass(b.modelId, b.lockFlags);   // the bit that holds it, by class
    if (lc != LC_NONE) return mvLockClassStr(lc);
    if (mvBankGapCheck(b)) return S_SUSPECT_BANKGAP;               // D85: the live bank gap
    switch ((MvErrFamily)b.suspectFam) {
      case MVF_HIGH_TEMP:   return S_SUSPECT_TEMP;
      case MVF_OVERCURRENT: return S_SUSPECT_CURRENT;
      case MVF_UNBALANCE:   return S_SUSPECT_UNBAL;
      default:              return S_SUSPECT_CHECK;   // over-charge-1 / cell-abnormal / detect / broken-flag
    }
  }
  return b.codeSuspect ? S_NO_FAULT_HIST : S_NO_FAULT;    // D85: past events stay on the Faults page
}

// ACTION — what to DO. Mirrors computeVerdict()'s order so it names the fix for the FIRST
// matching cause. The advisor split: a broken temp sensor is a REPAIRABLE hardware fault
// (name the geste), over-charge / internal short / a re-locked pack are likely scrap.
StrId verdictAction(const MVBatteryData &b, Verdict v) {
  switch (v) {
    case V_HEALTHY:    return S_ACT_USE;
    case V_REPAIRABLE: return mvAnyLock(b.lockFlags) ? S_ACT_UNLOCK : S_ACT_RECHARGE;
    case V_SUSPECT:
      // A lock held only by over-discharge bits wants a charge first; anything else, investigate.
      return mvLockOnlyOverDischarge(b.modelId, b.lockFlags) ? S_ACT_RECHARGE : S_ACT_INVESTIGATE;
    case V_FAULT:      break;
    default:           return S_ACT_INVESTIGATE;   // V_UNKNOWN (no pack)
  }
  if (b.fuseBlown) return S_ACT_CHECK_FUSE;                     // a flag, not proof of a blown fuse: re-read first
  if (b.criticalOverCharge) return S_ACT_SCRAP;                 // over-charge / over-voltage
  for (int i = 0; i < b.cellCountL; i++) if (b.cellL[i] < CELL_V_DEAD) return S_ACT_REPLACE_CELL;
  if (b.cellSpreadL > DIFF_BAD) return S_ACT_REBALANCE;
  if (!b.is18V && b.cellCountL > 0) {
    float avgL = b.bankLV / b.cellCountL, avgH = b.bankHV / 5.0f;
    if (fabsf(avgL - avgH) > DIFF_BAD) return S_ACT_REBALANCE;
  }
  if (b.codeFault) return (b.faultFam == MVF_TEMP_SENSOR) ? S_ACT_REPAIR_SENSOR : S_ACT_SCRAP;
  if (mvRelockHiddenBank(b, v)) return S_ACT_MEASURE_H;         // #91: 36 V, re-locked, visible cells fine
  return S_ACT_SCRAP;                                           // F5 re-locked / hard lock
}

// The re-lock is the FIRST cause verdictReason() names (so no dead cell, spread, bank-to-bank gap,
// fuse flag or fault code was found first), and the pack has a hidden bank (36 V).
// Only when no set bit is over-voltage, temperature or current class: a low cell does not explain
// those, and a live over-voltage bit says a cell is high, not low.
bool mvRelockHiddenBank(const MVBatteryData &b, Verdict v) {
  if (v != V_FAULT || b.is18V || verdictReason(b, v) != S_FAULT_RELOCK) return false;
  for (int i = 0; i < 7; i++)
    for (int bit = 0; bit < 8; bit++) {
      if (!((b.lockFlags[i] >> bit) & 1)) continue;
      MvLockClass c = mvLockBitClass(i, bit);
      if (c == LC_OVERVOLT || c == LC_THERMAL || c == LC_CURRENT) return false;
    }
  return true;
}
