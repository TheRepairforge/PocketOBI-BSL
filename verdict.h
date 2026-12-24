// SPDX-License-Identifier: PolyForm-Noncommercial-1.0.0
// Copyright (c) 2026 TheRepairForge
#pragma once
#include "pocketobi_bsl.h"

// The verdict engine — the SINGLE SOURCE OF TRUTH for MV (DECISIONS.md D21/D26/D28:
// a module of its own, never buried in the UI, mirrored into PackScope not re-guessed).
// Four states (HEALTHY / REPAIRABLE / SUSPECT / FAULT); rules plus the error-code
// family binding.
Verdict computeVerdict(const MVBatteryData &b);
// D85: bank L vs bank H (per-cell average) more than DIFF_BANK_CHECK apart on a 36 V pack.
bool mvBankGapCheck(const MVBatteryData &b);

// ---- The seven-byte lock fingerprint: [0..5] = R1004[17..22], [6] = R1016[69] ----
// Fill [0..5] from an R1004 field array (out[k] = R1004[k+1], so R1004[17..22] = f[16..21]),
// R1004[18] b0 masked out on the non-B families (set on unlocked packs too); [6] is zeroed, the
// R1016 read fills it through mvLockByte(). decode.cpp and reset.cpp both call this, so the verdict
// and the write path judge the same bits.
uint8_t mvLockByte(long v);   // missing/negative -> 0, above a byte -> 0xFF
void mvLockFlagsFrom(const long *f, int nf, uint8_t modelId, uint8_t out[7]);
bool mvAnyLock(const uint8_t fl[7]);
// Recompute brokenMask, lockOther, lockedFw and the maker line from b.lockFlags.
void mvRefreshLockDerived(MVBatteryData &b);
// True iff some uncharacterised bit is set and all of them are over-discharge class.
bool mvLockOnlyOverDischarge(uint8_t modelId, const uint8_t fl[7]);

// What a lock bit is about (our own labels; LC_OTHER = trigger not pinned).
enum MvLockClass : uint8_t { LC_NONE, LC_OVERVOLT, LC_CELL, LC_IMBALANCE, LC_OVERDISCH, LC_CHARGE,
                             LC_CURRENT, LC_THERMAL, LC_OTHER };
MvLockClass mvLockBitClass(int idx, int bit);
StrId       mvLockClassStr(MvLockClass c);
// The most severe class among the set bits that are not bench-characterised (LC_NONE if none).
MvLockClass mvLockReasonClass(uint8_t modelId, const uint8_t fl[7]);
// The most severe class among the six lock bytes of the R1016 fault snapshot (the "first trip"
// line; R1004[18] b0 ignored off the B family, as live). LC_NONE if none. Display only.
MvLockClass mvTripClass(uint8_t modelId, const uint8_t fl[6]);

// True iff a live over-voltage bit is set (a cell over-charged now): the one lock class the reset
// is never offered on, on any path (D83).
bool mvLockOverVolt(const uint8_t fl[7]);

// The bench-characterised clearable (model, byte, bit) pairs (D26 amendment A3). Since D83 they
// only grade the offer: every set bit characterised -> reset rated LIKELY; any other non-fault lock
// is still offered, rated POSSIBLE ("may clear, may re-lock").
bool mvBitCharacterised(uint8_t modelId, int idx, int bit);
// True iff at least one bit is set and EVERY set bit is a characterised pair for the model.
bool mvLockCharacterised(uint8_t modelId, const uint8_t fl[7]);

// The pack's own lock (its fault LEDs) and the maker's "broken" mask, by model family. Display only.
bool mvPackLocked(uint8_t modelId, const uint8_t fl[7]);
bool mvMakerBroken(uint8_t modelId, const uint8_t fl[7], bool *known);

// 18 V line (BSL18xxM, one 5S bank) and the state-of-charge estimate from a 5S bank voltage.
bool  mvIs18VModel(uint8_t modelId);
float mvSocPct(float bankV);

// Display label (translated, D3) and traffic-light colour for a verdict.
const char* verdictText(Verdict v);
uint16_t    verdictColor(Verdict v);

// One-line reason for the Faults page (returns a StrId so it stays translated). Names
// WHAT is wrong.
StrId verdictReason(const MVBatteryData &b, Verdict v);

// One-line ACTION — names what to DO / the fix (advisor model): unlock, recharge,
// investigate, repair sensor, replace cell, rebalance, re-read a fuse flag, measure bank H, or likely-scrap.
// Distinguishes a REPAIRABLE hardware fault (a broken sensor is fixable) from an
// unrecoverable one (over-charge, internal short). Returns a StrId (translated).
StrId verdictAction(const MVBatteryData &b, Verdict v);

// #91: a 36 V pack whose lock survived a full reset run (rule 5, kept for the session, D84) while
// every reported cell and both bank totals passed: bank H reports a total only, so one low cell
// there can hold the lock and stay invisible (bench 2026-11-30). The action then names
// the measure of bank H's cells, and the reset result says a bank H cell may be the cause. Not when a
// set bit is over-voltage, temperature or current class: a low cell does not explain those.
bool mvRelockHiddenBank(const MVBatteryData &b, Verdict v);
