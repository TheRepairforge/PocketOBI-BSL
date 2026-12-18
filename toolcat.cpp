// SPDX-License-Identifier: PolyForm-Noncommercial-1.0.0
// Copyright (c) 2026 TheRepairForge
// PocketOBI-BSL — tool ID -> CATEGORY lookup (D30). See toolcat.h for
// the clean-room boundary: category only, never the vendor's exact model name/number. The table
// below holds OUR OWN short category words (Grinder, Nailer, Impact Wrench...) — the model-name column
// was dropped before this table was written, not after; it never existed in this file.
#include "pocketobi_bsl.h"
#include "toolcat.h"
#include "toolcat_ja.h"   // TOOLCAT_JA, only when ENABLE_JA=1
#include "toolcat_ko.h"   // TOOLCAT_KO, only when ENABLE_KO=1
#include "toolcat_zh.h"   // TOOLCAT_ZH, only when ENABLE_ZH=1
#include "toolcat_zh_tw.h" // TOOLCAT_ZH_TW, only when ENABLE_ZH_TW=1
#include "toolcat_vi.h"   // TOOLCAT_VI, only when ENABLE_VI=1
#include "toolcat_pl.h"   // TOOLCAT_PL, only when ENABLE_PL=1
#include "toolcat_ru.h"   // TOOLCAT_RU, only when ENABLE_RU=1
#include "toolcat_bg.h"   // TOOLCAT_BG, only when ENABLE_BG=1

enum ToolCategory : uint8_t { TC_UNKNOWN = 0,
  TC_DEMO_HAMMER,
  TC_SCREWDRIVER,
  TC_GRINDER,
  TC_ROTARY_HAMMER,
  TC_IMPACT_WRENCH,
  TC_RECIP_SAW,
  TC_CIRCULAR_SAW,
  TC_OTHER,
  TC_IMPACT_DRIVER,
  TC_DRIVER_DRILL,
  TC_SANDER_POL_Q,
  TC_NAILER,
  TC_HMR_DRV_DRILL,
  TC_METAL_CUTTER,
  TC_JIGSAW,
  TC_SHEAR_Q,
  TC_REBAR_CUTTER,
  TC_VIBRATOR,
  TC_SCREWDRIVER_Q,
  TC_BAND_SAW,
  TC_MIXER,
  TC_VACUUM,
  TC_DRILL,
  TC_COMPRESSOR,
  TC_OTHER_TONE,
  TC_CUTOFF_SAW,
  TC_BRUSH_CUTTER,
  TC_ROUTER,
  TC_POLISHER,
  TC_BLOWER,
  TC_PLUNGE_SAW,
  TC_DRIVER_DRILL_Q,
  TC_WORK_LIGHT,
  TC_SANDER,
  TC_METAL_SHEAR,
  TC_NIBBLER,
  TC_SANDER_GRN_Q,
  TC_GARDEN_EQUIP,
  TC_COUNT };

