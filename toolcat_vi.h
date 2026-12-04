#pragma once
// Vietnamese tool-category labels (DECISIONS.md D30, D50, D60, D58), one per category row of
// toolcat.cpp's TOOL_CATEGORY_NAME, same order (a static_assert in toolcat.cpp checks the
// count). Included by toolcat.cpp ONLY (its own table, not STRTAB_VI: categories are not
// StrIds), compiled only when ENABLE_VI=1. ALL OURS, PROVISIONAL: PocketOBI has no tool
// categories, so there is no native wording to reuse; they need a native reviewer.
// UTF-8 with diacritics (narrow text path, provisional), 15 characters max like the FR/DE/ES columns
// (the Usage hero column; an accented letter is one character wide but 2 or 3 bytes).
#include "cjk_config.h"

#if ENABLE_VI
static const char* const TOOLCAT_VI[] = {
  "?",                    // ?
  "Búa đập",              // Demo Hammer
  "Máy vít",              // Screwdriver
  "Máy mài",              // Grinder
  "Búa khoan",            // Rotary Hammer
  "Siết bu lông",         // Impact Wrench
  "Cưa kiếm",             // Recip Saw
  "Cưa đĩa",              // Circular Saw
  "Khác",                 // Other
  "Vít động lực",         // Impact Driver
  "Khoan vít",            // Driver Drill
  "Chà nhám/Bóng?",       // Sander/Pol?
  "Súng bắn đinh",        // Nailer
  "Khoan búa",            // Hmr Drv Drill
  "Cắt kim loại",         // Metal Cutter
  "Cưa lọng",             // Jigsaw
  "Máy cắt?",             // Shear?
  "Cắt sắt",              // Rebar Cutter
  "Đầm dùi",              // Vibrator
  "Máy vít?",             // Screwdriver?
  "Cưa vòng",             // Band Saw
  "Máy trộn",             // Mixer
  "Máy hút bụi",          // Vacuum
  "Khoan",                // Drill
  "Máy nén khí",          // Compressor
  "Khác (TONE)",          // Other (TONE)
  "Máy cắt",              // Cutoff Saw
  "Máy cắt cỏ",           // Brush Cutter
  "Máy phay",             // Router
  "Máy đánh bóng",        // Polisher
  "Máy thổi",             // Blower
  "Cưa đĩa ray",          // Plunge Saw
  "Khoan vít?",           // Driver Drill?
  "Đèn làm việc",         // Work Light
  "Máy chà nhám",         // Sander
  "Kéo cắt tôn",          // Metal Shear
  "Máy cắt tôn",          // Nibbler
  "Chà nhám/Mài?",        // Sander/Grn?
  "Dụng cụ vườn",         // Garden Equip
};
#endif // ENABLE_VI
