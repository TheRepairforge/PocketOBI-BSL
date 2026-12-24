// SPDX-License-Identifier: PolyForm-Noncommercial-1.0.0
// Copyright (c) 2026 TheRepairForge
#pragma once
#include "pocketobi_bsl.h"

// HiKOKI MV transport. NEW, HiKOKI-specific, NOT
// shared with Makita's OneWire. Two builds behind ONE interface (protocol.cpp,
// selected by MV_CANNED), so decode.cpp never changes:
//   MV_CANNED=0 (default): the S1 LIVE 3-wire complementary bit-bang, ported from
//     our own validated bench reader. Reads only (the R1012 reset
//     write is gated in reset.cpp).
//   MV_CANNED=1: a CANNED stub — mvReadRegister() returns a bench fixture so
//     decode/verdict/UI build and run packless (S0; build with -DMV_CANNED=1).

// Wake the pack's BMS and confirm a New-protocol answer. Live: the 0x80 wake burst
// (+ the LED-button caveat) then an R1010 probe; returns false
// if the pack is mute or answers the Old protocol. Canned: a no-op that returns true.
bool mvWake();

// What the last mvWake() found, for the comm-error screen (#77). Only a failed wake is classified;
// a successful one is MW_OK. MW_HELD_LOW = no answer, but something holds T low (a pack asleep that needs its LED
// button, a pack this tool cannot wake or read, a broken LS/V drive, or T shorted to GND);
// MW_MUTE = no answer and T not held low (no pack, an open T line, or a level the input cannot
// call low); MW_OLD = the pack answered the Old protocol, which this firmware does not read.
// Values are fixed: the screen simulator sets them by number.
enum MvWakeResult : uint8_t { MW_OK = 0, MW_MUTE = 1, MW_HELD_LOW = 2, MW_OLD = 3 };
extern uint8_t mvLastWake;

// Read one New-protocol register "R{reg}". Fills out[] with the numeric data fields
// (index convention: out[k] = the k-th field = numData[k+1]; out[0] = the leading tag).
// Returns the field count, or -1 if the register did not answer. Live: retries until
// a frame validates (checksum + "A{reg}" echo); if none does, returns -1 — an
// unvalidated frame is never handed out. Canned: copies the fixture.
int mvReadRegister(int reg, long *out, int maxN);

// True while running on the canned fixture (drives the on-screen "FIXTURE" chip so a
// bench read is never mistaken for a live pack). False in the MV_CANNED=0 live build.
bool mvIsCanned();
