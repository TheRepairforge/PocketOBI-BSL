#pragma once
// Japanese tool-category labels (DECISIONS.md D30/D33/D41), one per category row of
// toolcat.cpp's TOOL_CATEGORY_NAME, same order (a static_assert in toolcat.cpp checks the
// count). Included by toolcat.cpp ONLY (its own table, not STRTAB_JA: categories are not
// StrIds), compiled only when ENABLE_JA=1. Same status as strings_ja.h: best-effort,
// NOT reviewed by a native speaker. Short on purpose: the Usage hero column is ~100 px at
// 13 px per kanji. Glyphs come from PocketOBI/tools/gen_cjk_glyphs.py --tree PocketOBI-BSL (it reads this table too).
#include "cjk_config.h"

#if ENABLE_JA
static const char* const TOOLCAT_JA[] = {
  "?",
  "解体ハンマー",       // Demo Hammer
  "ドライバー",         // Screwdriver
  "グラインダー",       // Grinder
  "ハンマードリル",     // Rotary Hammer
  "インパクトレンチ",   // Impact Wrench
  "レシプロソー",       // Recip Saw
  "丸ノコ",             // Circular Saw
  "その他",             // Other
  "インパクト",         // Impact Driver
  "ドライバドリル",     // Driver Drill
  "研磨機?",            // Sander/Pol?
  "釘打機",             // Nailer
  "振動ドリル",         // Hmr Drv Drill
  "金属カッター",       // Metal Cutter
  "ジグソー",           // Jigsaw
  "シャー?",            // Shear?
  "鉄筋カッター",       // Rebar Cutter
  "バイブレーター",     // Vibrator
  "ドライバー?",        // Screwdriver?
  "バンドソー",         // Band Saw
  "ミキサー",           // Mixer
  "掃除機",             // Vacuum
  "ドリル",             // Drill
  "コンプレッサー",     // Compressor
  "その他(TONE)",       // Other (TONE)
  "切断機",             // Cutoff Saw
  "刈払機",             // Brush Cutter
  "ルーター",           // Router
  "ポリッシャー",       // Polisher
  "ブロワー",           // Blower
  "プランジソー",       // Plunge Saw
  "ドリル?",            // Driver Drill?
  "ライト",             // Work Light
  "サンダー",           // Sander
  "金属シャー",         // Metal Shear
  "ニブラ",             // Nibbler
  "研磨/研削?",         // Sander/Grn?
  "園芸機器",           // Garden Equip
};
#endif // ENABLE_JA
