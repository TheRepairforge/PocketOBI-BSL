// SPDX-License-Identifier: PolyForm-Noncommercial-1.0.0
// Copyright (c) 2026 TheRepairForge
#pragma once
#include "pocketobi_bsl.h"

// PocketOBI-BSL — HiKOKI MV error-code classifier.
//
// Maps a raw R1003 error-log code (an index into HiKOKI's 255-entry error table) to
// OUR OWN family + verdict class, by numeric RANGE. This is a clean-room derivation
// (DECISIONS.md D26): no vendor string, table or name is shipped — only ranges we
// wrote and our own short labels.
//
// Design rule (measurement-first, honest-limit): only codes that are non-recoverable
// AND either invisible to our live measurement or safety-critical force a FAULT. Every
// uncertain code is SUSPECT (the tech investigates; the measured verdict — dead cell,
// spread, fuse — still forces FAULT on a real physical defect on its own). Recoverable
// history (over-discharge, partial charge) is INFO: it enriches the reason, no tier change.

enum MvErrFamily : uint8_t {
  MVF_NONE = 0,
  MVF_OVERCHARGE,     // Over Charge 2 + Protect Over Voltage      -> FAULT (non-resettable, likely scrap)
  MVF_SHORT,          // Intermittent Shorts                       -> FAULT (safety, scrap)
  MVF_TEMP_SENSOR,    // Cell_TH Disconnect/Short + TH Resistor    -> FAULT but REPAIRABLE (resolder NTC)
  MVF_OVERCHARGE1,    // Over Charge 1 (milder, not vendor-critical)-> SUSPECT
  MVF_OVERCURRENT,    // Over Current / Protect Over Current       -> SUSPECT
  MVF_HIGH_TEMP,      // Cell High Temp / Temp Unbalance / Protect -> SUSPECT (transient reading, re-read)
  MVF_UNBALANCE,      // Bank/Cell Voltage Unbalance / Too Bad Bal.-> SUSPECT (spread measures it)
  MVF_CELL_ABNORMAL,  // Abnormal Cell                             -> SUSPECT (dead-cell measures it)
  MVF_SYSTEM,         // OTHER detect errors (current/voltage/VIN) -> SUSPECT (often secondary/ambiguous)
  MVF_BROKEN_DETECT,  // Broken Detect                             -> SUSPECT (live mask + F5 govern)
  MVF_OVERDISCHARGE,  // Over Discharge 1-6 / Low-Volt / Extreme   -> INFO (mask/measurement drive REPAIRABLE)
  MVF_PARTIAL_CHG,    // Partial Bank Charge (Around Voltage)      -> INFO
};

enum MvErrClass : uint8_t { MVC_INFO = 0, MVC_SUSPECT, MVC_FAULT };

// Classify a raw error code -> our family (range map). 0/unpopulated -> MVF_NONE.
MvErrFamily mvErrFamily(int code);
// Family -> verdict class.
MvErrClass  mvErrClass(MvErrFamily f);
// True iff the family is an over-charge / over-voltage condition (not clearable by the
// 50/51 reset — the pre-reset WARNING rule; also always a FAULT family).
bool        mvErrNonResettable(MvErrFamily f);
// OUR OWN short English label for the Faults page (never a vendor table string).
const char* mvErrFamilyLabel(MvErrFamily f);
