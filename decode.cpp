// SPDX-License-Identifier: PolyForm-Noncommercial-1.0.0
// Copyright (c) 2026 TheRepairForge
// PocketOBI-BSL — HiKOKI MV decode: raw registers -> engineering values (two-bank model).
#include "pocketobi_bsl.h"
#include "protocol.h"
#include "errclass.h"
#include "decode.h"
#include "verdict.h"   // lock fingerprint, model family, SOC
#include "reset.h"

// Bridge-contract data reported to the Desk (opcode 0x02). gammeId is fixed for the
// line; cellCount is set per pack in readAllData() (10 for a 36 V dual-bank pack,
// 5 for the 18 V line).
uint8_t gammeId   = GAMME_MV;
uint8_t cellCount = 10;

// Model id -> public product name (D26 amendment 2026-11-22: every known id, benched or not; the
// names are product facts). Bench-read so far: 2 (BSL36A18, several packs), 3 (BSL36B18) and
// 13 (BSL1820M, 18 V). Ids 1, 4, 5 and 12 are not batteries; an id not listed shows "MV pack".
void modelName(uint8_t id, char *out, size_t n) {
  const char *name;
  switch (id) {
    case 2:  name = "BSL36A18";    break;
    case 3:  name = "BSL36B18";    break;
    case 6:  name = "BSL1215";     break;
    case 7:  name = "BSL1240M";    break;
    case 8:  name = "BSL1225M";    break;
    case 9:  name = "BSL36C18";    break;
    case 10: name = "BSL36A18B";   break;
    case 11: name = "BSL36B18B";   break;
    case 13: name = "BSL1820M";    break;
    case 14: name = "BSL1830M";    break;
    case 15: name = "BSL1840M";    break;
    case 16: name = "BSL1850MA";   break;
    case 17: case 25: name = "BSL36A18X";  break;
    case 18: case 27: name = "BSL36B18X";  break;
    case 19: case 26: name = "BSL36A18BX"; break;
    case 20: case 28: name = "BSL36B18BX"; break;
    case 21: name = "BSL1220M";    break;
    case 22: name = "BSL3640MVT";  break;
    case 23: name = "BSL3640MVBT"; break;
    case 24: name = "BSL1240MT";   break;
    default: name = "MV pack";     break;
  }
  strncpy(out, name, n - 1);
  out[n - 1] = '\0';
}

// nd(): the frame's field index. mvReadRegister fills out[k] = field k directly, so
// nd(k) is just out[k] with a bounds guard (-1 if absent).
static long nd(const long *f, int nf, int k) {
  return (k >= 0 && k < nf) ? f[k] : -1;
}

// Fields R1004 must carry to be decoded: out[0..24] (fuse = out[24] = R1004[25]).
// Mirrored by PackScope's decode.py (R1004_MIN_FIELDS).
static const int MV_R1004_MIN_FIELDS = 25;
// Fields R1003 must carry: out[0..17], up to the last error-code slot (numData[18]).
// Mirrored by PackScope's decode.py (R1003_MIN_FIELDS).
static const int MV_R1003_MIN_FIELDS = 18;

uint8_t mvLastRead = MR_OK;

// The last pack seen answering R1016 this session (identity as R1001 gives it): a later miss on that
// pack is a failed read, never "R1016[69] clear" (#94 B1). One slot, as the survived-pack memory.
static bool    seen1016Set = false;
static uint8_t seen1016Model = 0;
static char    seen1016Serial[16] = {0};

void mvNote1016Seen(uint8_t model, const char *serial) {
  seen1016Set = true;
  seen1016Model = model;
  strncpy(seen1016Serial, serial, sizeof(seen1016Serial) - 1);
  seen1016Serial[sizeof(seen1016Serial) - 1] = 0;
}