// Our own category labels (D30), per UI language (strings_i18n.h order EN/FR/DE/ES), 15 chars
// max so the Usage hero column fits in every language. EN column unchanged.
static const char* const TOOL_CATEGORY_NAME[TC_COUNT][LANG_COUNT] = {
  { "?", "?", "?", "?" },
  { "Demo Hammer", "Burineur", "Stemmhammer", "Martillo demol." },
  { "Screwdriver", "Visseuse", "Schrauber", "Atornillador" },
  { "Grinder", "Meuleuse", "Winkelschleifer", "Amoladora" },
  { "Rotary Hammer", "Perforateur", "Bohrhammer", "Martillo perf." },
  { "Impact Wrench", "Boulonneuse", "Schlagschrauber", "Llave impacto" },
  { "Recip Saw", "Scie sabre", "Säbelsäge", "Sierra sable" },
  { "Circular Saw", "Scie circulaire", "Kreissäge", "Sierra circular" },
  { "Other", "Autre", "Sonstige", "Otro" },
  { "Impact Driver", "Visseuse chocs", "Bit-Schlagschr.", "Atornill. imp." },
  { "Driver Drill", "Perceuse-viss.", "Bohrschrauber", "Taladro atorn." },
  { "Sander/Pol?", "Ponceuse/Pol.?", "Schleifer/Pol.?", "Lijadora/Pul.?" },
  { "Nailer", "Cloueur", "Nagler", "Clavadora" },
  { "Hmr Drv Drill", "Perc. percuss.", "Schlagbohrschr.", "Taladro percut." },
  { "Metal Cutter", "Coupe-métal", "Metallschneider", "Cortametal" },
  { "Jigsaw", "Scie sauteuse", "Stichsäge", "Sierra caladora" },
  { "Shear?", "Cisaille?", "Schere?", "Cizalla?" },
  { "Rebar Cutter", "Coupe-fer", "Betonstahlschn.", "Cortavarillas" },
  { "Vibrator", "Vibreur béton", "Betonrüttler", "Vibrador" },
  { "Screwdriver?", "Visseuse?", "Schrauber?", "Atornillador?" },
  { "Band Saw", "Scie à ruban", "Bandsäge", "Sierra de cinta" },
  { "Mixer", "Malaxeur", "Rührwerk", "Mezcladora" },
  { "Vacuum", "Aspirateur", "Sauger", "Aspiradora" },
  { "Drill", "Perceuse", "Bohrmaschine", "Taladro" },
  { "Compressor", "Compresseur", "Kompressor", "Compresor" },
  { "Other (TONE)", "Autre (TONE)", "Sonst. (TONE)", "Otro (TONE)" },
  { "Cutoff Saw", "Tronçonneuse", "Trennschleifer", "Tronzadora" },
  { "Brush Cutter", "Débroussail.", "Freischneider", "Desbrozadora" },
  { "Router", "Défonceuse", "Oberfräse", "Fresadora" },
  { "Polisher", "Polisseuse", "Poliermaschine", "Pulidora" },
  { "Blower", "Souffleur", "Laubbläser", "Soplador" },
  { "Plunge Saw", "Scie plongeante", "Tauchsäge", "Sierra inmers." },
  { "Driver Drill?", "Perceuse-viss.?", "Bohrschrauber?", "Taladro atorn.?" },
  { "Work Light", "Lampe chantier", "Arbeitsleuchte", "Foco trabajo" },
  { "Sander", "Ponceuse", "Schleifer", "Lijadora" },
  { "Metal Shear", "Cisaille métal", "Blechschere", "Cizalla metal" },
  { "Nibbler", "Grignoteuse", "Knabber", "Roedora" },
  { "Sander/Grn?", "Ponc./Meul.?", "Schleifer/WS?", "Lijad./Amol.?" },
  { "Garden Equip", "Jardin", "Gartengerät", "Jardinería" },
};

#if ENABLE_JA
static_assert(sizeof(TOOLCAT_JA) / sizeof(TOOLCAT_JA[0]) == TC_COUNT,
              "toolcat_ja.h: one entry per category, in TOOL_CATEGORY_NAME order");
#endif
#if ENABLE_KO
static_assert(sizeof(TOOLCAT_KO) / sizeof(TOOLCAT_KO[0]) == TC_COUNT,
              "toolcat_ko.h: one entry per category, in TOOL_CATEGORY_NAME order");
#endif
#if ENABLE_ZH
static_assert(sizeof(TOOLCAT_ZH) / sizeof(TOOLCAT_ZH[0]) == TC_COUNT,
              "toolcat_zh.h: one entry per category, in TOOL_CATEGORY_NAME order");
#endif
#if ENABLE_ZH_TW
static_assert(sizeof(TOOLCAT_ZH_TW) / sizeof(TOOLCAT_ZH_TW[0]) == TC_COUNT,
              "toolcat_zh_tw.h: one entry per category, in TOOL_CATEGORY_NAME order");
