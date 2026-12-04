// SPDX-License-Identifier: PolyForm-Noncommercial-1.0.0
// Copyright (c) 2026 TheRepairForge
#pragma once
#include "pocketobi_bsl.h"

// Tool ID -> CATEGORY ONLY (DECISIONS.md D30): the tool ID and a category, never the vendor's
// exact model name/number, only a generic category word (Grinder, Nailer, Impact Wrench...). See D30 for
// the reasoning and the boundary (category, never the name).
const char* toolCategoryNameFor(uint16_t id);   // "?" if the id isn't in the table
