#pragma once
// Traditional Chinese (Taiwan) string column (DECISIONS.md D72). Compiled only when ENABLE_ZH_TW=1 (the Asia build).
//
// One entry per StrId, in enum order (a static_assert below checks the count). Each
// line carries the English source as a comment so a translator does not have to open
// strings_i18n.h. nullptr = not translated: the UI shows the English string. The Debug,
// PC Bridge and About screens stay English on purpose (D33), so their own strings are nullptr.
//
// Wording shared with PocketOBI's strings_zh_tw.h (a native speaker, PocketOBI issue #38) is
// reused as the contributor wrote it (D72 pt 3), including their 充電器 for the adapter. Lines tagged "OURS,
// provisional" are BSL-only strings with no PocketOBI counterpart, written by us: they need a
// native reviewer.
//
// Kept out of strings_i18n.h on purpose: STRTAB stays four-wide (EN/FR/DE/ES) for PackScope's
// catalogue tooling.
//
// Every non-ASCII character used here needs a glyph in glyphs_zh_tw.h. After editing this
// file, regenerate it from the private root:
//   python PocketOBI/tools/gen_cjk_glyphs.py --tree PocketOBI-BSL --lang zh_tw
// A character with no glyph draws as a hollow box on the device. A string longer than 63
// bytes does not fit the firmware's text buffers (the generator refuses it).
#include "strings_i18n.h"