#endif
#if ENABLE_VI
static_assert(sizeof(TOOLCAT_VI) / sizeof(TOOLCAT_VI[0]) == TC_COUNT,
              "toolcat_vi.h: one entry per category, in TOOL_CATEGORY_NAME order");
#endif
#if ENABLE_PL
static_assert(sizeof(TOOLCAT_PL) / sizeof(TOOLCAT_PL[0]) == TC_COUNT,
              "toolcat_pl.h: one entry per category, in TOOL_CATEGORY_NAME order");
#endif
#if ENABLE_RU
static_assert(sizeof(TOOLCAT_RU) / sizeof(TOOLCAT_RU[0]) == TC_COUNT,
              "toolcat_ru.h: one entry per category, in TOOL_CATEGORY_NAME order");
#endif
#if ENABLE_BG
static_assert(sizeof(TOOLCAT_BG) / sizeof(TOOLCAT_BG[0]) == TC_COUNT,
              "toolcat_bg.h: one entry per category, in TOOL_CATEGORY_NAME order");
#endif

struct ToolCatEntry { uint16_t id; uint8_t cat; };
// 187 entries, 38 unique categories. IDs 1-36 = Old-protocol tool line (not seen on MultiVolt
// yet, kept for whenever the Old-protocol path wakes a pack); 10001+ = New/MultiVolt, matching
// R1010's own tool-ID space (fixture: 10088, 10004).
static const ToolCatEntry TOOL_CAT_TABLE[187] = {
  { 1, TC_DEMO_HAMMER },  { 2, TC_SCREWDRIVER },  { 3, TC_GRINDER },
  { 4, TC_ROTARY_HAMMER },  { 5, TC_ROTARY_HAMMER },  { 6, TC_ROTARY_HAMMER },
  { 7, TC_DEMO_HAMMER },  { 8, TC_GRINDER },  { 9, TC_GRINDER },
  { 10, TC_GRINDER },  { 11, TC_GRINDER },  { 12, TC_GRINDER },
  { 13, TC_GRINDER },  { 14, TC_GRINDER },  { 15, TC_IMPACT_WRENCH },
  { 16, TC_IMPACT_WRENCH },  { 17, TC_IMPACT_WRENCH },  { 18, TC_IMPACT_WRENCH },
  { 19, TC_IMPACT_WRENCH },  { 20, TC_IMPACT_WRENCH },  { 21, TC_IMPACT_WRENCH },
  { 22, TC_IMPACT_WRENCH },  { 23, TC_IMPACT_WRENCH },  { 24, TC_IMPACT_WRENCH },
  { 25, TC_IMPACT_WRENCH },  { 29, TC_IMPACT_WRENCH },  { 30, TC_RECIP_SAW },
  { 31, TC_CIRCULAR_SAW },  { 32, TC_GRINDER },  { 33, TC_GRINDER },
  { 34, TC_GRINDER },  { 35, TC_DEMO_HAMMER },  { 36, TC_ROTARY_HAMMER },
  { 10001, TC_OTHER },  { 10002, TC_OTHER },  { 10003, TC_OTHER },
  { 10004, TC_GRINDER },  { 10005, TC_CIRCULAR_SAW },  { 10006, TC_CIRCULAR_SAW },
  { 10007, TC_IMPACT_DRIVER },  { 10008, TC_DRIVER_DRILL },  { 10009, TC_ROTARY_HAMMER },
  { 10010, TC_ROTARY_HAMMER },  { 10011, TC_CIRCULAR_SAW },  { 10012, TC_IMPACT_DRIVER },
  { 10013, TC_IMPACT_WRENCH },  { 10014, TC_RECIP_SAW },  { 10015, TC_CIRCULAR_SAW },
  { 10016, TC_CIRCULAR_SAW },  { 10017, TC_SANDER_POL_Q },  { 10018, TC_CIRCULAR_SAW },
  { 10019, TC_NAILER },  { 10020, TC_SANDER_POL_Q },  { 10021, TC_DRIVER_DRILL },
  { 10022, TC_DRIVER_DRILL },  { 10023, TC_HMR_DRV_DRILL },  { 10024, TC_IMPACT_DRIVER },
  { 10025, TC_METAL_CUTTER },  { 10026, TC_JIGSAW },  { 10027, TC_RECIP_SAW },
  { 10028, TC_SHEAR_Q },  { 10029, TC_ROTARY_HAMMER },  { 10030, TC_CIRCULAR_SAW },
  { 10031, TC_CIRCULAR_SAW },  { 10032, TC_METAL_CUTTER },  { 10033, TC_CIRCULAR_SAW },
  { 10034, TC_CIRCULAR_SAW },  { 10035, TC_NAILER },  { 10036, TC_JIGSAW },
  { 10037, TC_JIGSAW },  { 10038, TC_REBAR_CUTTER },  { 10039, TC_GRINDER },
  { 10040, TC_METAL_CUTTER },  { 10041, TC_VIBRATOR },  { 10042, TC_NAILER },
  { 10043, TC_SCREWDRIVER_Q },  { 10044, TC_BAND_SAW },  { 10045, TC_IMPACT_DRIVER },
  { 10046, TC_MIXER },  { 10047, TC_VACUUM },  { 10048, TC_DRILL },
  { 10049, TC_COMPRESSOR },  { 10050, TC_OTHER_TONE },  { 10051, TC_ROTARY_HAMMER },
  { 10052, TC_IMPACT_WRENCH },  { 10053, TC_CUTOFF_SAW },  { 10054, TC_BRUSH_CUTTER },
  { 10055, TC_ROUTER },  { 10056, TC_ROUTER },  { 10057, TC_ROUTER },
  { 10058, TC_NAILER },  { 10059, TC_OTHER_TONE },  { 10060, TC_NAILER },
  { 10061, TC_POLISHER },  { 10062, TC_BLOWER },  { 10063, TC_PLUNGE_SAW },
  { 10064, TC_METAL_CUTTER },  { 10065, TC_IMPACT_WRENCH },  { 10066, TC_CIRCULAR_SAW },
  { 10067, TC_CIRCULAR_SAW },  { 10068, TC_IMPACT_DRIVER },  { 10069, TC_NAILER },
  { 10070, TC_IMPACT_DRIVER },  { 10071, TC_IMPACT_DRIVER },  { 10072, TC_ROTARY_HAMMER },
  { 10073, TC_DRIVER_DRILL },  { 10074, TC_DRIVER_DRILL_Q },  { 10075, TC_CUTOFF_SAW },
  { 10076, TC_RECIP_SAW },  { 10077, TC_RECIP_SAW },  { 10078, TC_RECIP_SAW },
  { 10079, TC_ROTARY_HAMMER },  { 10080, TC_CIRCULAR_SAW },  { 10081, TC_DRIVER_DRILL },
  { 10082, TC_IMPACT_WRENCH },  { 10083, TC_WORK_LIGHT },  { 10084, TC_IMPACT_WRENCH },
  { 10085, TC_SANDER },  { 10086, TC_CIRCULAR_SAW },  { 10087, TC_IMPACT_WRENCH },
  { 10088, TC_GRINDER },  { 10089, TC_GRINDER },  { 10090, TC_GRINDER },
  { 10091, TC_IMPACT_WRENCH },  { 10092, TC_IMPACT_WRENCH },  { 10093, TC_GRINDER },
  { 10094, TC_BRUSH_CUTTER },  { 10095, TC_NAILER },  { 10096, TC_DRILL },
  { 10097, TC_NAILER },  { 10098, TC_WORK_LIGHT },  { 10099, TC_WORK_LIGHT },
  { 10100, TC_CIRCULAR_SAW },  { 10101, TC_CIRCULAR_SAW },  { 10102, TC_CIRCULAR_SAW },
  { 10103, TC_IMPACT_DRIVER },  { 10104, TC_DRIVER_DRILL },  { 10105, TC_DEMO_HAMMER },
  { 10106, TC_NAILER },  { 10107, TC_COMPRESSOR },  { 10108, TC_CIRCULAR_SAW },
  { 10109, TC_IMPACT_DRIVER },  { 10110, TC_IMPACT_DRIVER },  { 10111, TC_IMPACT_DRIVER },
  { 10112, TC_IMPACT_WRENCH },  { 10113, TC_METAL_SHEAR },  { 10114, TC_NIBBLER },
  { 10115, TC_DRILL },  { 10116, TC_IMPACT_DRIVER },  { 10117, TC_IMPACT_WRENCH },
  { 10118, TC_CIRCULAR_SAW },  { 10119, TC_METAL_CUTTER },  { 10120, TC_SCREWDRIVER },
  { 10121, TC_NAILER },  { 10122, TC_NAILER },  { 10123, TC_OTHER },
  { 10124, TC_NAILER },  { 10125, TC_NAILER },  { 10126, TC_NAILER },
  { 10127, TC_NAILER },  { 10128, TC_CIRCULAR_SAW },  { 10129, TC_NAILER },
  { 10130, TC_RECIP_SAW },  { 10131, TC_SANDER_GRN_Q },  { 10132, TC_NAILER },
  { 10133, TC_NAILER },  { 10134, TC_OTHER },  { 10135, TC_IMPACT_WRENCH },
  { 10136, TC_GARDEN_EQUIP },  { 10137, TC_GARDEN_EQUIP },  { 10138, TC_BLOWER },
  { 10139, TC_GARDEN_EQUIP },  { 10140, TC_GARDEN_EQUIP },  { 10141, TC_METAL_SHEAR },
  { 10142, TC_METAL_SHEAR },  { 10143, TC_IMPACT_DRIVER },  { 10144, TC_IMPACT_DRIVER },
  { 10145, TC_NAILER },  { 10146, TC_NAILER },  { 10147, TC_NAILER },
  { 10148, TC_NAILER },  { 10149, TC_NAILER },  { 10150, TC_NAILER },
  { 10151, TC_NAILER },  { 10152, TC_NAILER },  { 10153, TC_NAILER },
  { 10154, TC_NAILER },
};

