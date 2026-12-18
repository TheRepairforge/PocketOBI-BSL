#pragma once
// Russian tool-category labels (DECISIONS.md D30, D78, D58), one per category row of toolcat.cpp's
// TOOL_CATEGORY_NAME, same order (a static_assert in toolcat.cpp checks the count). Included by
// toolcat.cpp ONLY (its own table, not STRTAB_RU: categories are not StrIds), compiled only when
// ENABLE_RU=1. ALL OURS, PROVISIONAL: PocketOBI has no tool categories, so there is no native wording to
// reuse; they need a native reviewer. UTF-8 Cyrillic (narrow text path, NARROW_CYRILLIC), 15 characters
// max like the FR/DE/ES columns (the Usage hero column; a Cyrillic letter is one character but 2 bytes).
#include "cjk_config.h"

#if ENABLE_RU
static const char* const TOOLCAT_RU[] = {
  "?",                    // ?
  "Отбойный мол.",        // Demo Hammer
  "Шуруповёрт",           // Screwdriver
  "Болгарка",             // Grinder
  "Перфоратор",           // Rotary Hammer
  "Гайковёрт",            // Impact Wrench
  "Сабельная пила",       // Recip Saw
  "Дисковая пила",        // Circular Saw
  "Другое",               // Other
  "Ударный шуруп.",       // Impact Driver
  "Дрель-шуруп.",         // Driver Drill
  "Шлиф./Полир.?",        // Sander/Pol?
  "Гвоздезабив.",         // Nailer
  "Ударная дрель",        // Hmr Drv Drill
  "Резак металла",        // Metal Cutter
  "Лобзик",               // Jigsaw
  "Ножницы?",             // Shear?
  "Резак арматуры",       // Rebar Cutter
  "Вибратор",             // Vibrator
  "Шуруповёрт?",          // Screwdriver?
  "Ленточная пила",       // Band Saw
  "Миксер",               // Mixer
  "Пылесос",              // Vacuum
  "Дрель",                // Drill
  "Компрессор",           // Compressor
  "Другое (TONE)",        // Other (TONE)
  "Отрезная пила",        // Cutoff Saw
  "Триммер",              // Brush Cutter
  "Фрезер",               // Router
  "Полир. машина",        // Polisher
  "Воздуходувка",         // Blower
  "Погружная пила",       // Plunge Saw
  "Дрель-шуруп.?",        // Driver Drill?
  "Фонарь",               // Work Light
  "Шлиф. машина",         // Sander
  "Ножницы по мет.",      // Metal Shear
  "Высечные нож.",        // Nibbler
  "Шлиф./Болгарка?",      // Sander/Grn?
  "Садовая техн.",        // Garden Equip
};
#endif // ENABLE_RU
