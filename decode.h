// SPDX-License-Identifier: PolyForm-Noncommercial-1.0.0
// Copyright (c) 2026 TheRepairForge
#pragma once
#include "pocketobi_bsl.h"

// Read every needed register and decode into the two-bank model (
// §1). NEW, HiKOKI-specific. Fills the global `bat`; returns true on a usable decode.
bool readAllData();

// id -> model name, OUR OWN minimal table (no vendor table shipped, D26).
void modelName(uint8_t id, char *out, size_t n);

// Decode an Old-protocol frame into `od`. Input is the Old `data[index] = value` array
//. SPEC-ONLY / BENCH-PENDING:
// coded from the spec, NOT tied out (no Old capture exists) and NOT wired to a live read
// (S1 reads New only). Returns true if the frame carried a plausible identity.
bool decodeOldFrame(const long *data, int n, OldBatteryData &od);
