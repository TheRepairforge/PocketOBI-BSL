#pragma once
// Russian string column (DECISIONS.md D78, D58: language id 10, the same as PocketOBI's). Compiled when
// ENABLE_RU=1, which defaults to ENABLE_EU: the standard build (EN FR DE ES PL RU BG), not the Asia build.
//
// One entry per StrId, in enum order (a static_assert below checks the count). Each line carries the
// English source as a comment. nullptr = not translated: the UI shows the English string.
//
// UTF-8 Cyrillic, drawn by the narrow text path (narrow_render.h, NARROW_CYRILLIC in glyphs_narrow.h).
// Lines tagged "= PocketOBI" reuse PocketOBI's strings_ru.h word for the same concept (a community
// draft, kmklpd-maker on PocketOBI #37, merged with the maintainers' translation); "= PackScope" reuse
// PackScope's HiKOKI Russian. Every other line is ours. ALL PROVISIONAL (not native-reviewed, checked
// on renders of every screen): a review by a native speaker is wanted. A Cyrillic letter is 2 bytes:
// a string stays under 63 bytes (tools/gen_narrow_glyphs.py --check).
//
// Kept out of strings_i18n.h on purpose: STRTAB stays four-wide (EN/FR/DE/ES) for PackScope's
// catalogue tooling.
#include "strings_i18n.h"

