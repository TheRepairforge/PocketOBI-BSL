#pragma once
// Simplified Chinese tool-category labels (DECISIONS.md D30, D70), one per category row of
// toolcat.cpp's TOOL_CATEGORY_NAME, same order (a static_assert in toolcat.cpp checks the
// count). Included by toolcat.cpp ONLY (its own table, not STRTAB_ZH: categories are not
// StrIds), compiled only when ENABLE_ZH=1. ALL OURS, PROVISIONAL: PocketOBI has no tool
// categories, so there is no native wording to reuse; they need a native reviewer.
// Short on purpose: the Usage hero column is ~100 px at 17 px per character. Glyphs come from
// PocketOBI/tools/gen_cjk_glyphs.py --tree PocketOBI-BSL --lang zh (it reads this table too).
#include "cjk_config.h"

#if ENABLE_ZH
static const char* const TOOLCAT_ZH[] = {
  "?",                    // ?
  "破碎锤",                  // Demo Hammer
  "起子机",                  // Screwdriver
  "角磨机",                  // Grinder
  "电锤",                   // Rotary Hammer
  "冲击扳手",                 // Impact Wrench
  "往复锯",                  // Recip Saw
  "圆锯",                   // Circular Saw
  "其他",                   // Other
  "冲击起子",                 // Impact Driver
  "电钻起子",                 // Driver Drill
  "砂光/抛光?",               // Sander/Pol?
  "钉枪",                   // Nailer
  "冲击钻",                  // Hmr Drv Drill
  "金属切割机",                // Metal Cutter
  "曲线锯",                  // Jigsaw
  "剪切机?",                 // Shear?
  "钢筋切断机",                // Rebar Cutter
  "振动棒",                  // Vibrator
  "起子机?",                 // Screwdriver?
  "带锯",                   // Band Saw
  "搅拌机",                  // Mixer
  "吸尘器",                  // Vacuum
  "电钻",                   // Drill
  "空压机",                  // Compressor
  "其他(TONE)",             // Other (TONE)
  "切割机",                  // Cutoff Saw
  "割草机",                  // Brush Cutter
  "修边机",                  // Router
  "抛光机",                  // Polisher
  "吹风机",                  // Blower
  "轨道锯",                  // Plunge Saw
  "电钻起子?",                // Driver Drill?
  "工作灯",                  // Work Light
  "砂光机",                  // Sander
  "金属剪",                  // Metal Shear
  "冲剪机",                  // Nibbler
  "砂光/打磨?",               // Sander/Grn?
  "园林工具",                 // Garden Equip
};
#endif // ENABLE_ZH
