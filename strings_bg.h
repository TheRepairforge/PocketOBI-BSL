#pragma once
// Bulgarian string column (D58: language id 11, the same as PocketOBI's). Compiled when ENABLE_BG=1,
// which defaults to ENABLE_EU: the standard build (EN FR DE ES PL RU BG), not the Asia build.
//
// One entry per StrId, in enum order (a static_assert below checks the count). Each line carries the
// English source as a comment. nullptr = not translated: the UI shows the English string.
//
// UTF-8 Cyrillic, drawn by the narrow text path like Russian (narrow_render.h, NARROW_CYRILLIC in
// glyphs_narrow.h): every letter Bulgarian uses is already in the Russian set. Lines tagged
// "= PocketOBI" reuse PocketOBI's strings_bg.h word for the same concept (KoloTest's translation,
// PocketOBI #46). Every other line is ours: the HiKOKI-only lines (banks, latches, reset confidence,
// usage) have no native wording yet. ALL OURS PROVISIONAL (not native-reviewed): a review by a native
// speaker is wanted. A Cyrillic letter is 2 bytes: a string stays under 63 bytes.
//
// Kept out of strings_i18n.h on purpose: STRTAB stays four-wide (EN/FR/DE/ES) for PackScope's
// catalogue tooling.
#include "strings_i18n.h"

