#pragma once
// Polish tool-category labels (DECISIONS.md D30, D77, D58), one per category row of toolcat.cpp's
// TOOL_CATEGORY_NAME, same order (a static_assert in toolcat.cpp checks the count). Included by
// toolcat.cpp ONLY (its own table, not STRTAB_PL: categories are not StrIds), compiled only when
// ENABLE_PL=1. ALL OURS, PROVISIONAL: PocketOBI has no tool categories, so there is no native wording to
// reuse; they need a native reviewer. UTF-8 with diacritics (narrow text path), 15 characters max like
// the FR/DE/ES columns (the Usage hero column; an accented letter is one character wide but 2 bytes).
#include "cjk_config.h"

#if ENABLE_PL
static const char* const TOOLCAT_PL[] = {
  "?",                    // ?
  "Młot wyburz.",         // Demo Hammer
  "Wkrętarka",            // Screwdriver
  "Szlifierka kąt.",      // Grinder
  "Młotowiertarka",       // Rotary Hammer
  "Klucz udarowy",        // Impact Wrench
  "Piła szablasta",       // Recip Saw
  "Pilarka tarcz.",       // Circular Saw
  "Inne",                 // Other
  "Zakrętarka",           // Impact Driver
  "Wiertarko-wkr.",       // Driver Drill
  "Szlif./Polerka?",      // Sander/Pol?
  "Gwoździarka",          // Nailer
  "Wiert. udarowa",       // Hmr Drv Drill
  "Cięcie metalu",        // Metal Cutter
  "Wyrzynarka",           // Jigsaw
  "Nożyce?",              // Shear?
  "Cięcie prętów",        // Rebar Cutter
  "Wibrator",             // Vibrator
  "Wkrętarka?",           // Screwdriver?
  "Piła taśmowa",         // Band Saw
  "Mieszarka",            // Mixer
  "Odkurzacz",            // Vacuum
  "Wiertarka",            // Drill
  "Sprężarka",            // Compressor
  "Inne (TONE)",          // Other (TONE)
  "Przecinarka",          // Cutoff Saw
  "Podkaszarka",          // Brush Cutter
  "Frezarka",             // Router
  "Polerka",              // Polisher
  "Dmuchawa",             // Blower
  "Zagłębiarka",          // Plunge Saw
  "Wiertarko-wkr.?",      // Driver Drill?
  "Lampa robocza",        // Work Light
  "Szlifierka",           // Sander
  "Nożyce do blach",      // Metal Shear
  "Wycinarka",            // Nibbler
  "Szlif./Kątówka?",      // Sander/Grn?
  "Sprzęt ogrod.",        // Garden Equip
};
#endif // ENABLE_PL
