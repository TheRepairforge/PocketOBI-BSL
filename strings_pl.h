#pragma once
// Polish string column (DECISIONS.md D77, D58: language id 9, the same as PocketOBI's). Compiled when
// ENABLE_PL=1, which defaults to ENABLE_EU: the standard build (EN FR DE ES PL RU BG), not the Asia build.
//
// One entry per StrId, in enum order (a static_assert below checks the count). Each line carries the
// English source as a comment. nullptr = not translated: the UI shows the English string.
//
// UTF-8 with the Polish diacritics, drawn by the narrow text path (narrow_render.h). Lines tagged
// "= PocketOBI" reuse PocketOBI's strings_pl.h word for the same concept (shell, hints, verdict words);
// "= PackScope" reuse PackScope's HiKOKI Polish. Every other line is ours. ALL PROVISIONAL (machine
// translation by the maintainers, checked on renders of every screen, not native-reviewed): a review by
// a native speaker is wanted. A string stays under 63 bytes (an accented letter is 2 bytes).
//
// Kept out of strings_i18n.h on purpose: STRTAB stays four-wide (EN/FR/DE/ES) for PackScope's
// catalogue tooling.
#include "strings_i18n.h"

#if ENABLE_PL
const char* const STRTAB_PL[] = {
  /*S_DASHBOARD*/            "Przegląd", // EN: "Dashboard"
  /*S_CELLS_BANKS*/          "Ogniwa / Banki", // EN: "Cells / Banks"
  /*S_FAULTS*/               "Usterki", // EN: "Faults" -- = PackScope
  /*S_HEALTHY*/              "SPRAWNA", // EN: "HEALTHY" -- = PocketOBI
  /*S_UNLOCK*/               "ODBLOKUJ", // EN: "UNLOCK" -- = PocketOBI
  /*S_SUSPECT*/              "SPRAWDŹ", // EN: "CHECK" -- = PackScope
  /*S_HARDWARE_FIX*/         "NAPRAWA SPRZ.", // EN: "HARDWARE FIX" -- = PocketOBI
  /*S_NO_PACK*/              "BRAK AKUM.", // EN: "NO PACK" -- = PocketOBI
  /*S_PACK*/                 "Aku", // EN: "Pack" -- = PocketOBI
  /*S_MODEL*/                "Model", // EN: "Model"
  /*S_TEMP*/                 "Temp", // EN: "Temp"
  /*S_CHARGES*/              "Cykle", // EN: "Charges" -- = PocketOBI
  /*S_VERDICT*/              "Werdykt", // EN: "Verdict"
  /*S_BANK_L*/               "Bank L", // EN: "Bank L" -- = PackScope
  /*S_BANK_H*/               "Bank H", // EN: "Bank H" -- = PackScope
  /*S_TOTAL_ONLY*/           "tylko suma", // EN: "total only" -- = PackScope
  /*S_DEAD_CELL*/            "MARTWE", // EN: "DEAD" -- = PackScope
  /*S_SPREAD*/               "Rozrzut", // EN: "Spread"
  /*S_SUM_OK*/               "suma OK", // EN: "sum OK" -- = PackScope
  /*S_SUM_BAD*/              "suma ZŁA", // EN: "sum MISMATCH"
  /*S_NO_FAULT*/             "Brak usterek", // EN: "No fault detected"
  /*S_FAULT_DEAD*/           "Martwe ogniwo", // EN: "Dead cell" -- = PackScope
  /*S_FAULT_FUSE*/           "Flaga bezpiecz.", // EN: "Fuse flag set"
  /*S_FAULT_OVERCHG*/        "Przeład. (kryt.)", // EN: "Over-charge (crit)"
  /*S_FAULT_IMB*/            "Nierównowaga", // EN: "Cell imbalance"
  /*S_FAULT_LOCK*/           "Blokada (trwała)", // EN: "Locked (hard)"
  /*S_FAULT_RELOCK*/         "Znów blokada", // EN: "Re-locked (reset)"
  /*S_FAULT_SHORT*/          "Zwarcie wewn.", // EN: "Internal short"
  /*S_FAULT_SENSOR*/         "Błąd czujn. temp", // EN: "Temp sensor fault"
  /*S_FAULT_CODE*/           "Kod błędu", // EN: "Fault code logged"
  /*S_REPAIR_LOCK*/          "Fałsz. blokada?", // EN: "False lockout?"
  /*S_REPAIR_OD*/            "Głębokie rozł.", // EN: "Over-discharge" -- = PocketOBI
  /*S_SUSPECT_TEMP*/         "Temp - sprawdź", // EN: "Temp event - recheck"
  /*S_SUSPECT_CURRENT*/      "Przetężenie", // EN: "Over-current event"
  /*S_SUSPECT_UNBAL*/        "Nierównow. log", // EN: "Unbalance logged"
  /*S_SUSPECT_CHECK*/        "Sprawdź dziennik", // EN: "Check error log"
  /*S_SUSPECT_LOCK*/         "Nieznana blokada", // EN: "Unknown lock flag"
  /*S_LC_OVERVOLT*/          "Blokada: przepięcie", // EN: "Over-voltage latch" -- = PackScope
  /*S_LC_CELL*/              "Blokada: ogniwo", // EN: "Cell fault latch"
  /*S_LC_IMBALANCE*/         "Blokada: nierówn.", // EN: "Imbalance latch"
  /*S_LC_OVERDISCH*/         "Blokada: rozład.", // EN: "Over-discharge latch"
  /*S_LC_CHARGE*/            "Blokada ładowania", // EN: "Charge latch" -- = PackScope
  /*S_LC_CURRENT*/           "Blokada: przetęż.", // EN: "Over-current latch"
  /*S_LC_THERMAL*/           "Blokada: temp.", // EN: "Temperature latch"
  /*S_FLT_MAKER*/            "Kontrola prod.: błąd", // EN: "Maker check: broken"
  /*S_FLT_PACKLOCK*/         "Blokada aku aktywna", // EN: "Pack lock active"
  /*S_CTX_CLEARABLE*/        "kasowalne na stole", // EN: "bench-cleared" -- = PackScope
  /*S_SOC_EST*/              "Naład. (szac)", // EN: "Charge (est.)" -- PackScope "Naład. (szac.)", shortened for the 100 % caption
  /*S_ACT_USE*/              "Gotowy do użycia", // EN: "Ready to use" -- = PackScope
  /*S_ACT_UNLOCK*/           "Spróbuj resetu", // EN: "Try reset (unlock)"
  /*S_ACT_RECHARGE*/         "Naładuj akumulator", // EN: "Recharge the pack" -- = PackScope
  /*S_ACT_INVESTIGATE*/      "Odczyt / dziennik", // EN: "Re-read / check log"
  /*S_ACT_REPAIR_SENSOR*/    "Napraw czujnik", // EN: "Repair temp sensor"
  /*S_ACT_REPLACE_CELL*/     "Wymień ogniwa", // EN: "Replace cell group"
  /*S_ACT_REBALANCE*/        "Ładuj powoli", // EN: "Slow-charge, recheck"
  /*S_ACT_CHECK_FUSE*/       "Ponów; jest - otwórz", // EN: "Re-read; if set, open"
  /*S_ACT_SCRAP*/            "Nie do odzyskania", // EN: "Likely unrecoverable"
  /*S_RESET_LIKELY*/         "Reset: zadziała", // EN: "Reset: should clear"
  /*S_RESET_NA*/             "Reset: brak blokady", // EN: "Reset: no lockout"
  /*S_WARN_NORESET*/         "Reset nie pomoże", // EN: "Reset won't clear"
  /*S_RESET*/                "RESET", // EN: "RESET"
  /*S_RESET_BENCH*/          "Brak w tej wersji", // EN: "Not in this build"
  /*S_RESET_DONE*/           "Blokada skasowana", // EN: "Lockout cleared"
  /*S_USAGE*/                "Użycie", // EN: "Usage" -- = PackScope
  /*S_CATEGORY*/             "Kategoria", // EN: "Category" -- = PackScope
  /*S_ID*/                   "ID", // EN: "ID"
  /*S_USES*/                 "Użycia", // EN: "Uses" -- = PackScope
  /*S_NO_USAGE*/             "Brak danych", // EN: "No usage data"
  /*S_SINGLE*/               "jeden bank", // EN: "single bank"
  /*S_DUAL*/                 "dwa banki", // EN: "dual bank"
  /*S_FIXTURE*/              "FIXTURE", // EN: "FIXTURE"
  /*S_HINT_TURN*/            "Obrót: strona", // EN: "Turn: page" -- = PocketOBI
  /*S_18V*/                  "18V", // EN: "18V"
  /*S_36V*/                  "36V", // EN: "36V"
  /*S_18V_NOM*/              "18 V nominalnie", // EN: "18 V nominal"
  /*S_36V_NOM*/              "36 V nominalnie", // EN: "36 V nominal"
  /*S_LAUNCHER_BATTERY*/     "Bateria", // EN: "Battery" -- = PocketOBI
  /*S_LAUNCHER_REPAIR*/      "Naprawa", // EN: "Repair" -- = PocketOBI
  /*S_LAUNCHER_TOOLS*/       "Narzędzia", // EN: "Tools" -- = PocketOBI
  /*S_LAUNCHER_ABOUT*/       "Info", // EN: "About" -- = PocketOBI
  /*S_HINT_BACK*/            "Wstecz: menu", // EN: "Back: menu" -- = PocketOBI
  /*S_RESET_LOCKOUT_Q*/      "Kasować blokadę?", // EN: "Reset lockout?"
  /*S_CMD_SENT*/             "Polecenie:", // EN: "Command:"
  /*S_CLICK_CONFIRM*/        "Klik: potwierdź", // EN: "Click: confirm" -- = PocketOBI
  /*S_TURN_CANCEL*/          "Obrót: anuluj", // EN: "Turn: cancel" -- = PocketOBI
  /*S_HINT_CLICK_CONTINUE*/  "Klik: dalej", // EN: "Click: continue" -- = PocketOBI
  /*S_RESET_RESULT_HDR*/     "Wynik kasowania", // EN: "Reset result" -- = PocketOBI
  /*S_BEFORE*/               "Przed", // EN: "Before" -- = PocketOBI
  /*S_AFTER*/                "Po", // EN: "After" -- = PocketOBI
  /*S_LOCKEDV*/              "BLOKADA", // EN: "LOCKED" -- = PocketOBI
  /*S_OKSTATE*/              "OK", // EN: "OK" -- = PocketOBI
  /*S_UNCHANGED*/            "Nadal blokada", // EN: "Still locked"
  /*S_NO_LOCKOUT*/           "Nic do kasowania", // EN: "Nothing to clear"
  /*S_HINT_CLICK_BACK*/      "Klik: wstecz", // EN: "Click: back" -- = PocketOBI
  /*S_TOOL_BRIDGE*/          "Most PC", // EN: "PC Bridge" -- = PocketOBI
  /*S_TOOL_DEBUG*/           "Debug/surowe", // EN: "Debug / raw" -- = PocketOBI
  /*S_TOOL_SETTINGS*/        "Ustawienia", // EN: "Settings" -- = PocketOBI
  /*S_SET_FLIP*/             "Obróć ekran", // EN: "Flip screen" -- = PocketOBI
  /*S_SET_LANG*/             "Język", // EN: "Language" -- = PocketOBI
  /*S_HINT_TOGGLE*/          "Klik: zmiana", // EN: "Click: toggle" -- = PocketOBI
  /*S_PC_MODE*/              "TRYB PC", // EN: "PC MODE"
  /*S_BRIDGE_ALWAYS_ON*/     "Zawsze aktywny", // EN: "Always running"
  /*S_PC_HELP1*/             "Podłącz USB do PC", // EN: "Plug USB into the PC"
  /*S_PC_HELP2*/             "Otwórz PackScope", // EN: "Open PackScope"
  /*S_PC_HELP3*/             "komputer.", // EN: "computer."
  /*S_NO_DATA*/              "Brak danych", // EN: "No data"
  /*S_COMM_ERROR_HDR*/       "Błąd łącza", // EN: "Comm error" -- = PocketOBI
  /*S_NO_RESPONSE*/          "Brak odpowiedzi", // EN: "No response" -- = PocketOBI
  /*S_CHECK_WIRING*/         "Sprawdź przewody T/V/LS", // EN: "Check T/V/LS wiring"
  /*S_IDENTITY*/             "Tożsamość", // EN: "Identity" -- = PocketOBI
  /*S_SERIAL*/               "Nr seryjny", // EN: "Serial"
  /*S_MFG_DATE*/             "Produkcja", // EN: "Produced" -- = PocketOBI
  /*S_UNKNOWNV*/             "?", // EN: "?"
  /*S_SW_VERSION*/           "WERSJA SW", // EN: "SW VERSION"
  /*S_WAKE_TIME*/            "Czas wybudzenia", // EN: "Wake time" -- = PackScope
  /*S_WORK_36V*/             "Praca 36V", // EN: "Work 36V" -- = PackScope
  /*S_WORK_18_BL*/           "Praca 18V BL", // EN: "Work 18V BL"
  /*S_WORK_18_BRUSH*/        "Praca 18V szczot.", // EN: "Work 18V brush"
  /*S_HINT_CLICK_TOOLS*/     "Klik: narzędzia", // EN: "Click: tools"
  /*S_RANK*/                 "#", // EN: "#"
  /*S_HINT_CLICK_ALL*/       "Klik: wszystko", // EN: "Click: all"
  /*S_HINT_TURN_SCROLL*/     "Obrót: przewiń", // EN: "Turn: scroll"
  /*S_LBL_ACTION*/           "Zalecane działanie", // EN: "Recommended action"
  /*S_LBL_CONFIDENCE*/       "Szansa resetu", // EN: "Reset confidence"
  /*S_RC_LIKELY_W*/          "Powinno pomóc", // EN: "Should clear"
  /*S_RC_FUTILE_W*/          "Nie pomoże", // EN: "Won't clear"
  /*S_RC_NONE_W*/            "Nic do resetu", // EN: "Nothing to reset"
  /*S_RC_LIKELY_WHY*/        "Blokada prawdop. kasowalna", // EN: "Likely-clearable lockout"
  /*S_RC_FUTILE_WHY*/        "Przeład.: reset nie pomoże", // EN: "Over-charge: reset won't fix it"
  /*S_RC_NONE_WHY*/          "Brak flagi blokady", // EN: "No lockout flag set"
  /*S_RC_POSSIBLE_W*/        "Może pomóc", // EN: "May clear"
  /*S_RC_POSSIBLE_WHY*/      "Niesprawdzone: może wrócić", // EN: "Not bench-proven: may re-lock"
  /*S_LBL_WHAT*/             "Co się dzieje", // EN: "What happens" -- = PocketOBI
  /*S_WHAT_LINE1*/           "Kasuje tylko flagę blokady", // EN: "Clears only the lockout flag"
  /*S_WHAT_LINE2*/           "Do 4 prób, potem odczyt", // EN: "Up to 4 tries, then re-read"
  /*S_BTN_CANCEL*/           "Anuluj", // EN: "Cancel" -- = PocketOBI
  /*S_BTN_RESET*/            "Reset", // EN: "Reset" -- = PocketOBI
  /*S_RESETTING*/            "Resetowanie", // EN: "Resetting"
  /*S_ATTEMPT*/              "Próba", // EN: "Attempt"
  /*S_KEEP_PACK*/            "Nie odłączaj akumulatora", // EN: "Keep the pack connected" -- = PocketOBI
  /*S_PLEASE_WAIT*/          "Czekaj", // EN: "Please wait" -- = PocketOBI
  /*S_RES_CLEARED*/          "SKASOWANO", // EN: "CLEARED" -- = PocketOBI
  /*S_RES_STILL*/            "NADAL ZABLOK.", // EN: "STILL LOCKED" -- = PocketOBI
  /*S_RES_NONE*/             "BRAK BLOKADY", // EN: "NO LOCKOUT"
  /*S_RES_NOT_SENT*/         "NIE WYSŁANO", // EN: "NOT SENT"
  /*S_RES_RELOCKS*/          "Znów blokuje: realny błąd", // EN: "Re-locks: real fault" -- = PocketOBI
  /*S_LBL_VERDICT_NOW*/      "Werdykt teraz", // EN: "Verdict now" -- = PocketOBI
  /*S_LBL_NEXT*/             "Następny krok", // EN: "Next step"
  /*S_FAM_NONE*/             "Inny kod", // EN: "Other code"
  /*S_FAM_OVERCHARGE*/       "Przeładowanie", // EN: "Over-charge" -- = PackScope
  /*S_FAM_SHORT*/            "Zwarcie wewn.", // EN: "Internal short"
  /*S_FAM_TEMP_SENSOR*/      "Czujnik temp.", // EN: "Temp sensor"
  /*S_FAM_OVERCHARGE1*/      "Przeładowanie 1", // EN: "Over-charge 1"
  /*S_FAM_OVERCURRENT*/      "Przetężenie", // EN: "Over-current" -- = PackScope
  /*S_FAM_HIGH_TEMP*/        "Przegrzanie", // EN: "High temp" -- = PackScope
  /*S_FAM_UNBALANCE*/        "Nierównowaga", // EN: "Unbalance" -- = PackScope
  /*S_FAM_CELL_ABNORMAL*/    "Ogniwo nieprawid.", // EN: "Cell abnormal"
  /*S_FAM_SYSTEM*/           "Błąd czujnika", // EN: "Sensor error"
  /*S_FAM_BROKEN*/           "Flaga usterki", // EN: "Broken flag"
  /*S_FAM_OVERDISCHARGE*/    "Głębokie rozł.", // EN: "Over-discharge" -- = PocketOBI
  /*S_FAM_PARTIAL*/          "Częściowe ładow.", // EN: "Partial charge"
  /*S_FLT_CELL_DEAD*/        "Bank L ogniwo %d martwe", // EN: "Bank L cell %d dead"
  /*S_FLT_FUSE*/             "Flaga bezpiecz.", // EN: "Fuse flag set"
  /*S_FLT_MASK*/             "Maska usterki", // EN: "Broken mask"
  /*S_FLT_HISTORY*/          "Historia błędów", // EN: "Error history logged"
  /*S_MORE_FMT*/             "+%d więcej", // EN: "+%d more"
  /*S_CTX_SPREAD*/           "rozrzut %.2f V", // EN: "spread %.2f V"
  /*S_CTX_NOW*/              "teraz %d C", // EN: "now %d C"
  /*S_CTX_FIRST_TRIP*/       "1. zadziałanie", // EN: "first trip" -- = PackScope
  /*S_TOTAL_CYCLES*/         "cykli łącznie", // EN: "total cycles"
  /*S_PC_LINKED*/            "POŁĄCZONO", // EN: "CONNECTED"
  /*S_PC_WAITING*/           "CZEKA", // EN: "WAITING"
  /*S_NO_PC_YET*/            "Jeszcze bez PC", // EN: "No PC seen yet"
  /*S_LAST_SEEN_FMT*/        "Ostatnio %lus temu", // EN: "Last seen %lus ago"
  /*S_LBL_HOWTO*/            "Jak używać", // EN: "How to" -- = PocketOBI
  /*S_LBL_BRIDGE*/           "Most", // EN: "Bridge"
  /*S_CE_LINE2*/             "Akumulator nie odpowiada", // EN: "The pack did not answer" -- = PocketOBI
  /*S_LBL_TRY*/              "Spróbuj", // EN: "Try this" -- = PocketOBI
  /*S_CE_TIP1*/              "Naciśnij przycisk LED", // EN: "Press the pack's LED button"
  /*S_CE_TIP3*/              "Włóż akumulator ponownie do adaptera", // EN: "Re-seat the pack on the adapter"
  /*S_HINT_TURN_SELECT*/     "Obrót: wybór", // EN: "Turn: select" -- = PocketOBI
  /*S_HINT_CLICK_OPEN*/      "Klik: otwórz", // EN: "Click: open" -- = PocketOBI
  /*S_HINT_BACK_TOOLS*/      "Wstecz: narz.", // EN: "Back: tools" -- = PocketOBI
  /*S_ABOUT_DECODER*/        "Dekoder MultiVolt clean-room", // EN: "Clean-room MultiVolt decoder"
  /*S_BUILT*/                "Kompilacja", // EN: "Built"
  /*S_SET_BRIDGE*/           "Most PC", // EN: "PC bridge" -- = PocketOBI
  /*S_BRIDGE_ALWAYS*/        "ZAWSZE", // EN: "ALWAYS"
  /*S_BRIDGE_DEMAND*/        "NA ŻĄDANIE", // EN: "ON DEMAND"
  /*S_BRIDGE_ON_PAGE*/       "Na żądanie", // EN: "On demand"
  /*S_SET_CALIBRATE*/        "Kalibracja dotyku", // EN: "Calibrate touch" -- = PocketOBI
  /*S_CAL_TAP*/              "Dotknij cel", // EN: "Tap the target" -- = PocketOBI
  /*S_CAL_SAVED*/            "Zapisano", // EN: "Saved" -- = PocketOBI
  /*S_T_TAP_OPEN*/           "Dotyk: otwórz", // EN: "Tap: open" -- = PocketOBI
  /*S_T_TAP_BACK*/           "Dotyk: wstecz", // EN: "Tap: back" -- = PocketOBI
  /*S_T_TAP_CONTINUE*/       "Dotyk: dalej", // EN: "Tap: continue" -- = PocketOBI
  /*S_T_TAP_TOGGLE*/         "Dotyk: zmiana", // EN: "Tap: toggle" -- = PocketOBI
  /*S_T_TAP_BUTTON*/         "Dotknij przycisk", // EN: "Tap a button" -- = PocketOBI
  /*S_T_TITLE_BACK*/         "Tytuł: wstecz", // EN: "Title: back" -- = PocketOBI
  /*S_T_EDGES_PAGE*/         "Brzegi: strona", // EN: "Edges: page" -- = PocketOBI
  /*S_T_EDGES_SCROLL*/       "Brzegi: przewiń", // EN: "Edges: scroll"
  /*S_T_CENTRE_ALL*/         "Środek: wszystko", // EN: "Centre: all"
  /*S_T_CENTRE_TOOLS*/       "Środek: narzędzia", // EN: "Centre: tools"
  /*S_T_CENTRE_BACK*/        "Środek: wstecz", // EN: "Centre: back"
  /*S_NO_FAULT_HIST*/        "OK, patrz dziennik", // EN: "No fault, see log"
  /*S_SUSPECT_BANKGAP*/      "Banki niezrównoważone", // EN: "Banks out of balance"
  /*S_ACT_MEASURE_H*/        "Zmierz ogniwa banku H", // EN: "Measure bank H cells"
  /*S_RES_RELOCKS_H*/        "Znów blokuje: niskie ogniwo banku H?", // EN: "Re-locks: a bank H cell may be low"
  /*S_CE_SILENT_W*/          "BRAK DANYCH", // EN: "NO DATA"
  /*S_CE_SILENT_L2*/         "Linia T w stanie niskim", // EN: "T line held low"
  /*S_CE_NOBUS_TIP*/         "Bez przycisku LED: nieobsługiwany", // EN: "No LED button: not supported"
  /*S_CE_OLD_W*/             "NIEOBSŁUGIWANY", // EN: "NOT SUPPORTED"
  /*S_CE_OLD_L2*/            "Starszy protokół", // EN: "Older pack protocol"
  /*S_CE_OLD_NEXT*/          "Ten typ nie jest jeszcze czytany", // EN: "This pack is not read here yet"
  /*S_CE_PARTIAL_W*/         "NIEPEŁNY ODCZYT", // EN: "READ INCOMPLETE" -- = PocketOBI
  /*S_CE_PARTIAL_L2*/        "Odpowiedź jest, odczyt nieudany", // EN: "Pack answered, a read failed" -- = PocketOBI
  /*S_CONNECT_MSG*/        "Łączenie...", // EN: "Connecting..." -- = PocketOBI
};
static_assert(sizeof(STRTAB_PL) / sizeof(STRTAB_PL[0]) == S_COUNT,
              "strings_pl.h: one entry per StrId, in enum order");
#endif // ENABLE_PL