bool readAllData() {
  bat = MVBatteryData();          // reset
  bat.canned = mvIsCanned();

  mvLastRead = MR_OK;              // a failed wake is mvLastWake's to explain
  if (!mvWake()) return false;

  long f[80];
  int  nf;

  // --- R1001: identity (model id, mfg date best-effort) ---
  // Field-index convention: out[k] = the k-th data field = numData[k+1] (verified on
  // bankL/cells/chargeCount). R1001[3], the model ID, is numData[3] = out[2];
  // its [9,10,11] mfg date is out[8,9,10]. (Earlier code read [3]/[9..11] directly — an
  // off-by-one that picked up the sw version as the model id; fixed at S1 "identity".)
  nf = mvReadRegister(1001, f, 80);
  if (nf > 2) {
    bat.modelId = (uint8_t)nd(f, nf, 2);
    modelName(bat.modelId, bat.model, sizeof(bat.model));
    bat.swVersion = (uint8_t)nd(f, nf, 3);   // R1001[4] = out[3], same field-index convention
    // Date fields (R1001[9,10,11] = out[8,9,10]); decode not yet pinned
    // Kept best-effort for display only.
    bat.mfgY = (uint8_t)nd(f, nf, 8);
    bat.mfgM = (uint8_t)nd(f, nf, 9);
    bat.mfgD = (uint8_t)nd(f, nf, 10);
    // Serial: R1001[9..14] = mfg date (3 fields) + 3 more 2-digit fields, all
    // concatenated -- out[11,12,13].
    if (nf > 13) {
      snprintf(bat.serial, sizeof(bat.serial), "%02u%02u%02u%02u%02u%02u",
                bat.mfgY, bat.mfgM, bat.mfgD,
                (unsigned)nd(f, nf, 11), (unsigned)nd(f, nf, 12), (unsigned)nd(f, nf, 13));
    }
  } else {
    // No model id = no reading (L31). The id picks the lock masks (R1004[18] b0 is a lock only on
    // the B family), the 18 V vs 36 V layout (pack voltage, cell count) and the LIKELY rating; a
    // guessed id 0 turned a B-family pack locked on [18] b0 HEALTHY and doubled an 18 V pack.
    mvLastRead = MR_PARTIAL;
    return false;
  }
  // 18 V line = the BSL18xx models (ids 13..16). Bench 2026-10-23 and 2026-11-22 (BSL1820M, id 13):
  // one 5S bank, reported in BOTH bank fields (bankL == bankH to the mV), every register's first
  // field 204 instead of 200. The 12 V BSL12xx ids are not handled here: none read yet.
  bat.is18V = mvIs18VModel(bat.modelId);

  // --- R1004: live state (banks, cells, temps, flags, fuse) ---
  nf = mvReadRegister(1004, f, 80);
  // A usable live frame must carry EVERY field decoded below, up to the fuse at [24]
  // (R1004[25]). A truncated frame used to pass a looser nf >= 11 test, and a missing
  // field 19 then read as -1 -> brokenMask 0xFF -> a fake lockout. Too short = not read.
  if (nf < MV_R1004_MIN_FIELDS) { mvLastRead = MR_PARTIAL; return false; }
  bat.bankLV = nd(f, nf, 4)  / 1000.0f;                 // R1004[5] (field index 4)
  for (int i = 0; i < 5; i++) bat.cellL[i] = nd(f, nf, 5 + i) / 1000.0f;  // [6..10]
  bat.cellCountL = 5;
  bat.bankHV = nd(f, nf, 10) / 1000.0f;                 // R1004[11]

  // Current: R1004[3] sign (1 = negative = discharge), R1004[4] magnitude (out[2], out[3]).
  bat.currentRaw = (nd(f, nf, 2) ? -1 : 1) * nd(f, nf, 3);
  // Temperature: R1004[12,13] = sign, magnitude (out[11], out[12]). R1004[14,15] repeat the same
  // value (one temperature sent twice), so they are not read.
  bat.tempC = (nd(f, nf, 11) ? -1 : 1) * (float)nd(f, nf, 12);

  bat.ledCode = (uint8_t)nd(f, nf, 15);                 // R1004[16] pack's own fault-LED pattern (read-only)
  mvLockFlagsFrom(f, nf, bat.modelId, bat.lockFlags);   // R1004[17..22] -> lockFlags[0..5] (verdict.cpp)
  long fuse = nd(f, nf, 24);                            // R1004[25]
  bat.fuseBlown = (fuse > 0);

  // Pack voltage: 18 V = bankH; 36 V = bankL + bankH.
  bat.packV = bat.is18V ? bat.bankHV : (bat.bankLV + bat.bankHV);
  cellCount = bat.is18V ? 5 : 10;

  // Imbalance across the EXPOSED bank-L cells (a 0 V dead cell widens the spread).
  float mn = 99, mx = -99;
  for (int i = 0; i < 5; i++) { if (bat.cellL[i] < mn) mn = bat.cellL[i]; if (bat.cellL[i] > mx) mx = bat.cellL[i]; }
  bat.cellSpreadL = mx - mn;

  // State-of-charge ESTIMATE from the 5S bank voltage (36 V: the mean of the two banks).
  bat.socPct = mvSocPct(bat.is18V ? bat.bankHV : (bat.bankLV + bat.bankHV) / 2.0f);

  // --- R1010: usage / counters (charge count + per-tool usage + work-time) ---
  nf = mvReadRegister(1010, f, 80);
  if (nf > 2) {
    bat.chargeCount = (uint16_t)nd(f, nf, 2);            // R1010[3]
    // Per-tool usage: IDs at R1010[16..25] (out[15..24]),
    // counts at [26..35] (out[25..34]). RAW facts only — a tool id is an index into the
    // vendor tool table (NOT shipped, D26); names resolve in
    // PackScope. Pair each nonzero id with its count; zero-id slots are skipped.
    bat.toolUsageCount = 0;
    for (int i = 0; i < 10; i++) {
      long id = nd(f, nf, 15 + i);
      if (id <= 0) continue;
      bat.toolId[bat.toolUsageCount]    = (uint16_t)id;
      bat.toolCount[bat.toolUsageCount] = (uint16_t)nd(f, nf, 25 + i);
      bat.toolUsageCount++;
    }
    // Work-time totals: four (h,m,s) triplets — a structural register-map fact
    // Stored as whole seconds. R1010[4,5,6]
    // wake time; [7,8,9] 36V work time; [10,11,12] 18V brushless; [13,14,15] 18V brush.
    if (nf > 14) {
      bat.wakeTimeS   = (uint32_t)nd(f, nf, 3) * 3600 + nd(f, nf, 4) * 60 + nd(f, nf, 5);
      bat.workTime36S = (uint32_t)nd(f, nf, 6) * 3600 + nd(f, nf, 7) * 60 + nd(f, nf, 8);
      bat.workTime18BrushlessS = (uint32_t)nd(f, nf, 9) * 3600 + nd(f, nf, 10) * 60 + nd(f, nf, 11);
      bat.workTime18BrushS     = (uint32_t)nd(f, nf, 12) * 3600 + nd(f, nf, 13) * 60 + nd(f, nf, 14);
    }
  }

  // --- R1003: error log — recent codes classified into our own families (§6) ---
  // Layout: 6 recent-error flags at numData[3..8] (they mirror
  // R1004[17..22]; the verdict keys on the LIVE R1004 mask, not this log, so we do
  // not re-read them here); 10 (code, data) PARALLEL arrays — codes numData[9..18],
  // data numData[19..28]. We scan ONLY the code slots [9..18] (= out[8..17]): a data
  // field can legitimately hold the value 8/9 (bench: numData[26]=8 is a code's data,
  // not a code), so scanning wider would false-trip the classifier.
  // Each code is an index into the pack's 255-entry error table; mvErrFamily() maps it to OUR
  // family by range (errclass.*), and the class decides its verdict contribution:
  //   FAULT   -> codeFault (+ criticalOverCharge for over-charge/over-voltage);
  //   SUSPECT -> codeSuspect (history only since D85: HEALTHY "see log", no tier change);
  //   INFO    -> display only (recoverable/benign history, no tier change).
  // The error log feeds the verdict (a logged over-charge or internal short is FAULT): without it
  // a pack could read HEALTHY or REPAIRABLE on a partial read. No log, no reading (L31). The frame
  // must carry every code slot scanned below (out[8..17]): a shorter one would read the missing
  // slots as empty and could drop an over-charge or short code.
  nf = mvReadRegister(1003, f, 80);
  if (nf < MV_R1003_MIN_FIELDS) nf = mvReadRegister(1003, f, 80);   // one retry: a bus glitch is common (L29)
  if (nf < MV_R1003_MIN_FIELDS) { mvLastRead = MR_PARTIAL; return false; }
  {
    bat.errorCodeCount = 0;
    for (int i = 0; i < 10; i++) {
      long code = nd(f, nf, 8 + i);                     // numData[9+i]
      if (code <= 0) continue;                          // empty slot
      MvErrFamily fam = mvErrFamily((int)code);
      if (bat.errorCodeCount < 10) {
        bat.errorCode[bat.errorCodeCount] = (uint16_t)code;
        bat.errorFam[bat.errorCodeCount]  = (uint8_t)fam;
        bat.errorCodeCount++;
      }
      switch (mvErrClass(fam)) {
        case MVC_FAULT:
          bat.codeFault = true;
          if (bat.faultFam == MVF_NONE) bat.faultFam = (uint8_t)fam;
          if (mvErrNonResettable(fam)) bat.criticalOverCharge = true;
          break;
        case MVC_SUSPECT:
          bat.codeSuspect = true;
          if (bat.suspectFam == MVF_NONE) bat.suspectFam = (uint8_t)fam;
          break;
        default: break;                                 // MVC_INFO: raw code kept for display
      }
    }
  }

  // --- R1009: cumulative error counters (lifetime history) ---
  // R1009 is NOT a verdict input — only the R1003 recent codes feed SUSPECT (§6) — this
  // stays purely a display enrichment. `hasErrorHistory` (any nonzero counter) is the
  // original table-free signal, kept for the Faults page's one-line summary.
  //
  // A grouped breakdown: the per-counter TYPE at each index (idx3=Over
  // Charge, idx4=Charging Cell High Temp, etc.) is a STRUCTURAL register-map fact —
  // the same kind of fact
  // R1004's fields already ship as (voltage/temp/flags) — grouped here into OUR OWN six
  // categories (the errclass method: derive a fact, ship our own label,
  // D28), never vendor text.
  //
  // Cross-checked against our own bench reads:
  //   (a) R1009 is BYTE-IDENTICAL before a reset, after it, and after a full charge
  //       (chargeCount 60->61): a lifetime counter correctly
  //       unmoved by a reset or a normal charge that triggered none of these fault types
  //       — exactly what the grouping predicts if it's right;
  //   (b) the CC@DetectedUnbalanceVoltage stamp (idx40-42) reads 60,60,60, matching the
  //       pack's own R1010 chargeCount=60 at the same read — the "at charge-count N" stamp
  //       semantics check out;
  //   (c) the false-positive pack's histOverDischargeCount=93 (large) matches its diagnosed
  //       OVER-DISCHARGE lockout; the dead-cell pack's (REAL fault) OverDischarge=192 and
  //       CellVoltageDetectionError=255 SATURATED — both packs' R1009 profile matches their
  //       independently-known R1003 error log AND their actual physical state.
  // This is triangulation (3 independent signals agree), not a live single-event trigger
  // test (no one has yet forced e.g. one fresh over-current event in isolation and watched
  // one counter move) — still not a verdict input, by DESIGN as much as by confidence: this
  // is life-history context, deliberately kept out of the instant-diagnosis path (Faults/verdict).
  // Debug/raw now labels it "cross-checked, not live-tested", not "unconfirmed".
  nf = mvReadRegister(1009, f, 80);
  if (nf > 2) {
    for (int i = 2; i < nf; i++) { if (f[i] != 0) { bat.hasErrorHistory = true; break; } }
  }
  if (nf > 29) {
    bat.histOverChargeCount = (uint16_t)nd(f, nf, 2);                                  // idx3
    bat.histOverDischargeCount = 0;
    for (int i = 6; i <= 10; i++) bat.histOverDischargeCount += (uint16_t)nd(f, nf, i); // idx7..11
    bat.histOverCurrentCount = (uint16_t)(nd(f, nf, 5) + nd(f, nf, 11) + nd(f, nf, 12)  // idx6,12,13
                                         + nd(f, nf, 13) + nd(f, nf, 14));              // ,14,15
    bat.histHighTempCount = (uint16_t)nd(f, nf, 3) + (uint16_t)nd(f, nf, 15);           // idx4,16
    for (int i = 16; i <= 19; i++) bat.histHighTempCount += (uint16_t)nd(f, nf, i);     // idx17..20
    bat.histUnbalanceCount = (uint16_t)(nd(f, nf, 4) + nd(f, nf, 20) + nd(f, nf, 26)    // idx5,21,27
                                       + nd(f, nf, 27) + nd(f, nf, 28) + nd(f, nf, 29)); // ,28,29,30
    bat.histDetectErrCount = 0;
    for (int i = 21; i <= 25; i++) bat.histDetectErrCount += (uint16_t)nd(f, nf, i);    // idx22..26
  }

  // --- R1016: the seventh lock byte (R1016[69] = out[68]) and the fault snapshot ---
  // Read last, as optional: not every pack answers R1016 (bench: the two sw-18 BSL36A18 did not),
  // and then the seventh byte stays 0 and no snapshot is shown (answered1016 = false, so the
  // reset knows not to expect it). R1016[3..24] (out[2..23]) is the pack's state at the first
  // qualifying logged event since the last re-arm: current sign and magnitude, bank L, its cells,
  // bank H, temperature, the six lock bytes, IO-detect and fuse (pocketobi_bsl.h). Display only.
  // A miss is not "byte 7 clear" (#94 B1; bench 2026-12-01: #3, which always answers R1016, missed
  // it once): read it again after a re-wake. Still missing on a pack that answered it earlier this
  // session (D84: session memory only), or a validated frame too short to hold R1016[69]: no
  // reading (L31). Still missing on a pack never seen answering it: a pack without R1016 (the
  // sw-18 BSL36A18), read with the seventh byte 0; the reset tries R1016 again before it writes and
  // before it believes a clear (reset.cpp rstReadState).
  // The retry costs a wake, R1001 and one more R1016 timeout (a few seconds) on a pack without R1016.
  nf = mvReadRegister(1016, f, 80);
  if (nf < 0) {
    mvLastRead = MR_PARTIAL;                            // it answered everything else: never "no response"
    if (!mvWake() && !mvWake()) return false;           // the burst can miss once: not worth the whole reading
    // The same pack still? One swapped here would lend its seventh lock byte to the first one, and
    // have it remembered as answering R1016. R1001 and R1016 under one wake, as rstReadState().
    char id[sizeof(bat.serial)] = {0};
    nf = mvReadRegister(1001, f, 80);
    if (nf > 13)
      snprintf(id, sizeof(id), "%02u%02u%02u%02u%02u%02u",
               (uint8_t)nd(f, nf, 8), (uint8_t)nd(f, nf, 9), (uint8_t)nd(f, nf, 10),
               (unsigned)nd(f, nf, 11), (unsigned)nd(f, nf, 12), (unsigned)nd(f, nf, 13));
    if (nf <= 2 || (uint8_t)nd(f, nf, 2) != bat.modelId || strcmp(id, bat.serial) != 0) return false;
    nf = mvReadRegister(1016, f, 80);
    mvLastRead = MR_OK;
  }
  const bool seen1016 = seen1016Set && bat.modelId == seen1016Model && strcmp(bat.serial, seen1016Serial) == 0;
  if ((nf >= 0 && nf <= 68) || (nf < 0 && seen1016)) { mvLastRead = MR_PARTIAL; return false; }
  if (nf > 68) {
    bat.answered1016 = true;
    bat.lockFlags[6] = mvLockByte(nd(f, nf, 68));
    mvNote1016Seen(bat.modelId, bat.serial);
  }
  if (nf > 23) {
    if (nd(f, nf, 4) > 0) {
      bat.storedValid = true;
      bat.storedCurrentRaw = (nd(f, nf, 2) ? -1 : 1) * nd(f, nf, 3);       // R1016[3,4]
      bat.storedBankLV = nd(f, nf, 4) / 1000.0f;                          // R1016[5]
      for (int i = 0; i < 5; i++) bat.storedCellL[i] = nd(f, nf, 5 + i) / 1000.0f;  // [6..10]
      bat.storedBankHV = nd(f, nf, 10) / 1000.0f;                         // R1016[11]
      bat.storedTempC = (nd(f, nf, 11) ? -1 : 1) * (float)nd(f, nf, 12);  // R1016[12,13]
    }
    for (int i = 0; i < 6; i++) {                                         // R1016[16..21], raw
      bat.tripFlags[i] = mvLockByte(nd(f, nf, 15 + i));
      if (bat.tripFlags[i]) bat.tripValid = true;
    }
    bat.tripIo[0] = mvLockByte(nd(f, nf, 21));                            // R1016[22,23]
    bat.tripIo[1] = mvLockByte(nd(f, nf, 22));
    bat.tripFuse = nd(f, nf, 23) > 0;                                     // R1016[24]
  }
  mvRefreshLockDerived(bat);                            // brokenMask, lockOther, pack lock, maker line

  // A pack whose lockout survived a reset run this session keeps its FAULT verdict across
  // re-reads (rule 5 / F5), instead of coming back REPAIRABLE and inviting another run.
  bat.maskSurvivedReset = resetSurvivedFor(bat);
  bat.valid = true;
  return true;
}