#if ENABLE_ZH_TW
const char* const STRTAB_ZH_TW[] = {
  /*S_DASHBOARD*/            "儀表板", // EN: "Dashboard" -- OURS, provisional
  /*S_CELLS_BANKS*/          "電芯 / 組", // EN: "Cells / Banks" -- OURS, provisional
  /*S_FAULTS*/               "故障", // EN: "Faults" -- = PocketOBI S_FAULTV
  /*S_HEALTHY*/              "狀態良好", // EN: "HEALTHY"
  /*S_UNLOCK*/               "解鎖", // EN: "UNLOCK"
  /*S_SUSPECT*/              "需檢查", // EN: "CHECK" -- OURS, provisional
  /*S_HARDWARE_FIX*/         "電路板修復", // EN: "HARDWARE FIX"
  /*S_NO_PACK*/              "未檢測到電池", // EN: "NO PACK"
  /*S_PACK*/                 "電池組", // EN: "Pack"
  /*S_MODEL*/                "型號", // EN: "Model"
  /*S_TEMP*/                 "溫度", // EN: "Temp"
  /*S_CHARGES*/              "充電次數", // EN: "Charges"
  /*S_VERDICT*/              "判定", // EN: "Verdict" -- OURS, provisional
  /*S_BANK_L*/               "L 組", // EN: "Bank L" -- OURS, provisional
  /*S_BANK_H*/               "H 組", // EN: "Bank H" -- OURS, provisional
  /*S_TOTAL_ONLY*/           "僅總電壓", // EN: "total only" -- OURS, provisional
  /*S_DEAD_CELL*/            "異常", // EN: "DEAD" -- = PocketOBI S_BADV
  /*S_SPREAD*/               "壓差", // EN: "Spread" -- OURS, provisional
  /*S_SUM_OK*/               "總和正常", // EN: "sum OK" -- OURS, provisional
  /*S_SUM_BAD*/              "總和不符", // EN: "sum MISMATCH" -- OURS, provisional
  /*S_NO_FAULT*/             "未檢測到故障", // EN: "No fault detected" -- OURS, provisional
  /*S_FAULT_DEAD*/           "電芯損壞", // EN: "Dead cell" -- OURS, provisional
  /*S_FAULT_FUSE*/ "保險絲旗標", // EN: "Fuse flag set" -- OURS, provisional
  /*S_FAULT_OVERCHG*/        "過充電（嚴重）", // EN: "Over-charge (crit)" -- OURS, provisional
  /*S_FAULT_IMB*/            "電芯不均衡", // EN: "Cell imbalance" -- = PocketOBI S_HW_IMB
  /*S_FAULT_LOCK*/           "已鎖定（硬鎖）", // EN: "Locked (hard)" -- OURS, provisional
  /*S_FAULT_RELOCK*/         "重設後再次鎖定", // EN: "Re-locked (reset)" -- OURS, provisional
  /*S_FAULT_SHORT*/          "內部短路", // EN: "Internal short" -- OURS, provisional
  /*S_FAULT_SENSOR*/         "溫度感測器故障", // EN: "Temp sensor fault" -- OURS, provisional
  /*S_FAULT_CODE*/           "已記錄故障碼", // EN: "Fault code logged" -- OURS, provisional
  /*S_REPAIR_LOCK*/          "誤鎖定？", // EN: "False lockout?" -- OURS, provisional
  /*S_REPAIR_OD*/            "過放電", // EN: "Over-discharge" -- = PocketOBI S_OVERDISCHARGE
  /*S_SUSPECT_TEMP*/         "溫度事件，請複查", // EN: "Temp event - recheck" -- OURS, provisional
  /*S_SUSPECT_CURRENT*/      "過電流事件", // EN: "Over-current event" -- OURS, provisional
  /*S_SUSPECT_UNBAL*/        "已記錄不均衡", // EN: "Unbalance logged" -- OURS, provisional
  /*S_SUSPECT_CHECK*/        "檢查錯誤記錄", // EN: "Check error log" -- OURS, provisional
  /*S_SUSPECT_LOCK*/         "未知鎖定", // EN: "Unknown lock flag" -- OURS, provisional
  /*S_LC_OVERVOLT*/ "過壓鎖存", // EN: "Over-voltage latch" -- OURS, provisional
  /*S_LC_CELL*/ "電芯故障鎖存", // EN: "Cell fault latch" -- OURS, provisional
  /*S_LC_IMBALANCE*/ "不均衡鎖存", // EN: "Imbalance latch" -- OURS, provisional
  /*S_LC_OVERDISCH*/ "過放電鎖存", // EN: "Over-discharge latch" -- OURS, provisional
  /*S_LC_CHARGE*/ "充電鎖存", // EN: "Charge latch" -- OURS, provisional
  /*S_LC_CURRENT*/ "過電流鎖存", // EN: "Over-current latch" -- OURS, provisional
  /*S_LC_THERMAL*/ "溫度鎖存", // EN: "Temperature latch" -- OURS, provisional
  /*S_FLT_MAKER*/ "廠商判定：故障", // EN: "Maker check: broken" -- OURS, provisional
  /*S_FLT_PACKLOCK*/ "電池鎖定生效", // EN: "Pack lock active" -- OURS, provisional
  /*S_CTX_CLEARABLE*/ "台架已清除", // EN: "bench-cleared" -- OURS, provisional
  /*S_SOC_EST*/ "電量（估算）", // EN: "Charge (est.)" -- OURS, provisional
  /*S_ACT_USE*/              "可以使用", // EN: "Ready to use" -- OURS, provisional
  /*S_ACT_UNLOCK*/           "嘗試重設（解鎖）", // EN: "Try reset (unlock)" -- OURS, provisional
  /*S_ACT_RECHARGE*/         "為電池充電", // EN: "Recharge the pack" -- OURS, provisional
  /*S_ACT_INVESTIGATE*/      "重新讀取 / 查看記錄", // EN: "Re-read / check log" -- OURS, provisional
  /*S_ACT_REPAIR_SENSOR*/    "維修溫度感測器", // EN: "Repair temp sensor" -- OURS, provisional
  /*S_ACT_REPLACE_CELL*/     "更換電芯組", // EN: "Replace cell group" -- OURS, provisional
  /*S_ACT_REBALANCE*/        "緩慢充電後複查", // EN: "Slow-charge, recheck" -- OURS, provisional
  /*S_ACT_CHECK_FUSE*/       "重新讀取；仍在則拆開", // EN: "Re-read; if set, open" -- OURS, provisional
  /*S_ACT_SCRAP*/            "可能無法修復", // EN: "Likely unrecoverable" -- OURS, provisional
  /*S_RESET_LIKELY*/         "重設：應可清除", // EN: "Reset: should clear" -- OURS, provisional
  /*S_RESET_NA*/             "重設：未鎖定", // EN: "Reset: no lockout" -- OURS, provisional
  /*S_WARN_NORESET*/         "重設無法清除", // EN: "Reset won't clear" -- OURS, provisional
  /*S_RESET*/                "重設", // EN: "RESET" -- = PocketOBI S_BTN_RESET
  /*S_RESET_BENCH*/          "此版本未啟用", // EN: "Not in this build" -- OURS, provisional
  /*S_RESET_DONE*/           "已解鎖", // EN: "Lockout cleared" -- = PocketOBI S_W_UNLOCKED
  /*S_USAGE*/                "使用記錄", // EN: "Usage" -- OURS, provisional
  /*S_CATEGORY*/             "類別", // EN: "Category" -- OURS, provisional
  /*S_ID*/                   "ID", // EN: "ID"
  /*S_USES*/                 "次數", // EN: "Uses" -- OURS, provisional
  /*S_NO_USAGE*/             "無使用數據", // EN: "No usage data" -- OURS, provisional
  /*S_SINGLE*/               "單組", // EN: "single bank" -- OURS, provisional
  /*S_DUAL*/                 "雙組", // EN: "dual bank" -- OURS, provisional
  /*S_FIXTURE*/              "FIXTURE", // EN: "FIXTURE"
  /*S_HINT_TURN*/            "旋轉：翻頁", // EN: "Turn: page" -- = PocketOBI S_H_TURN_PAGE
  /*S_18V*/                  "18V", // EN: "18V"
  /*S_36V*/                  "36V", // EN: "36V"
  /*S_18V_NOM*/              "標稱 18V", // EN: "18 V nominal" -- OURS, provisional
  /*S_36V_NOM*/              "標稱 36V", // EN: "36 V nominal" -- OURS, provisional
  /*S_LAUNCHER_BATTERY*/     "電池資訊", // EN: "Battery" -- = PocketOBI S_BATTERY
  /*S_LAUNCHER_REPAIR*/      "維修", // EN: "Repair" -- = PocketOBI S_REPAIR
  /*S_LAUNCHER_TOOLS*/       "工具", // EN: "Tools" -- = PocketOBI S_TOOLS
  /*S_LAUNCHER_ABOUT*/       "關於", // EN: "About" -- = PocketOBI S_ABOUT
  /*S_HINT_BACK*/            "返回：選單", // EN: "Back: menu" -- = PocketOBI S_H_BACK_MENU
  /*S_RESET_LOCKOUT_Q*/      "重設鎖定？", // EN: "Reset lockout?" -- OURS, provisional
  /*S_CMD_SENT*/             "命令：", // EN: "Command:" -- OURS, provisional
  /*S_CLICK_CONFIRM*/        "點選：確認", // EN: "Click: confirm" -- = PocketOBI S_H_CLICK_CONFIRM
  /*S_TURN_CANCEL*/          "旋轉：取消", // EN: "Turn: cancel" -- = PocketOBI S_H_TURN_CANCEL
  /*S_HINT_CLICK_CONTINUE*/  "點選：繼續", // EN: "Click: continue" -- = PocketOBI S_H_CLICK_CONTINUE
  /*S_RESET_RESULT_HDR*/     "重設結果", // EN: "Reset result" -- = PocketOBI S_HDR_RESET_RESULT
  /*S_BEFORE*/               "修復前", // EN: "Before"
  /*S_AFTER*/                "修復後", // EN: "After"
  /*S_LOCKEDV*/              "已鎖定", // EN: "LOCKED"
  /*S_OKSTATE*/              "正常", // EN: "OK"
  /*S_UNCHANGED*/            "仍處於鎖定狀態", // EN: "Still locked" -- = PocketOBI S_W_STILL_LOCKED
  /*S_NO_LOCKOUT*/           "無需清除", // EN: "Nothing to clear" -- OURS, provisional
  /*S_HINT_CLICK_BACK*/      "點選：返回", // EN: "Click: back" -- = PocketOBI S_H_CLICK_BACK
  /*S_TOOL_BRIDGE*/          "電腦橋接", // EN: "PC Bridge" -- = PocketOBI S_PC_BRIDGE
  /*S_TOOL_DEBUG*/           "除錯 / 原始數據", // EN: "Debug / raw" -- = PocketOBI S_DEBUG_RAW
  /*S_TOOL_SETTINGS*/        "設定", // EN: "Settings" -- = PocketOBI S_SETTINGS
  /*S_SET_FLIP*/             "翻轉螢幕", // EN: "Flip screen" -- = PocketOBI S_FLIP
  /*S_SET_LANG*/             "語系", // EN: "Language" -- = PocketOBI S_LANGUAGE
  /*S_HINT_TOGGLE*/          "點選：切換", // EN: "Click: toggle" -- = PocketOBI S_H_CLICK_TOGGLE
  /*S_PC_MODE*/              nullptr, // EN: "PC MODE"
  /*S_BRIDGE_ALWAYS_ON*/     nullptr, // EN: "Always running"
  /*S_PC_HELP1*/             nullptr, // EN: "Plug USB into the PC"
  /*S_PC_HELP2*/             nullptr, // EN: "Open PackScope"
  /*S_PC_HELP3*/             nullptr, // EN: "computer."
  /*S_NO_DATA*/              nullptr, // EN: "No data"
  /*S_COMM_ERROR_HDR*/       "通訊錯誤", // EN: "Comm error" -- = PocketOBI S_HDR_COMM_ERROR
  /*S_NO_RESPONSE*/          "無回應", // EN: "No response" -- = PocketOBI S_W_NO_RESPONSE
  /*S_CHECK_WIRING*/         "檢查 T/V/LS 接線", // EN: "Check T/V/LS wiring" -- OURS, provisional
  /*S_IDENTITY*/             "電池訊息", // EN: "Identity" -- = PocketOBI S_HDR_IDENTITY
  /*S_SERIAL*/               "序列號", // EN: "Serial" -- = PocketOBI S_SN
  /*S_MFG_DATE*/             "生產日期", // EN: "Produced" -- = PocketOBI S_PRODUCED
  /*S_UNKNOWNV*/             "?", // EN: "?"
  /*S_SW_VERSION*/           "軟體版本", // EN: "SW VERSION" -- OURS, provisional
  /*S_WAKE_TIME*/            "喚醒時間", // EN: "Wake time" -- OURS, provisional
  /*S_WORK_36V*/             "36V 工作", // EN: "Work 36V" -- OURS, provisional
  /*S_WORK_18_BL*/           "18V 無刷工作", // EN: "Work 18V BL" -- OURS, provisional
  /*S_WORK_18_BRUSH*/        "18V 有刷工作", // EN: "Work 18V brush" -- OURS, provisional
  /*S_HINT_CLICK_TOOLS*/     "點選：工具", // EN: "Click: tools" -- OURS, provisional
  /*S_RANK*/                 "#", // EN: "#"
  /*S_HINT_CLICK_ALL*/       "點選：全部", // EN: "Click: all" -- OURS, provisional
  /*S_HINT_TURN_SCROLL*/     "旋轉：捲動", // EN: "Turn: scroll" -- OURS, provisional
  /*S_LBL_ACTION*/           "建議操作", // EN: "Recommended action" -- OURS, provisional
  /*S_LBL_CONFIDENCE*/       "重設成功率", // EN: "Reset confidence" -- OURS, provisional
  /*S_RC_LIKELY_W*/          "應可清除", // EN: "Should clear" -- OURS, provisional
  /*S_RC_FUTILE_W*/          "無法清除", // EN: "Won't clear" -- OURS, provisional
  /*S_RC_NONE_W*/            "無需重設", // EN: "Nothing to reset" -- OURS, provisional
  /*S_RC_LIKELY_WHY*/        "可能可清除的鎖定", // EN: "Likely-clearable lockout" -- OURS, provisional
  /*S_RC_FUTILE_WHY*/        "過充電：重設無法修復", // EN: "Over-charge: reset won't fix it" -- OURS, provisional
  /*S_RC_NONE_WHY*/          "無鎖定標誌", // EN: "No lockout flag set" -- OURS, provisional
  /*S_RC_POSSIBLE_W*/        "或可清除", // EN: "May clear" -- OURS, provisional
  /*S_RC_POSSIBLE_WHY*/      "未經驗證：可能再次鎖定", // EN: "Not bench-proven: may re-lock" -- OURS, provisional
  /*S_LBL_WHAT*/             "發生了什麼事", // EN: "What happens"
  /*S_WHAT_LINE1*/           "僅清除鎖定標誌", // EN: "Clears only the lockout flag" -- OURS, provisional
  /*S_WHAT_LINE2*/           "最多試 4 次再重讀", // EN: "Up to 4 tries, then re-read" -- OURS, provisional
  /*S_BTN_CANCEL*/           "取消", // EN: "Cancel"
  /*S_BTN_RESET*/            "重設", // EN: "Reset"
  /*S_RESETTING*/            "正在重設", // EN: "Resetting" -- OURS, provisional
  /*S_ATTEMPT*/              "嘗試", // EN: "Attempt" -- OURS, provisional
  /*S_KEEP_PACK*/            "保持電池連接", // EN: "Keep the pack connected"
  /*S_PLEASE_WAIT*/          "請稍候", // EN: "Please wait" -- = PocketOBI S_H_PLEASE_WAIT
  /*S_RES_CLEARED*/          "已清除", // EN: "CLEARED" -- = PocketOBI S_W_CLEARED
  /*S_RES_STILL*/            "仍處於鎖定狀態", // EN: "STILL LOCKED" -- = PocketOBI S_W_STILL_LOCKED
  /*S_RES_NONE*/             "未鎖定", // EN: "NO LOCKOUT" -- = PocketOBI S_NOT_LOCKED
  /*S_RES_NOT_SENT*/         "未發送", // EN: "NOT SENT" -- OURS, provisional
  /*S_RES_RELOCKS*/          "再次鎖定：有故障", // EN: "Re-locks: real fault" -- = PocketOBI S_SUB_RELOCKS
  /*S_LBL_VERDICT_NOW*/      "目前判定", // EN: "Verdict now"
  /*S_LBL_NEXT*/             "下一步", // EN: "Next step" -- OURS, provisional
  /*S_FAM_NONE*/             "其他代碼", // EN: "Other code" -- OURS, provisional
  /*S_FAM_OVERCHARGE*/       "過充電", // EN: "Over-charge" -- OURS, provisional
  /*S_FAM_SHORT*/            "內部短路", // EN: "Internal short" -- OURS, provisional
  /*S_FAM_TEMP_SENSOR*/      "溫度感測器", // EN: "Temp sensor" -- OURS, provisional
  /*S_FAM_OVERCHARGE1*/      "過充電 1", // EN: "Over-charge 1" -- OURS, provisional
  /*S_FAM_OVERCURRENT*/      "過電流", // EN: "Over-current" -- OURS, provisional
  /*S_FAM_HIGH_TEMP*/        "高溫", // EN: "High temp" -- OURS, provisional
  /*S_FAM_UNBALANCE*/        "不均衡", // EN: "Unbalance" -- OURS, provisional
  /*S_FAM_CELL_ABNORMAL*/    "電芯異常", // EN: "Cell abnormal" -- OURS, provisional
  /*S_FAM_SYSTEM*/           "感測器錯誤", // EN: "Sensor error" -- OURS, provisional
  /*S_FAM_BROKEN*/           "故障標誌", // EN: "Broken flag" -- OURS, provisional
  /*S_FAM_OVERDISCHARGE*/    "過放電", // EN: "Over-discharge" -- = PocketOBI S_OVERDISCHARGE
  /*S_FAM_PARTIAL*/          "部分充電", // EN: "Partial charge" -- OURS, provisional
  /*S_FLT_CELL_DEAD*/        "L 組電芯 %d 損壞", // EN: "Bank L cell %d dead" -- OURS, provisional
  /*S_FLT_FUSE*/ "保險絲旗標", // EN: "Fuse flag set" -- OURS, provisional
  /*S_FLT_MASK*/             "故障遮罩", // EN: "Broken mask" -- OURS, provisional
  /*S_FLT_HISTORY*/          "已記錄錯誤歷史", // EN: "Error history logged" -- OURS, provisional
  /*S_MORE_FMT*/             "另有 %d 項", // EN: "+%d more" -- OURS, provisional
  /*S_CTX_SPREAD*/           "壓差 %.2f V", // EN: "spread %.2f V" -- OURS, provisional
  /*S_CTX_NOW*/              "目前 %d C", // EN: "now %d C" -- OURS, provisional
  /*S_CTX_FIRST_TRIP*/ "首次鎖定", // EN: "first trip" -- OURS, provisional
  /*S_TOTAL_CYCLES*/         "總循環次數", // EN: "total cycles" -- OURS, provisional
  /*S_PC_LINKED*/            nullptr, // EN: "CONNECTED"
  /*S_PC_WAITING*/           nullptr, // EN: "WAITING"
  /*S_NO_PC_YET*/            nullptr, // EN: "No PC seen yet"
  /*S_LAST_SEEN_FMT*/        nullptr, // EN: "Last seen %lus ago"
  /*S_LBL_HOWTO*/            nullptr, // EN: "How to"
  /*S_LBL_BRIDGE*/           nullptr, // EN: "Bridge"
  /*S_CE_LINE2*/             "電池無響應", // EN: "The pack did not answer" -- = PocketOBI S_SUB_NO_ANSWER
  /*S_LBL_TRY*/              "嘗試此動作", // EN: "Try this"
  /*S_CE_TIP1*/              "按下電池電量燈按鈕", // EN: "Press the pack's LED button" -- OURS, provisional
  /*S_CE_TIP3*/              "在充電器上重新插緊", // EN: "Re-seat the pack on the adapter" -- OURS, provisional
  /*S_HINT_TURN_SELECT*/     "旋轉：選擇", // EN: "Turn: select" -- = PocketOBI S_H_TURN_SELECT
  /*S_HINT_CLICK_OPEN*/      "點選：開啟", // EN: "Click: open" -- = PocketOBI S_H_CLICK_OPEN
  /*S_HINT_BACK_TOOLS*/      "返回：工具", // EN: "Back: tools" -- = PocketOBI S_H_BACK_TOOLS
  /*S_ABOUT_DECODER*/        nullptr, // EN: "Clean-room MultiVolt decoder"
  /*S_BUILT*/                nullptr, // EN: "Built"
  /*S_SET_BRIDGE*/           "電腦橋接", // EN: "PC bridge" -- = PocketOBI S_PC_BRIDGE
  /*S_BRIDGE_ALWAYS*/        "常開", // EN: "ALWAYS" -- OURS, provisional
  /*S_BRIDGE_DEMAND*/        "按需", // EN: "ON DEMAND" -- OURS, provisional
  /*S_BRIDGE_ON_PAGE*/       nullptr, // EN: "On demand"
  /*S_SET_CALIBRATE*/        "校準觸控", // EN: "Calibrate touch" -- = PocketOBI S_CALIBRATE
  /*S_CAL_TAP*/              "點選目標位置", // EN: "Tap the target"
  /*S_CAL_SAVED*/            "已保存", // EN: "Saved"
  /*S_T_TAP_OPEN*/           "點選：開啟", // EN: "Tap: open"
  /*S_T_TAP_BACK*/           "點選：返回", // EN: "Tap: back"
  /*S_T_TAP_CONTINUE*/       "點選：繼續", // EN: "Tap: continue"
  /*S_T_TAP_TOGGLE*/         "點選：切換", // EN: "Tap: toggle"
  /*S_T_TAP_BUTTON*/         "點選按鈕", // EN: "Tap a button"
  /*S_T_TITLE_BACK*/         "標題：返回", // EN: "Title: back"
  /*S_T_EDGES_PAGE*/         "邊緣：翻頁", // EN: "Edges: page"
  /*S_T_EDGES_SCROLL*/       "邊緣：捲動", // EN: "Edges: scroll" -- OURS, provisional
  /*S_T_CENTRE_ALL*/         "中央：全部", // EN: "Centre: all" -- OURS, provisional
  /*S_T_CENTRE_TOOLS*/       "中央：工具", // EN: "Centre: tools" -- OURS, provisional
  /*S_T_CENTRE_BACK*/        "中央：返回", // EN: "Centre: back" -- OURS, provisional
  /*S_NO_FAULT_HIST*/        "無故障，見記錄", // EN: "No fault, see log" -- OURS, provisional
  /*S_SUSPECT_BANKGAP*/      "組間不平衡", // EN: "Banks out of balance" -- OURS, provisional
  /*S_ACT_MEASURE_H*/       "測量H組電芯", // EN: "Measure bank H cells" -- OURS, provisional
  /*S_RES_RELOCKS_H*/       "再次鎖定：H組電芯可能過低", // EN: "Re-locks: a bank H cell may be low" -- OURS, provisional
  /*S_CE_SILENT_W*/         "無資料", // EN: "NO DATA" -- OURS, provisional
  /*S_CE_SILENT_L2*/        "T線被拉低", // EN: "T line held low" -- OURS, provisional
  /*S_CE_NOBUS_TIP*/        "無LED按鈕：不支援", // EN: "No LED button: not supported" -- OURS, provisional
  /*S_CE_OLD_W*/            "不支援", // EN: "NOT SUPPORTED" -- OURS, provisional
  /*S_CE_OLD_L2*/           "舊版電池協定", // EN: "Older pack protocol" -- OURS, provisional
  /*S_CE_OLD_NEXT*/         "暫不能讀取此電池", // EN: "This pack is not read here yet" -- OURS, provisional
  /*S_CE_PARTIAL_W*/       "讀取不完整", // EN: "READ INCOMPLETE" -- OURS, provisional
  /*S_CE_PARTIAL_L2*/      "有回應，讀取失敗", // EN: "Pack answered, a read failed" -- OURS, provisional
  /*S_CONNECT_MSG*/        "連接中...", // EN: "Connecting..." -- = PocketOBI
};
static_assert(sizeof(STRTAB_ZH_TW) / sizeof(STRTAB_ZH_TW[0]) == S_COUNT,
              "strings_zh_tw.h: one entry per StrId, in enum order");
#endif // ENABLE_ZH_TW