static const char* catName(int cat) {
#if ENABLE_JA
  if (lang == LANG_JA) return TOOLCAT_JA[cat];
#endif
#if ENABLE_KO
  if (lang == LANG_KO) return TOOLCAT_KO[cat];
#endif
#if ENABLE_ZH
  if (lang == LANG_ZH) return TOOLCAT_ZH[cat];
#endif
#if ENABLE_ZH_TW
  if (lang == LANG_ZH_TW) return TOOLCAT_ZH_TW[cat];
#endif
#if ENABLE_VI
  if (lang == LANG_VI) return TOOLCAT_VI[cat];
#endif
#if ENABLE_PL
  if (lang == LANG_PL) return TOOLCAT_PL[cat];
#endif
#if ENABLE_RU
  if (lang == LANG_RU) return TOOLCAT_RU[cat];
#endif
#if ENABLE_BG
  if (lang == LANG_BG) return TOOLCAT_BG[cat];
#endif
  return TOOL_CATEGORY_NAME[cat][lang < LANG_COUNT ? lang : LANG_EN];   // ids past STRTAB: never out of bounds
}
const char* toolCategoryNameFor(uint16_t id) {
  for (int i = 0; i < 187; i++) if (TOOL_CAT_TABLE[i].id == id) return catName(TOOL_CAT_TABLE[i].cat);
  return catName(TC_UNKNOWN);
}
