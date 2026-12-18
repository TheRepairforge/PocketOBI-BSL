#pragma once
// Bulgarian tool-category labels (DECISIONS.md D30, D58), one per category row of toolcat.cpp's
// TOOL_CATEGORY_NAME, same order (a static_assert in toolcat.cpp checks the count). Included by
// toolcat.cpp ONLY (its own table, not STRTAB_BG: categories are not StrIds), compiled only when
// ENABLE_BG=1. ALL OURS, PROVISIONAL: PocketOBI has no tool categories, so there is no native wording to
// reuse; they need a native reviewer. UTF-8 Cyrillic (narrow text path, NARROW_CYRILLIC), 15 characters
// max like the FR/DE/ES columns (the Usage hero column; a Cyrillic letter is one character but 2 bytes).
#include "cjk_config.h"

#if ENABLE_BG
static const char* const TOOLCAT_BG[] = {
  "?",                    // ?
  "Къртач",               // Demo Hammer
  "Отвертка",             // Screwdriver
  "Ъглошлайф",            // Grinder
  "Перфоратор",           // Rotary Hammer
  "Ударен гайкове.",      // Impact Wrench
  "Саблен трион",         // Recip Saw
  "Ръчен циркуляр",       // Circular Saw
  "Друго",                // Other
  "Ударен винтов.",       // Impact Driver
  "Винтоверт",            // Driver Drill
  "Шлайф/Полир.?",        // Sander/Pol?
  "Такер за пирони",      // Nailer
  "Ударна бормаш.",       // Hmr Drv Drill
  "Резач метал",          // Metal Cutter
  "Прободен трион",       // Jigsaw
  "Ножица?",              // Shear?
  "Резач арматура",       // Rebar Cutter
  "Вибратор",             // Vibrator
  "Отвертка?",            // Screwdriver?
  "Лентов трион",         // Band Saw
  "Миксер",               // Mixer
  "Прахосмукачка",        // Vacuum
  "Бормашина",            // Drill
  "Компресор",            // Compressor
  "Друго (TONE)",         // Other (TONE)
  "Отрезна машина",       // Cutoff Saw
  "Храсторез",            // Brush Cutter
  "Фреза",                // Router
  "Полирмашина",          // Polisher
  "Духалка",              // Blower
  "Потапящ трион",        // Plunge Saw
  "Винтоверт?",           // Driver Drill?
  "Работна лампа",        // Work Light
  "Шлайф",                // Sander
  "Ножица за метал",      // Metal Shear
  "Нибълер",              // Nibbler
  "Шлайф/Ъглошл.?",       // Sander/Grn?
  "Градинска техн.",      // Garden Equip
};
#endif // ENABLE_BG