#if ENABLE_RU
const char* const STRTAB_RU[] = {
  /*S_DASHBOARD*/            "Обзор", // EN: "Dashboard"
  /*S_CELLS_BANKS*/          "Ячейки / Секции", // EN: "Cells / Banks"
  /*S_FAULTS*/               "Ошибки", // EN: "Faults" -- = PackScope
  /*S_HEALTHY*/              "ИСПРАВНА", // EN: "HEALTHY" -- = PocketOBI
  /*S_UNLOCK*/               "НУЖНА РАЗБЛОКИРОВКА", // EN: "UNLOCK" -- = PocketOBI (what the pack needs)
  /*S_SUSPECT*/              "ПРОВЕРИТЬ", // EN: "CHECK" -- = PackScope
  /*S_HARDWARE_FIX*/         "ДЕФЕКТ ПЛАТЫ", // EN: "HARDWARE FIX" -- = PocketOBI
  /*S_NO_PACK*/              "НЕТ АКБ", // EN: "NO PACK" -- = PocketOBI
  /*S_PACK*/                 "АКБ", // EN: "Pack" -- = PocketOBI
  /*S_MODEL*/                "Модель", // EN: "Model" -- = PocketOBI
  /*S_TEMP*/                 "Темп", // EN: "Temp" -- = PocketOBI
  /*S_CHARGES*/              "Циклы", // EN: "Charges" -- = PocketOBI
  /*S_VERDICT*/              "Вердикт", // EN: "Verdict"
  /*S_BANK_L*/               "Секция L", // EN: "Bank L" -- = PackScope
  /*S_BANK_H*/               "Секция H", // EN: "Bank H" -- = PackScope
  /*S_TOTAL_ONLY*/           "только итог", // EN: "total only" -- = PackScope
  /*S_DEAD_CELL*/            "МЁРТВАЯ", // EN: "DEAD"
  /*S_SPREAD*/               "Разброс", // EN: "Spread" -- = PocketOBI
  /*S_SUM_OK*/               "сумма ОК", // EN: "sum OK" -- = PackScope
  /*S_SUM_BAD*/              "сумма НЕВЕРНА", // EN: "sum MISMATCH"
  /*S_NO_FAULT*/             "Ошибок нет", // EN: "No fault detected"
  /*S_FAULT_DEAD*/           "Мёртвая ячейка", // EN: "Dead cell" -- = PackScope
  /*S_FAULT_FUSE*/           "Флаг предохр.", // EN: "Fuse flag set"
  /*S_FAULT_OVERCHG*/        "Перезаряд (крит)", // EN: "Over-charge (crit)"
  /*S_FAULT_IMB*/            "Разбаланс ячеек", // EN: "Cell imbalance" -- = PackScope
  /*S_FAULT_LOCK*/           "Блок. (жёсткая)", // EN: "Locked (hard)"
  /*S_FAULT_RELOCK*/         "Повторная блок.", // EN: "Re-locked (reset)"
  /*S_FAULT_SHORT*/          "Внутр. замыкание", // EN: "Internal short"
  /*S_FAULT_SENSOR*/         "Сбой датчика темп.", // EN: "Temp sensor fault" -- = PocketOBI
  /*S_FAULT_CODE*/           "Код ошибки", // EN: "Fault code logged"
  /*S_REPAIR_LOCK*/          "Ложная блок.?", // EN: "False lockout?"
  /*S_REPAIR_OD*/            "Переразряд", // EN: "Over-discharge" -- = PocketOBI
  /*S_SUSPECT_TEMP*/         "Темп. - проверить", // EN: "Temp event - recheck"
  /*S_SUSPECT_CURRENT*/      "Сверхток", // EN: "Over-current event" -- = PackScope
  /*S_SUSPECT_UNBAL*/        "Разбаланс в журн.", // EN: "Unbalance logged"
  /*S_SUSPECT_CHECK*/        "Проверить журнал", // EN: "Check error log"
  /*S_SUSPECT_LOCK*/         "Неизв. блокировка", // EN: "Unknown lock flag"
  /*S_LC_OVERVOLT*/          "Флаг: перенапряжение", // EN: "Over-voltage latch" -- = PackScope
  /*S_LC_CELL*/              "Флаг: сбой ячейки", // EN: "Cell fault latch" -- = PackScope
  /*S_LC_IMBALANCE*/         "Флаг: разбаланс", // EN: "Imbalance latch" -- = PackScope
  /*S_LC_OVERDISCH*/         "Флаг: переразряд", // EN: "Over-discharge latch" -- = PackScope
  /*S_LC_CHARGE*/            "Флаг: зарядка", // EN: "Charge latch" -- = PackScope
  /*S_LC_CURRENT*/           "Флаг: сверхток", // EN: "Over-current latch"
  /*S_LC_THERMAL*/           "Флаг: температура", // EN: "Temperature latch" -- = PackScope
  /*S_FLT_MAKER*/            "Завод. проверка: сбой", // EN: "Maker check: broken"
  /*S_FLT_PACKLOCK*/         "Блокировка АКБ", // EN: "Pack lock active"
  /*S_CTX_CLEARABLE*/        "сним. на стенде", // EN: "bench-cleared" = clearable on the bench (FaultItem.ctx is 28 bytes: PackScope's "снимается на стенде" is 36)
  /*S_SOC_EST*/              "Заряд (оц.)", // EN: "Charge (est.)" -- = PackScope
  /*S_ACT_USE*/              "Готова к работе", // EN: "Ready to use"
  /*S_ACT_UNLOCK*/           "Попробовать сброс", // EN: "Try reset (unlock)"
  /*S_ACT_RECHARGE*/         "Зарядить АКБ", // EN: "Recharge the pack"
  /*S_ACT_INVESTIGATE*/      "Перечитать / журнал", // EN: "Re-read / check log"
  /*S_ACT_REPAIR_SENSOR*/    "Починить датчик", // EN: "Repair temp sensor"
  /*S_ACT_REPLACE_CELL*/     "Заменить ячейки", // EN: "Replace cell group"
  /*S_ACT_REBALANCE*/        "Медленно зарядить", // EN: "Slow-charge, recheck"
  /*S_ACT_CHECK_FUSE*/       "Повтор; есть - вскрыть", // EN: "Re-read; if set, open"
  /*S_ACT_SCRAP*/            "Не подлежит ремонту", // EN: "Likely unrecoverable"
  /*S_RESET_LIKELY*/         "Сброс: должен помочь", // EN: "Reset: should clear" -- = PackScope
  /*S_RESET_NA*/             "Сброс: нет блок.", // EN: "Reset: no lockout"
  /*S_WARN_NORESET*/         "Сброс не поможет", // EN: "Reset won't clear"
  /*S_RESET*/                "СБРОС", // EN: "RESET"
  /*S_RESET_BENCH*/          "Нет в этой сборке", // EN: "Not in this build"
  /*S_RESET_DONE*/           "Блокировка снята", // EN: "Lockout cleared"
  /*S_USAGE*/                "Использование", // EN: "Usage" -- = PackScope
  /*S_CATEGORY*/             "Категория", // EN: "Category" -- = PackScope
  /*S_ID*/                   "ID", // EN: "ID"
  /*S_USES*/                 "Кол-во", // EN: "Uses"
  /*S_NO_USAGE*/             "Нет данных", // EN: "No usage data"
  /*S_SINGLE*/               "одна секция", // EN: "single bank" -- = PackScope
  /*S_DUAL*/                 "две секции", // EN: "dual bank" -- = PackScope
  /*S_FIXTURE*/              "FIXTURE", // EN: "FIXTURE"
  /*S_HINT_TURN*/            "Поворот: Стр.", // EN: "Turn: page" -- = PocketOBI
  /*S_18V*/                  "18V", // EN: "18V"
  /*S_36V*/                  "36V", // EN: "36V"
  /*S_18V_NOM*/              "18 V номинал", // EN: "18 V nominal"
  /*S_36V_NOM*/              "36 V номинал", // EN: "36 V nominal"
  /*S_LAUNCHER_BATTERY*/     "Батарея", // EN: "Battery" -- = PocketOBI
  /*S_LAUNCHER_REPAIR*/      "Ремонт", // EN: "Repair" -- = PocketOBI
  /*S_LAUNCHER_TOOLS*/       "Сервис", // EN: "Tools" -- = PocketOBI
  /*S_LAUNCHER_ABOUT*/       "О приборе", // EN: "About" -- = PocketOBI
  /*S_HINT_BACK*/            "Назад: Меню", // EN: "Back: menu" -- = PocketOBI
  /*S_RESET_LOCKOUT_Q*/      "Снять блок.?", // EN: "Reset lockout?"
  /*S_CMD_SENT*/             "Команда:", // EN: "Command:"
  /*S_CLICK_CONFIRM*/        "Нажать: Подтверд.", // EN: "Click: confirm" -- = PocketOBI
  /*S_TURN_CANCEL*/          "Поворот: Отмена", // EN: "Turn: cancel" -- = PocketOBI
  /*S_HINT_CLICK_CONTINUE*/  "Нажать: Далее", // EN: "Click: continue" -- = PocketOBI
  /*S_RESET_RESULT_HDR*/     "Результат сброса", // EN: "Reset result" -- = PocketOBI
  /*S_BEFORE*/               "До", // EN: "Before" -- = PocketOBI
  /*S_AFTER*/                "После", // EN: "After" -- = PocketOBI
  /*S_LOCKEDV*/              "ЗАБЛОК.", // EN: "LOCKED" -- = PocketOBI
  /*S_OKSTATE*/              "ОК", // EN: "OK" -- = PocketOBI
  /*S_UNCHANGED*/            "Всё ещё блок.", // EN: "Still locked"
  /*S_NO_LOCKOUT*/           "Нечего снимать", // EN: "Nothing to clear"
  /*S_HINT_CLICK_BACK*/      "Нажать: Назад", // EN: "Click: back" -- = PocketOBI
  /*S_TOOL_BRIDGE*/          "Мост с ПК", // EN: "PC Bridge" -- = PocketOBI
  /*S_TOOL_DEBUG*/           "Отладка/дамп", // EN: "Debug / raw" -- = PocketOBI
  /*S_TOOL_SETTINGS*/        "Настройки", // EN: "Settings" -- = PocketOBI
  /*S_SET_FLIP*/             "Поворот экрана", // EN: "Flip screen" -- = PocketOBI
  /*S_SET_LANG*/             "Язык", // EN: "Language" -- = PocketOBI
  /*S_HINT_TOGGLE*/          "Нажать: Измен.", // EN: "Click: toggle" -- = PocketOBI
  /*S_PC_MODE*/              "РЕЖИМ ПК", // EN: "PC MODE"
  /*S_BRIDGE_ALWAYS_ON*/     "Всегда активен", // EN: "Always running"
  /*S_PC_HELP1*/             "Подключите USB к ПК", // EN: "Plug USB into the PC"
  /*S_PC_HELP2*/             "Откройте PackScope", // EN: "Open PackScope"
  /*S_PC_HELP3*/             "ПК.", // EN: "computer."
  /*S_NO_DATA*/              "Нет данных", // EN: "No data"
  /*S_COMM_ERROR_HDR*/       "Ошибка связи", // EN: "Comm error" -- = PocketOBI
  /*S_NO_RESPONSE*/          "Нет ответа", // EN: "No response" -- = PocketOBI
  /*S_CHECK_WIRING*/         "Проверьте провода T/V/LS", // EN: "Check T/V/LS wiring"
  /*S_IDENTITY*/             "Инфо АКБ", // EN: "Identity" -- = PocketOBI
  /*S_SERIAL*/               "Сер. номер", // EN: "Serial"
  /*S_MFG_DATE*/             "Выпущена", // EN: "Produced" -- = PocketOBI
  /*S_UNKNOWNV*/             "?", // EN: "?"
  /*S_SW_VERSION*/           "ВЕРСИЯ ПО", // EN: "SW VERSION"
  /*S_WAKE_TIME*/            "Время активности", // EN: "Wake time" -- = PackScope
  /*S_WORK_36V*/             "Работа 36V", // EN: "Work 36V" -- = PackScope
  /*S_WORK_18_BL*/           "Работа 18V BL", // EN: "Work 18V BL"
  /*S_WORK_18_BRUSH*/        "Работа 18V щёт.", // EN: "Work 18V brush" -- = PackScope
  /*S_HINT_CLICK_TOOLS*/     "Нажать: Инструм.", // EN: "Click: tools"
  /*S_RANK*/                 "#", // EN: "#"
  /*S_HINT_CLICK_ALL*/       "Нажать: Все", // EN: "Click: all"
  /*S_HINT_TURN_SCROLL*/     "Поворот: Прокрут.", // EN: "Turn: scroll"
  /*S_LBL_ACTION*/           "Рекомендация", // EN: "Recommended action"
  /*S_LBL_CONFIDENCE*/       "Шанс сброса", // EN: "Reset confidence"
  /*S_RC_LIKELY_W*/          "Должен помочь", // EN: "Should clear"
  /*S_RC_FUTILE_W*/          "Не поможет", // EN: "Won't clear"
  /*S_RC_NONE_W*/            "Нечего сбрасывать", // EN: "Nothing to reset"
  /*S_RC_LIKELY_WHY*/        "Вероятно, снимаемая блок.", // EN: "Likely-clearable lockout"
  /*S_RC_FUTILE_WHY*/        "Перезаряд: сброс не поможет", // EN: "Over-charge: reset won't fix it"
  /*S_RC_NONE_WHY*/          "Нет флага блокировки", // EN: "No lockout flag set"
  /*S_RC_POSSIBLE_W*/        "Может помочь", // EN: "May clear"
  /*S_RC_POSSIBLE_WHY*/      "Не проверено: может вернуться", // EN: "Not bench-proven: may re-lock"
  /*S_LBL_WHAT*/             "Что происходит", // EN: "What happens" -- = PocketOBI
  /*S_WHAT_LINE1*/           "Снимает лишь флаг блок.", // EN: "Clears only the lockout flag"
  /*S_WHAT_LINE2*/           "До 4 попыток, затем чтение", // EN: "Up to 4 tries, then re-read"
  /*S_BTN_CANCEL*/           "Отмена", // EN: "Cancel" -- = PocketOBI
  /*S_BTN_RESET*/            "Сброс", // EN: "Reset" -- = PocketOBI
  /*S_RESETTING*/            "Идёт сброс", // EN: "Resetting"
  /*S_ATTEMPT*/              "Попытка", // EN: "Attempt"
  /*S_KEEP_PACK*/            "Не отключайте батарею", // EN: "Keep the pack connected" -- = PocketOBI
  /*S_PLEASE_WAIT*/          "Подождите", // EN: "Please wait" -- = PocketOBI
  /*S_RES_CLEARED*/          "ОЧИЩЕНО", // EN: "CLEARED" -- = PocketOBI
  /*S_RES_STILL*/            "НЕ РАЗБЛОКИРОВАНА", // EN: "STILL LOCKED" -- = PocketOBI
  /*S_RES_NONE*/             "НЕТ БЛОКИРОВКИ", // EN: "NO LOCKOUT"
  /*S_RES_NOT_SENT*/         "НЕ ОТПРАВЛЕНО", // EN: "NOT SENT"
  /*S_RES_RELOCKS*/          "Блокируется снова: сбой", // EN: "Re-locks: real fault" -- = PocketOBI
  /*S_LBL_VERDICT_NOW*/      "Вердикт сейчас", // EN: "Verdict now" -- = PocketOBI
  /*S_LBL_NEXT*/             "Следующий шаг", // EN: "Next step"
  /*S_FAM_NONE*/             "Другой код", // EN: "Other code"
  /*S_FAM_OVERCHARGE*/       "Перезаряд", // EN: "Over-charge" -- = PackScope
  /*S_FAM_SHORT*/            "Внутр. замыкание", // EN: "Internal short"
  /*S_FAM_TEMP_SENSOR*/      "Датчик темп.", // EN: "Temp sensor"
  /*S_FAM_OVERCHARGE1*/      "Перезаряд 1", // EN: "Over-charge 1"
  /*S_FAM_OVERCURRENT*/      "Сверхток", // EN: "Over-current" -- = PackScope
  /*S_FAM_HIGH_TEMP*/        "Перегрев", // EN: "High temp" -- = PackScope
  /*S_FAM_UNBALANCE*/        "Разбаланс", // EN: "Unbalance" -- = PackScope
  /*S_FAM_CELL_ABNORMAL*/    "Сбой ячейки", // EN: "Cell abnormal"
  /*S_FAM_SYSTEM*/           "Ошибка датчика", // EN: "Sensor error"
  /*S_FAM_BROKEN*/           "Флаг поломки", // EN: "Broken flag"
  /*S_FAM_OVERDISCHARGE*/    "Переразряд", // EN: "Over-discharge" -- = PocketOBI
  /*S_FAM_PARTIAL*/          "Неполный заряд", // EN: "Partial charge"
  /*S_FLT_CELL_DEAD*/        "Сек. L: ячейка %d мертва", // EN: "Bank L cell %d dead"
  /*S_FLT_FUSE*/             "Флаг предохр.", // EN: "Fuse flag set"
  /*S_FLT_MASK*/             "Маска поломки", // EN: "Broken mask"
  /*S_FLT_HISTORY*/          "История ошибок", // EN: "Error history logged"
  /*S_MORE_FMT*/             "+%d ещё", // EN: "+%d more"
  /*S_CTX_SPREAD*/           "разброс %.2f V", // EN: "spread %.2f V"
  /*S_CTX_NOW*/              "сейчас %d C", // EN: "now %d C"
  /*S_CTX_FIRST_TRIP*/       "1-е срабат.", // EN: "first trip" -- = PackScope
  /*S_TOTAL_CYCLES*/         "всего циклов", // EN: "total cycles"
  /*S_PC_LINKED*/            "ПОДКЛЮЧЁН", // EN: "CONNECTED"
  /*S_PC_WAITING*/           "ОЖИДАНИЕ", // EN: "WAITING"
  /*S_NO_PC_YET*/            "ПК ещё не найден", // EN: "No PC seen yet"
  /*S_LAST_SEEN_FMT*/        "Был %lu с назад", // EN: "Last seen %lus ago"
  /*S_LBL_HOWTO*/            "Инструкция", // EN: "How to" -- = PocketOBI
  /*S_LBL_BRIDGE*/           "Мост", // EN: "Bridge"
  /*S_CE_LINE2*/             "Батарея не отвечает", // EN: "The pack did not answer" -- = PocketOBI
  /*S_LBL_TRY*/              "Что делать", // EN: "Try this" -- = PocketOBI
  /*S_CE_TIP1*/              "Нажмите кнопку LED на АКБ", // EN: "Press the pack's LED button"
  /*S_CE_TIP3*/              "Переставьте АКБ на адаптер", // EN: "Re-seat the pack on the adapter"
  /*S_HINT_TURN_SELECT*/     "Поворот: Выбор", // EN: "Turn: select" -- = PocketOBI
  /*S_HINT_CLICK_OPEN*/      "Нажать: Открыть", // EN: "Click: open" -- = PocketOBI
  /*S_HINT_BACK_TOOLS*/      "Назад: Сервис", // EN: "Back: tools" -- = PocketOBI
  /*S_ABOUT_DECODER*/        "Clean-room декодер MultiVolt", // EN: "Clean-room MultiVolt decoder"
  /*S_BUILT*/                "Сборка", // EN: "Built"
  /*S_SET_BRIDGE*/           "Мост с ПК", // EN: "PC bridge" -- = PocketOBI
  /*S_BRIDGE_ALWAYS*/        "ВСЕГДА", // EN: "ALWAYS"
  /*S_BRIDGE_DEMAND*/        "ПО ЗАПРОСУ", // EN: "ON DEMAND"
  /*S_BRIDGE_ON_PAGE*/       "По запросу", // EN: "On demand"
  /*S_SET_CALIBRATE*/        "Калибровка экрана", // EN: "Calibrate touch" -- = PocketOBI
  /*S_CAL_TAP*/              "Коснитесь цели", // EN: "Tap the target" -- = PocketOBI
  /*S_CAL_SAVED*/            "Сохранено", // EN: "Saved" -- = PocketOBI
  /*S_T_TAP_OPEN*/           "Нажать: Открыть", // EN: "Tap: open" -- = PocketOBI
  /*S_T_TAP_BACK*/           "Нажать: Назад", // EN: "Tap: back" -- = PocketOBI
  /*S_T_TAP_CONTINUE*/       "Нажать: продолжить", // EN: "Tap: continue" -- = PocketOBI
  /*S_T_TAP_TOGGLE*/         "Нажать: Изменить", // EN: "Tap: toggle" -- = PocketOBI
  /*S_T_TAP_BUTTON*/         "Нажмите на кнопку", // EN: "Tap a button" -- = PocketOBI
  /*S_T_TITLE_BACK*/         "Шапка: Назад", // EN: "Title: back" -- = PocketOBI
  /*S_T_EDGES_PAGE*/         "Края: страница", // EN: "Edges: page" -- = PocketOBI
  /*S_T_EDGES_SCROLL*/       "Края: прокрутка", // EN: "Edges: scroll"
  /*S_T_CENTRE_ALL*/         "Центр: все", // EN: "Centre: all"
  /*S_T_CENTRE_TOOLS*/       "Центр: инструм.", // EN: "Centre: tools"
  /*S_T_CENTRE_BACK*/        "Центр: Назад", // EN: "Centre: back"
  /*S_NO_FAULT_HIST*/        "ОК, см. журнал", // EN: "No fault, see log"
  /*S_SUSPECT_BANKGAP*/      "Разбаланс секций", // EN: "Banks out of balance"
  /*S_ACT_MEASURE_H*/        "Измерить ячейки секции H", // EN: "Measure bank H cells"
  /*S_RES_RELOCKS_H*/        "Снова блок.: низкая ячейка секции H?", // EN: "Re-locks: a bank H cell may be low"
  /*S_CE_SILENT_W*/          "НЕТ ДАННЫХ", // EN: "NO DATA"
  /*S_CE_SILENT_L2*/         "Линия T на низком уровне", // EN: "T line held low"
  /*S_CE_NOBUS_TIP*/         "Без кнопки LED: не поддерживается", // EN: "No LED button: not supported"
  /*S_CE_OLD_W*/             "НЕ ПОДДЕРЖИВАЕТСЯ", // EN: "NOT SUPPORTED"
  /*S_CE_OLD_L2*/            "Старый протокол АКБ", // EN: "Older pack protocol"
  /*S_CE_OLD_NEXT*/          "АКБ пока не читается", // EN: "This pack is not read here yet"
  /*S_CE_PARTIAL_W*/         "НЕПОЛНОЕ ЧТЕНИЕ", // EN: "READ INCOMPLETE" -- = PocketOBI
  /*S_CE_PARTIAL_L2*/        "Ответ есть, чтение не удалось", // EN: "Pack answered, a read failed" -- = PocketOBI
  /*S_CONNECT_MSG*/        "Соединение...", // EN: "Connecting..." -- = PocketOBI
};
static_assert(sizeof(STRTAB_RU) / sizeof(STRTAB_RU[0]) == S_COUNT,
              "strings_ru.h: one entry per StrId, in enum order");
#endif // ENABLE_RU