#if ENABLE_BG
const char* const STRTAB_BG[] = {
  /*S_DASHBOARD*/            "Преглед", // EN: "Dashboard"
  /*S_CELLS_BANKS*/          "Клетки / Секции", // EN: "Cells / Banks"
  /*S_FAULTS*/               "Грешки", // EN: "Faults"
  /*S_HEALTHY*/              "ИЗПРАВНА", // EN: "HEALTHY" -- = PocketOBI
  /*S_UNLOCK*/               "ОТКЛЮЧИ", // EN: "UNLOCK" -- = PocketOBI
  /*S_SUSPECT*/              "ПРОВЕРИ", // EN: "CHECK"
  /*S_HARDWARE_FIX*/         "ХАРДУЕРЕН ПРОБЛЕМ", // EN: "HARDWARE FIX" -- = PocketOBI
  /*S_NO_PACK*/              "НЯМА БАТЕРИЯ", // EN: "NO PACK" -- = PocketOBI
  /*S_PACK*/                 "Пакет", // EN: "Pack" -- PocketOBI "ПАКЕТ"
  /*S_MODEL*/                "Модел", // EN: "Model" -- = PocketOBI
  /*S_TEMP*/                 "Темп.", // EN: "Temp" -- PocketOBI "Температура", shortened for the tiles
  /*S_CHARGES*/              "Заряди", // EN: "Charges" -- = PocketOBI
  /*S_VERDICT*/              "Резултат", // EN: "Verdict"
  /*S_BANK_L*/               "Секция L", // EN: "Bank L"
  /*S_BANK_H*/               "Секция H", // EN: "Bank H"
  /*S_TOTAL_ONLY*/           "само общо", // EN: "total only"
  /*S_DEAD_CELL*/            "МЪРТВА", // EN: "DEAD"
  /*S_SPREAD*/               "Разлика", // EN: "Spread" -- = PocketOBI
  /*S_SUM_OK*/               "сума ОК", // EN: "sum OK"
  /*S_SUM_BAD*/              "сума ГРЕШНА", // EN: "sum MISMATCH"
  /*S_NO_FAULT*/             "Няма грешки", // EN: "No fault detected"
  /*S_FAULT_DEAD*/           "Мъртва клетка", // EN: "Dead cell"
  /*S_FAULT_FUSE*/           "Флаг предпазител", // EN: "Fuse flag set"
  /*S_FAULT_OVERCHG*/        "Презареждане (крит.)", // EN: "Over-charge (crit)"
  /*S_FAULT_IMB*/            "Дисбаланс на клетки", // EN: "Cell imbalance" -- = PocketOBI
  /*S_FAULT_LOCK*/           "Заключен (трайно)", // EN: "Locked (hard)"
  /*S_FAULT_RELOCK*/         "Пак заключен", // EN: "Re-locked (reset)"
  /*S_FAULT_SHORT*/          "Вътрешно късо", // EN: "Internal short"
  /*S_FAULT_SENSOR*/         "Грешка темп. сензор", // EN: "Temp sensor fault"
  /*S_FAULT_CODE*/           "Код за грешка", // EN: "Fault code logged"
  /*S_REPAIR_LOCK*/          "Фалшиво заключване?", // EN: "False lockout?" -- PocketOBI "Фалшиво заключване"
  /*S_REPAIR_OD*/            "Дълбок разряд", // EN: "Over-discharge" -- = PocketOBI
  /*S_SUSPECT_TEMP*/         "Темп. - провери", // EN: "Temp event - recheck"
  /*S_SUSPECT_CURRENT*/      "Свръхток", // EN: "Over-current event"
  /*S_SUSPECT_UNBAL*/        "Дисбаланс в лога", // EN: "Unbalance logged"
  /*S_SUSPECT_CHECK*/        "Провери лога", // EN: "Check error log"
  /*S_SUSPECT_LOCK*/         "Непознат флаг", // EN: "Unknown lock flag"
  /*S_LC_OVERVOLT*/          "Флаг: пренапрежение", // EN: "Over-voltage latch"
  /*S_LC_CELL*/              "Флаг: клетка", // EN: "Cell fault latch"
  /*S_LC_IMBALANCE*/         "Флаг: дисбаланс", // EN: "Imbalance latch"
  /*S_LC_OVERDISCH*/         "Флаг: дълбок разряд", // EN: "Over-discharge latch"
  /*S_LC_CHARGE*/            "Флаг: зареждане", // EN: "Charge latch"
  /*S_LC_CURRENT*/           "Флаг: свръхток", // EN: "Over-current latch"
  /*S_LC_THERMAL*/           "Флаг: температура", // EN: "Temperature latch"
  /*S_FLT_MAKER*/            "Завод. проверка: дефект", // EN: "Maker check: broken"
  /*S_FLT_PACKLOCK*/         "Пакетът е заключен", // EN: "Pack lock active"
  /*S_CTX_CLEARABLE*/        "изчист. стенд", // EN: "bench-cleared"
  /*S_SOC_EST*/              "Заряд (оц.)", // EN: "Charge (est.)"
  /*S_ACT_USE*/              "Готова за работа", // EN: "Ready to use"
  /*S_ACT_UNLOCK*/           "Опитай нулиране", // EN: "Try reset (unlock)"
  /*S_ACT_RECHARGE*/         "Зареди батерията", // EN: "Recharge the pack"
  /*S_ACT_INVESTIGATE*/      "Препрочети / лог", // EN: "Re-read / check log"
  /*S_ACT_REPAIR_SENSOR*/    "Поправи сензора", // EN: "Repair temp sensor"
  /*S_ACT_REPLACE_CELL*/     "Смени клетките", // EN: "Replace cell group"
  /*S_ACT_REBALANCE*/        "Бавен заряд, тест", // EN: "Slow-charge, recheck" -- PocketOBI "бавен заряд, тест"
  /*S_ACT_CHECK_FUSE*/       "Чети пак; има - отвори", // EN: "Re-read; if set, open"
  /*S_ACT_SCRAP*/            "Вероятно за брак", // EN: "Likely unrecoverable"
  /*S_RESET_LIKELY*/         "Нулиране: ще помогне", // EN: "Reset: should clear"
  /*S_RESET_NA*/             "Нулиране: няма заключ.", // EN: "Reset: no lockout"
  /*S_WARN_NORESET*/         "Нулирането не помага", // EN: "Reset won't clear"
  /*S_RESET*/                "НУЛИРАЙ", // EN: "RESET" -- PocketOBI "Нулирай", in capitals
  /*S_RESET_BENCH*/          "Няма го в тази версия", // EN: "Not in this build"
  /*S_RESET_DONE*/           "Заключването е махнато", // EN: "Lockout cleared"
  /*S_USAGE*/                "Употреба", // EN: "Usage"
  /*S_CATEGORY*/             "Категория", // EN: "Category"
  /*S_ID*/                   "ID", // EN: "ID"
  /*S_USES*/                 "Брой", // EN: "Uses"
  /*S_NO_USAGE*/             "Няма данни", // EN: "No usage data"
  /*S_SINGLE*/               "една секция", // EN: "single bank"
  /*S_DUAL*/                 "две секции", // EN: "dual bank"
  /*S_FIXTURE*/              "FIXTURE", // EN: "FIXTURE"
  /*S_HINT_TURN*/            "Завърти: стр.", // EN: "Turn: page" -- = PocketOBI
  /*S_18V*/                  "18V", // EN: "18V"
  /*S_36V*/                  "36V", // EN: "36V"
  /*S_18V_NOM*/              "18 V номинал", // EN: "18 V nominal"
  /*S_36V_NOM*/              "36 V номинал", // EN: "36 V nominal"
  /*S_LAUNCHER_BATTERY*/     "Батерия", // EN: "Battery" -- = PocketOBI
  /*S_LAUNCHER_REPAIR*/      "Ремонт", // EN: "Repair" -- = PocketOBI
  /*S_LAUNCHER_TOOLS*/       "Инструменти", // EN: "Tools" -- = PocketOBI
  /*S_LAUNCHER_ABOUT*/       "Относно", // EN: "About" -- = PocketOBI
  /*S_HINT_BACK*/            "Назад: меню", // EN: "Back: menu" -- = PocketOBI
  /*S_RESET_LOCKOUT_Q*/      "Нулиране на заключ.?", // EN: "Reset lockout?"
  /*S_CMD_SENT*/             "Команда:", // EN: "Command:"
  /*S_CLICK_CONFIRM*/        "Клик: потвърди", // EN: "Click: confirm" -- = PocketOBI
  /*S_TURN_CANCEL*/          "Завърти: отказ", // EN: "Turn: cancel" -- = PocketOBI
  /*S_HINT_CLICK_CONTINUE*/  "Клик: напред", // EN: "Click: continue" -- = PocketOBI
  /*S_RESET_RESULT_HDR*/     "Резултат нулир.", // EN: "Reset result" -- = PocketOBI
  /*S_BEFORE*/               "Преди", // EN: "Before" -- = PocketOBI
  /*S_AFTER*/                "След", // EN: "After" -- = PocketOBI
  /*S_LOCKEDV*/              "ЗАКЛЮЧЕН", // EN: "LOCKED" -- = PocketOBI
  /*S_OKSTATE*/              "ОК", // EN: "OK" -- = PocketOBI
  /*S_UNCHANGED*/            "Още е заключен", // EN: "Still locked" -- PocketOBI "ОЩЕ Е ЗАКЛЮЧЕН"
  /*S_NO_LOCKOUT*/           "Няма какво да се махне", // EN: "Nothing to clear"
  /*S_HINT_CLICK_BACK*/      "Клик: назад", // EN: "Click: back" -- = PocketOBI
  /*S_TOOL_BRIDGE*/          "Връзка с PC", // EN: "PC Bridge" -- = PocketOBI
  /*S_TOOL_DEBUG*/           "Дебъг / данни", // EN: "Debug / raw" -- = PocketOBI
  /*S_TOOL_SETTINGS*/        "Настройки", // EN: "Settings" -- = PocketOBI
  /*S_SET_FLIP*/             "Обърни екрана", // EN: "Flip screen" -- = PocketOBI
  /*S_SET_LANG*/             "Език", // EN: "Language" -- = PocketOBI
  /*S_HINT_TOGGLE*/          "Клик: смени", // EN: "Click: toggle" -- = PocketOBI
  /*S_PC_MODE*/              "РЕЖИМ PC", // EN: "PC MODE"
  /*S_BRIDGE_ALWAYS_ON*/     "Винаги активна", // EN: "Always running"
  /*S_PC_HELP1*/             "Свържи USB към PC", // EN: "Plug USB into the PC"
  /*S_PC_HELP2*/             "Отвори PackScope", // EN: "Open PackScope"
  /*S_PC_HELP3*/             "на компютъра.", // EN: "computer."
  /*S_NO_DATA*/              "Няма данни", // EN: "No data"
  /*S_COMM_ERROR_HDR*/       "Грешка при свързване", // EN: "Comm error" -- = PocketOBI
  /*S_NO_RESPONSE*/          "НЯМА ОТГОВОР", // EN: "No response" -- = PocketOBI
  /*S_CHECK_WIRING*/         "Провери кабелите T/V/LS", // EN: "Check T/V/LS wiring"
  /*S_IDENTITY*/             "Данни", // EN: "Identity" -- = PocketOBI
  /*S_SERIAL*/               "Сериен номер", // EN: "Serial"
  /*S_MFG_DATE*/             "Произведена", // EN: "Produced" -- = PocketOBI
  /*S_UNKNOWNV*/             "?", // EN: "?"
  /*S_SW_VERSION*/           "ВЕРСИЯ СОФТУЕР", // EN: "SW VERSION"
  /*S_WAKE_TIME*/            "Време активна", // EN: "Wake time"
  /*S_WORK_36V*/             "Работа 36V", // EN: "Work 36V"
  /*S_WORK_18_BL*/           "Работа 18V BL", // EN: "Work 18V BL"
  /*S_WORK_18_BRUSH*/        "Работа 18V четк.", // EN: "Work 18V brush"
  /*S_HINT_CLICK_TOOLS*/     "Клик: инструм.", // EN: "Click: tools"
  /*S_RANK*/                 "#", // EN: "#"
  /*S_HINT_CLICK_ALL*/       "Клик: всички", // EN: "Click: all"
  /*S_HINT_TURN_SCROLL*/     "Завърти: превърт.", // EN: "Turn: scroll"
  /*S_LBL_ACTION*/           "Препоръка", // EN: "Recommended action"
  /*S_LBL_CONFIDENCE*/       "Шанс за нулиране", // EN: "Reset confidence"
  /*S_RC_LIKELY_W*/          "Ще помогне", // EN: "Should clear"
  /*S_RC_FUTILE_W*/          "Няма да помогне", // EN: "Won't clear"
  /*S_RC_NONE_W*/            "Няма нищо за нулиране", // EN: "Nothing to reset"
  /*S_RC_LIKELY_WHY*/        "Вероятно сменяемо заключ.", // EN: "Likely-clearable lockout"
  /*S_RC_FUTILE_WHY*/        "Презареждане: не помага", // EN: "Over-charge: reset won't fix it"
  /*S_RC_NONE_WHY*/          "Няма флаг за заключване", // EN: "No lockout flag set"
  /*S_RC_POSSIBLE_W*/        "Може да помогне", // EN: "May clear"
  /*S_RC_POSSIBLE_WHY*/      "Непроверено: може да се върне", // EN: "Not bench-proven: may re-lock"
  /*S_LBL_WHAT*/             "Какво се случва", // EN: "What happens" -- = PocketOBI
  /*S_WHAT_LINE1*/           "Маха само флага заключване", // EN: "Clears only the lockout flag"
  /*S_WHAT_LINE2*/           "До 4 опита, после четене", // EN: "Up to 4 tries, then re-read"
  /*S_BTN_CANCEL*/           "Отказ", // EN: "Cancel" -- = PocketOBI
  /*S_BTN_RESET*/            "Нулирай", // EN: "Reset" -- = PocketOBI
  /*S_RESETTING*/            "Нулиране", // EN: "Resetting"
  /*S_ATTEMPT*/              "Опит", // EN: "Attempt"
  /*S_KEEP_PACK*/            "Дръж пакета свързан", // EN: "Keep the pack connected" -- = PocketOBI
  /*S_PLEASE_WAIT*/          "Моля изчакайте", // EN: "Please wait" -- = PocketOBI
  /*S_RES_CLEARED*/          "ИЗЧИСТЕНА", // EN: "CLEARED" -- = PocketOBI
  /*S_RES_STILL*/            "ОЩЕ Е ЗАКЛЮЧЕН", // EN: "STILL LOCKED" -- = PocketOBI
  /*S_RES_NONE*/             "НЯМА ЗАКЛЮЧВАНЕ", // EN: "NO LOCKOUT"
  /*S_RES_NOT_SENT*/         "НЕ Е ИЗПРАТЕНО", // EN: "NOT SENT"
  /*S_RES_RELOCKS*/          "Заключва се пак: дефект", // EN: "Re-locks: real fault" -- PocketOBI "...: реален дефект", shortened for the toast
  /*S_LBL_VERDICT_NOW*/      "Текущ статус", // EN: "Verdict now" -- = PocketOBI
  /*S_LBL_NEXT*/             "Следваща стъпка", // EN: "Next step"
  /*S_FAM_NONE*/             "Друг код", // EN: "Other code"
  /*S_FAM_OVERCHARGE*/       "Презареждане", // EN: "Over-charge"
  /*S_FAM_SHORT*/            "Вътрешно късо", // EN: "Internal short"
  /*S_FAM_TEMP_SENSOR*/      "Темп. сензор", // EN: "Temp sensor"
  /*S_FAM_OVERCHARGE1*/      "Презареждане 1", // EN: "Over-charge 1"
  /*S_FAM_OVERCURRENT*/      "Свръхток", // EN: "Over-current"
  /*S_FAM_HIGH_TEMP*/        "Прегряване", // EN: "High temp"
  /*S_FAM_UNBALANCE*/        "Дисбаланс", // EN: "Unbalance"
  /*S_FAM_CELL_ABNORMAL*/    "Дефектна клетка", // EN: "Cell abnormal"
  /*S_FAM_SYSTEM*/           "Грешка сензор", // EN: "Sensor error"
  /*S_FAM_BROKEN*/           "Флаг дефект", // EN: "Broken flag"
  /*S_FAM_OVERDISCHARGE*/    "Дълбок разряд", // EN: "Over-discharge" -- = PocketOBI
  /*S_FAM_PARTIAL*/          "Непълен заряд", // EN: "Partial charge"
  /*S_FLT_CELL_DEAD*/        "Секция L: клетка %d мъртва", // EN: "Bank L cell %d dead"
  /*S_FLT_FUSE*/             "Флаг предпазител", // EN: "Fuse flag set"
  /*S_FLT_MASK*/             "Маска дефект", // EN: "Broken mask"
  /*S_FLT_HISTORY*/          "История на грешките", // EN: "Error history logged"
  /*S_MORE_FMT*/             "+%d още", // EN: "+%d more"
  /*S_CTX_SPREAD*/           "разлика %.2f V", // EN: "spread %.2f V"
  /*S_CTX_NOW*/              "сега %d C", // EN: "now %d C"
  /*S_CTX_FIRST_TRIP*/       "1-во задейств.", // EN: "first trip"
  /*S_TOTAL_CYCLES*/         "общо цикли", // EN: "total cycles"
  /*S_PC_LINKED*/            "СВЪРЗАН", // EN: "CONNECTED"
  /*S_PC_WAITING*/           "ИЗЧАКВАНЕ", // EN: "WAITING"
  /*S_NO_PC_YET*/            "Още няма PC", // EN: "No PC seen yet"
  /*S_LAST_SEEN_FMT*/        "Видян преди %lu с", // EN: "Last seen %lus ago"
  /*S_LBL_HOWTO*/            "Как се ползва", // EN: "How to" -- = PocketOBI
  /*S_LBL_BRIDGE*/           "Връзка", // EN: "Bridge"
  /*S_CE_LINE2*/             "Пакетът не отговаря", // EN: "The pack did not answer" -- = PocketOBI
  /*S_LBL_TRY*/              "Опитай това", // EN: "Try this" -- = PocketOBI
  /*S_CE_TIP1*/              "Натисни LED бутона на пакета", // EN: "Press the pack's LED button"
  /*S_CE_TIP3*/              "Извади и постави пакета", // EN: "Re-seat the pack on the adapter" -- = PocketOBI
  /*S_HINT_TURN_SELECT*/     "Завърти: избор", // EN: "Turn: select" -- = PocketOBI
  /*S_HINT_CLICK_OPEN*/      "Клик: отвори", // EN: "Click: open" -- = PocketOBI
  /*S_HINT_BACK_TOOLS*/      "Назад: инстр.", // EN: "Back: tools" -- = PocketOBI
  /*S_ABOUT_DECODER*/        "Clean-room декодер MultiVolt", // EN: "Clean-room MultiVolt decoder"
  /*S_BUILT*/                "Компилация", // EN: "Built"
  /*S_SET_BRIDGE*/           "Връзка с PC", // EN: "PC bridge" -- = PocketOBI
  /*S_BRIDGE_ALWAYS*/        "ВИНАГИ", // EN: "ALWAYS"
  /*S_BRIDGE_DEMAND*/        "ПРИ НУЖДА", // EN: "ON DEMAND"
  /*S_BRIDGE_ON_PAGE*/       "При нужда", // EN: "On demand"
  /*S_SET_CALIBRATE*/        "Калибрирай тъч", // EN: "Calibrate touch" -- = PocketOBI
  /*S_CAL_TAP*/              "Докосни целта", // EN: "Tap the target" -- = PocketOBI
  /*S_CAL_SAVED*/            "Записано", // EN: "Saved" -- = PocketOBI
  /*S_T_TAP_OPEN*/           "Докосни: отвори", // EN: "Tap: open" -- = PocketOBI
  /*S_T_TAP_BACK*/           "Докосни: назад", // EN: "Tap: back" -- = PocketOBI
  /*S_T_TAP_CONTINUE*/       "Докосни: напред", // EN: "Tap: continue" -- = PocketOBI
  /*S_T_TAP_TOGGLE*/         "Докосни: смени", // EN: "Tap: toggle" -- = PocketOBI
  /*S_T_TAP_BUTTON*/         "Докосни бутон", // EN: "Tap a button" -- = PocketOBI
  /*S_T_TITLE_BACK*/         "Заглавие: назад", // EN: "Title: back" -- = PocketOBI
  /*S_T_EDGES_PAGE*/         "Краища: стр.", // EN: "Edges: page" -- = PocketOBI
  /*S_T_EDGES_SCROLL*/       "Краища: превърт.", // EN: "Edges: scroll"
  /*S_T_CENTRE_ALL*/         "Център: всички", // EN: "Centre: all"
  /*S_T_CENTRE_TOOLS*/       "Център: инструм.", // EN: "Centre: tools"
  /*S_T_CENTRE_BACK*/        "Център: назад", // EN: "Centre: back"
  /*S_NO_FAULT_HIST*/        "ОК, виж лога", // EN: "No fault, see log"
  /*S_SUSPECT_BANKGAP*/      "Дисбаланс на секциите", // EN: "Banks out of balance"
  /*S_ACT_MEASURE_H*/        "Измери клетки секция H", // EN: "Measure bank H cells"
  /*S_RES_RELOCKS_H*/        "Пак заключва: ниска клетка сек. H?", // EN: "Re-locks: a bank H cell may be low"
  /*S_CE_SILENT_W*/          "НЯМА ДАННИ", // EN: "NO DATA"
  /*S_CE_SILENT_L2*/         "Линия T е на ниско ниво", // EN: "T line held low"
  /*S_CE_NOBUS_TIP*/         "Без LED бутон: не се поддържа", // EN: "No LED button: not supported"
  /*S_CE_OLD_W*/             "НЕ СЕ ПОДДЪРЖА", // EN: "NOT SUPPORTED"
  /*S_CE_OLD_L2*/            "По-стар протокол", // EN: "Older pack protocol"
  /*S_CE_OLD_NEXT*/          "Този пакет още не се чете тук", // EN: "This pack is not read here yet"
  /*S_CE_PARTIAL_W*/         "НЕПЪЛНО ЧЕТЕНЕ", // EN: "READ INCOMPLETE" -- = PocketOBI
  /*S_CE_PARTIAL_L2*/        "Има отговор, четенето неуспешно", // EN: "Pack answered, a read failed" -- = PocketOBI
  /*S_CONNECT_MSG*/        "Свързване...", // EN: "Connecting..." -- = PocketOBI
};
static_assert(sizeof(STRTAB_BG) / sizeof(STRTAB_BG[0]) == S_COUNT,
              "strings_bg.h: one entry per StrId, in enum order");
#endif // ENABLE_BG
