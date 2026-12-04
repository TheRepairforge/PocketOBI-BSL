#pragma once
// Traditional Chinese (Taiwan) tool-category labels (DECISIONS.md D30, D72), one per category row of
// toolcat.cpp's TOOL_CATEGORY_NAME, same order (a static_assert in toolcat.cpp checks the
// count). Included by toolcat.cpp ONLY (its own table, not STRTAB_ZH_TW: categories are not
// StrIds), compiled only when ENABLE_ZH_TW=1. ALL OURS, PROVISIONAL: PocketOBI has no tool
// categories, so there is no native wording to reuse; they need a native reviewer.
// Short on purpose: the Usage hero column is ~100 px at 17 px per character. Glyphs come from
// PocketOBI/tools/gen_cjk_glyphs.py --tree PocketOBI-BSL --lang zh_tw (it reads this table too).
#include "cjk_config.h"

#if ENABLE_ZH_TW
static const char* const TOOLCAT_ZH_TW[] = {
  "?",                    // ?
  "破碎錘",                  // Demo Hammer
  "起子機",                  // Screwdriver
  "砂輪機",                  // Grinder
  "電鎚",                   // Rotary Hammer
  "衝擊扳手",                 // Impact Wrench
  "往復鋸",                  // Recip Saw
  "圓鋸",                   // Circular Saw
  "其他",                   // Other
  "衝擊起子",                 // Impact Driver
  "電鑽起子",                 // Driver Drill
  "砂磨/拋光?",               // Sander/Pol?
  "釘槍",                   // Nailer
  "震動電鑽",                 // Hmr Drv Drill
  "金屬切斷機",                // Metal Cutter
  "線鋸機",                  // Jigsaw
  "剪切機?",                 // Shear?
  "鋼筋切斷機",                // Rebar Cutter
  "震動棒",                  // Vibrator
  "起子機?",                 // Screwdriver?
  "帶鋸",                   // Band Saw
  "攪拌機",                  // Mixer
  "吸塵器",                  // Vacuum
  "電鑽",                   // Drill
  "空壓機",                  // Compressor
  "其他(TONE)",             // Other (TONE)
  "切斷機",                  // Cutoff Saw
  "割草機",                  // Brush Cutter
  "修邊機",                  // Router
  "拋光機",                  // Polisher
  "吹葉機",                  // Blower
  "軌道鋸",                  // Plunge Saw
  "電鑽起子?",                // Driver Drill?
  "工作燈",                  // Work Light
  "砂磨機",                  // Sander
  "金屬剪",                  // Metal Shear
  "沖剪機",                  // Nibbler
  "砂磨/研磨?",               // Sander/Grn?
  "園藝工具",                 // Garden Equip
};
#endif // ENABLE_ZH_TW