// Decode an Old-protocol frame.
// *** SPEC-ONLY / BENCH-PENDING *** — no Old pack has been read here
// (the button-less BSL1850 is not supported yet), so this is coded from the spec
// but NOT tied out and NOT called on a live path (S1 reads New only). Input `data[]` is
// the Old `data[index] = value` array (index-addressed, unlike the New field list), so
// here we read data[k] directly (NO -1 offset — the New numData[k+1]=out[k] convention
// does not apply to the Old index array).
bool decodeOldFrame(const long *data, int n, OldBatteryData &od) {
  od = OldBatteryData();
  auto d = [&](int i) -> long { return (i >= 0 && i < n) ? data[i] : 0; };

  // Model = BSL{voltage}{capacity}{note} from data[3] / data[8] / data[31].
  const char *volt = "?";
  switch (d(3)) { case 4: volt="14"; break; case 5: volt="18"; break;
                  case 6: volt="25"; break; case 10: volt="36"; break; }
  int cap = 0;   // capacity Ah x10
  switch (d(8)) { case 1: cap=13; break; case 2: cap=15; break; case 3: cap=20; break;
                  case 4: cap=25; break; case 5: cap=30; break; case 6: cap=40; break;
                  case 7: cap=50; break; case 8: cap=60; break; case 9: cap=26; break; }
  const char *note = "";
  switch (d(31)) { case 1: note="B"; break; case 2: note="C"; break; case 3: note="X"; break; }
  snprintf(od.model, sizeof(od.model), "BSL%s%d%s", volt, cap, note);

  // Serial = data[16..21], 2 digits each (12-digit). Valid only if the block is nonzero.
  long ssum = 0; for (int i = 16; i <= 21; i++) ssum += d(i);
  if (ssum != 0) {
    snprintf(od.serial, sizeof(od.serial), "%02ld%02ld%02ld%02ld%02ld%02ld",
             d(16), d(17), d(18), d(19), d(20), d(21));
    od.mfgY = (uint8_t)d(16); od.mfgM = (uint8_t)d(17); od.mfgD = (uint8_t)d(18);
  }

  // Lifetime counters = 256*data[2k] + data[2k+1].
  od.chargeCount   = (uint16_t)(256 * d(38) + d(39));
  od.overDischarge = (uint16_t)(256 * d(40) + d(41));
  od.overCharge    = (uint16_t)(256 * d(44) + d(45));

  od.valid = (volt[0] != '?');
  return od.valid;
}
