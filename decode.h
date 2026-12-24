// SPDX-License-Identifier: PolyForm-Noncommercial-1.0.0
// Copyright (c) 2026 TheRepairForge
#pragma once
#include "pocketobi_bsl.h"
#include "protocol.h"   // mvLastWake (mvCommErrorClass below)

// Read every needed register and decode into the two-bank model (
// §1). NEW, HiKOKI-specific. Fills the global `bat`; returns true on a usable decode.
bool readAllData();

// Why the last readAllData() (or a reset run's read) gave no reading once the wake had succeeded,
// for the comm-error screen (#94 B1). Sits next to mvLastWake (protocol.h), which says why a WAKE
// failed: MR_PARTIAL = the pack answered the wake, then a register it must carry did not come back
// whole (R1001 / R1004 / R1003 missing or short, an R1016 that this pack answered earlier this
// session, or a validated R1016 frame too short to hold R1016[69]). Not "no response": it answered.
// Values are fixed: the screen simulator sets them by number.
enum MvReadResult : uint8_t { MR_OK = 0, MR_PARTIAL = 1 };
extern uint8_t mvLastRead;

// The comm-error screen's class, from mvLastRead and mvLastWake (display.cpp drawCommError), here so
// the host test checks the screen's own rule (#94 B-1). MR_PARTIAL first: it is set only after a
// wake that answered, in the same read, and the re-wake before the R1016 retry can fail after it
// (then mvLastWake says MUTE / HELD_LOW / OLD of a pack that answered everything else).
enum MvCommErrorClass : uint8_t { CE_PARTIAL = 0, CE_OLD = 1, CE_HELD_LOW = 2, CE_MUTE = 3 };
inline MvCommErrorClass mvCommErrorClass() {
  if (mvLastRead == MR_PARTIAL) return CE_PARTIAL;
  if (mvLastWake == MW_OLD) return CE_OLD;
  if (mvLastWake == MW_HELD_LOW) return CE_HELD_LOW;
  return CE_MUTE;
}

// Remember the pack (R1001 identity) as one that answers R1016, for this session: a later
// readAllData() that misses R1016 on it gives no reading. The reset calls it when R1016 first
// answers inside a run (#94 B1 review).
void mvNote1016Seen(uint8_t model, const char *serial);

// id -> model name, OUR OWN minimal table (no vendor table shipped, D26).
void modelName(uint8_t id, char *out, size_t n);

// Decode an Old-protocol frame into `od`. Input is the Old `data[index] = value` array
//. SPEC-ONLY / BENCH-PENDING:
// coded from the spec, NOT tied out (no Old capture exists) and NOT wired to a live read
// (S1 reads New only). Returns true if the frame carried a plausible identity.
bool decodeOldFrame(const long *data, int n, OldBatteryData &od);
