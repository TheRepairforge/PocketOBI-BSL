#pragma once
// Korean tool-category labels (DECISIONS.md D30/D58), one per category row of
// toolcat.cpp's TOOL_CATEGORY_NAME, same order (a static_assert in toolcat.cpp checks the
// count). Included by toolcat.cpp ONLY (its own table, not STRTAB_KO: categories are not
// StrIds), compiled only when ENABLE_KO=1. Same status as strings_ko.h: best-effort,
// NOT reviewed by a native speaker. Short on purpose: the Usage hero column is ~100 px at
// 13 px per syllable. Glyphs come from PocketOBI/tools/gen_cjk_glyphs.py --tree PocketOBI-BSL --lang ko
// (it reads this table too).
#include "cjk_config.h"

#if ENABLE_KO
static const char* const TOOLCAT_KO[] = {
  "?",
  "파쇄 해머",              // Demo Hammer
  "드라이버",               // Screwdriver
  "그라인더",               // Grinder
  "로터리 해머",             // Rotary Hammer
  "임팩트 렌치",             // Impact Wrench
  "컷소",                 // Recip Saw
  "원형톱",                // Circular Saw
  "기타",                 // Other
  "임팩트",                // Impact Driver
  "드릴 드라이버",            // Driver Drill
  "샌더?",                // Sander/Pol?
  "타카",                 // Nailer
  "해머 드릴",              // Hmr Drv Drill
  "금속 커터",              // Metal Cutter
  "직소",                 // Jigsaw
  "전단기?",               // Shear?
  "철근 커터",              // Rebar Cutter
  "진동기",                // Vibrator
  "드라이버?",              // Screwdriver?
  "밴드쏘",                // Band Saw
  "믹서",                 // Mixer
  "청소기",                // Vacuum
  "드릴",                 // Drill
  "컴프레서",               // Compressor
  "기타(TONE)",           // Other (TONE)
  "절단기",                // Cutoff Saw
  "예초기",                // Brush Cutter
  "루터",                 // Router
  "폴리셔",                // Polisher
  "블로워",                // Blower
  "플런지쏘",               // Plunge Saw
  "드릴?",                // Driver Drill?
  "작업등",                // Work Light
  "샌더",                 // Sander
  "금속 전단기",             // Metal Shear
  "니블러",                // Nibbler
  "샌더/연삭?",             // Sander/Grn?
  "정원 장비",              // Garden Equip
};
#endif // ENABLE_KO
