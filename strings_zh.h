#pragma once
// Simplified Chinese string column (DECISIONS.md D70). Compiled only when ENABLE_ZH=1 (the Asia build).
//
// One entry per StrId, in enum order (a static_assert below checks the count). Each
// line carries the English source as a comment so a translator does not have to open
// strings_i18n.h. nullptr = not translated: the UI shows the English string. The Debug,
// PC Bridge and About screens stay English on purpose (D33), so their own strings are nullptr.
//
// Wording shared with PocketOBI's strings_zh.h (a native speaker, PocketOBI issue #29) is reused as the
// contributor wrote it (D70 pt 3). Lines tagged "OURS, provisional" are BSL-only strings with no
// PocketOBI counterpart, written by us: they need a native reviewer.
//
// Kept out of strings_i18n.h on purpose: STRTAB stays four-wide (EN/FR/DE/ES) for PackScope's
// catalogue tooling.
//
// Every non-ASCII character used here needs a glyph in glyphs_zh.h. After editing this
// file, regenerate it from the private root:
//   python PocketOBI/tools/gen_cjk_glyphs.py --tree PocketOBI-BSL --lang zh
// A character with no glyph draws as a hollow box on the device. A string longer than 63
// bytes does not fit the firmware's text buffers (the generator refuses it).
#include "strings_i18n.h"

#if ENABLE_ZH
const char* const STRTAB_ZH[] = {
  /*S_DASHBOARD*/            "仪表盘", // EN: "Dashboard" -- OURS, provisional
  /*S_CELLS_BANKS*/          "电芯 / 组", // EN: "Cells / Banks" -- OURS, provisional
  /*S_FAULTS*/               "故障", // EN: "Faults" -- = PocketOBI S_FAULTV
  /*S_HEALTHY*/              "状态良好", // EN: "HEALTHY"
  /*S_UNLOCK*/               "解锁", // EN: "UNLOCK"
  /*S_SUSPECT*/              "需检查", // EN: "CHECK" -- OURS, provisional
  /*S_HARDWARE_FIX*/         "硬件修复", // EN: "HARDWARE FIX"
  /*S_NO_PACK*/              "未检测到电池", // EN: "NO PACK"
  /*S_PACK*/                 "电池组", // EN: "Pack"
  /*S_MODEL*/                "型号", // EN: "Model"
  /*S_TEMP*/                 "温度", // EN: "Temp"
  /*S_CHARGES*/              "充电次数", // EN: "Charges"
  /*S_VERDICT*/              "判定", // EN: "Verdict" -- OURS, provisional
  /*S_BANK_L*/               "L 组", // EN: "Bank L" -- OURS, provisional
  /*S_BANK_H*/               "H 组", // EN: "Bank H" -- OURS, provisional
  /*S_TOTAL_ONLY*/           "仅总电压", // EN: "total only" -- OURS, provisional
  /*S_DEAD_CELL*/            "异常", // EN: "DEAD" -- = PocketOBI S_BADV
  /*S_SPREAD*/               "压差", // EN: "Spread" -- OURS, provisional
  /*S_SUM_OK*/               "总和正常", // EN: "sum OK" -- OURS, provisional
  /*S_SUM_BAD*/              "总和不符", // EN: "sum MISMATCH" -- OURS, provisional
  /*S_NO_FAULT*/             "未检测到故障", // EN: "No fault detected" -- OURS, provisional
  /*S_FAULT_DEAD*/           "电芯损坏", // EN: "Dead cell" -- OURS, provisional
  /*S_FAULT_FUSE*/ "保险丝标志", // EN: "Fuse flag set" -- OURS, provisional
  /*S_FAULT_OVERCHG*/        "过充电（严重）", // EN: "Over-charge (crit)" -- OURS, provisional
  /*S_FAULT_IMB*/            "电芯不均衡", // EN: "Cell imbalance" -- = PocketOBI S_HW_IMB
  /*S_FAULT_LOCK*/           "已锁定（硬锁）", // EN: "Locked (hard)" -- OURS, provisional
  /*S_FAULT_RELOCK*/         "重置后再次锁定", // EN: "Re-locked (reset)" -- OURS, provisional
  /*S_FAULT_SHORT*/          "内部短路", // EN: "Internal short" -- OURS, provisional
  /*S_FAULT_SENSOR*/         "温度传感器故障", // EN: "Temp sensor fault" -- OURS, provisional
  /*S_FAULT_CODE*/           "已记录故障码", // EN: "Fault code logged" -- OURS, provisional
  /*S_REPAIR_LOCK*/          "误锁定？", // EN: "False lockout?" -- OURS, provisional
  /*S_REPAIR_OD*/            "过放电", // EN: "Over-discharge" -- = PocketOBI S_OVERDISCHARGE
  /*S_SUSPECT_TEMP*/         "温度事件，请复查", // EN: "Temp event - recheck" -- OURS, provisional
  /*S_SUSPECT_CURRENT*/      "过流事件", // EN: "Over-current event" -- OURS, provisional
  /*S_SUSPECT_UNBAL*/        "已记录不均衡", // EN: "Unbalance logged" -- OURS, provisional
  /*S_SUSPECT_CHECK*/        "检查错误记录", // EN: "Check error log" -- OURS, provisional
  /*S_SUSPECT_LOCK*/         "未知锁定", // EN: "Unknown lock flag" -- OURS, provisional
  /*S_LC_OVERVOLT*/ "过压锁存", // EN: "Over-voltage latch" -- OURS, provisional
  /*S_LC_CELL*/ "电芯故障锁存", // EN: "Cell fault latch" -- OURS, provisional
  /*S_LC_IMBALANCE*/ "不均衡锁存", // EN: "Imbalance latch" -- OURS, provisional
  /*S_LC_OVERDISCH*/ "过放电锁存", // EN: "Over-discharge latch" -- OURS, provisional
  /*S_LC_CHARGE*/ "充电锁存", // EN: "Charge latch" -- OURS, provisional
  /*S_LC_CURRENT*/ "过流锁存", // EN: "Over-current latch" -- OURS, provisional
  /*S_LC_THERMAL*/ "温度锁存", // EN: "Temperature latch" -- OURS, provisional
  /*S_FLT_MAKER*/ "厂商判定：故障", // EN: "Maker check: broken" -- OURS, provisional
  /*S_FLT_PACKLOCK*/ "电池锁定生效", // EN: "Pack lock active" -- OURS, provisional
  /*S_CTX_CLEARABLE*/ "台架已清除", // EN: "bench-cleared" -- OURS, provisional
  /*S_SOC_EST*/ "电量（估算）", // EN: "Charge (est.)" -- OURS, provisional
  /*S_ACT_USE*/              "可以使用", // EN: "Ready to use" -- OURS, provisional
  /*S_ACT_UNLOCK*/           "尝试重置（解锁）", // EN: "Try reset (unlock)" -- OURS, provisional
  /*S_ACT_RECHARGE*/         "给电池充电", // EN: "Recharge the pack" -- OURS, provisional
  /*S_ACT_INVESTIGATE*/      "重新读取 / 查看记录", // EN: "Re-read / check log" -- OURS, provisional
  /*S_ACT_REPAIR_SENSOR*/    "维修温度传感器", // EN: "Repair temp sensor" -- OURS, provisional
  /*S_ACT_REPLACE_CELL*/     "更换电芯组", // EN: "Replace cell group" -- OURS, provisional
  /*S_ACT_REBALANCE*/        "缓慢充电后复查", // EN: "Slow-charge, recheck" -- OURS, provisional
  /*S_ACT_CHECK_FUSE*/       "重新读取；仍在则拆开", // EN: "Re-read; if set, open" -- OURS, provisional
  /*S_ACT_SCRAP*/            "可能无法修复", // EN: "Likely unrecoverable" -- OURS, provisional
  /*S_RESET_LIKELY*/         "重置：应可清除", // EN: "Reset: should clear" -- OURS, provisional
  /*S_RESET_NA*/             "重置：未锁定", // EN: "Reset: no lockout" -- OURS, provisional
  /*S_WARN_NORESET*/         "重置无法清除", // EN: "Reset won't clear" -- OURS, provisional
  /*S_RESET*/                "重置", // EN: "RESET" -- = PocketOBI S_BTN_RESET
  /*S_RESET_BENCH*/          "此版本未启用", // EN: "Not in this build" -- OURS, provisional
  /*S_RESET_DONE*/           "已解锁", // EN: "Lockout cleared" -- = PocketOBI S_W_UNLOCKED
  /*S_USAGE*/                "使用记录", // EN: "Usage" -- OURS, provisional
  /*S_CATEGORY*/             "类别", // EN: "Category" -- OURS, provisional
  /*S_ID*/                   "ID", // EN: "ID"
  /*S_USES*/                 "次数", // EN: "Uses" -- OURS, provisional
  /*S_NO_USAGE*/             "无使用数据", // EN: "No usage data" -- OURS, provisional
  /*S_SINGLE*/               "单组", // EN: "single bank" -- OURS, provisional
  /*S_DUAL*/                 "双组", // EN: "dual bank" -- OURS, provisional
  /*S_FIXTURE*/              "FIXTURE", // EN: "FIXTURE"
  /*S_HINT_TURN*/            "旋转：翻页", // EN: "Turn: page" -- = PocketOBI S_H_TURN_PAGE
  /*S_18V*/                  "18V", // EN: "18V"
  /*S_36V*/                  "36V", // EN: "36V"
  /*S_18V_NOM*/              "标称 18V", // EN: "18 V nominal" -- OURS, provisional
  /*S_36V_NOM*/              "标称 36V", // EN: "36 V nominal" -- OURS, provisional
  /*S_LAUNCHER_BATTERY*/     "电池信息", // EN: "Battery" -- = PocketOBI S_BATTERY
  /*S_LAUNCHER_REPAIR*/      "维修", // EN: "Repair" -- = PocketOBI S_REPAIR
  /*S_LAUNCHER_TOOLS*/       "功能", // EN: "Tools" -- = PocketOBI S_TOOLS
  /*S_LAUNCHER_ABOUT*/       "关于本机", // EN: "About" -- = PocketOBI S_ABOUT
  /*S_HINT_BACK*/            "返回：菜单", // EN: "Back: menu" -- = PocketOBI S_H_BACK_MENU
  /*S_RESET_LOCKOUT_Q*/      "重置锁定？", // EN: "Reset lockout?" -- OURS, provisional
  /*S_CMD_SENT*/             "命令：", // EN: "Command:" -- OURS, provisional
  /*S_CLICK_CONFIRM*/        "点击：确认", // EN: "Click: confirm" -- = PocketOBI S_H_CLICK_CONFIRM
  /*S_TURN_CANCEL*/          "旋转：取消", // EN: "Turn: cancel" -- = PocketOBI S_H_TURN_CANCEL
  /*S_HINT_CLICK_CONTINUE*/  "点击：继续", // EN: "Click: continue" -- = PocketOBI S_H_CLICK_CONTINUE
  /*S_RESET_RESULT_HDR*/     "重置结果", // EN: "Reset result" -- = PocketOBI S_HDR_RESET_RESULT
  /*S_BEFORE*/               "修复前", // EN: "Before"
  /*S_AFTER*/                "修复后", // EN: "After"
  /*S_LOCKEDV*/              "已锁定", // EN: "LOCKED"
  /*S_OKSTATE*/              "正常", // EN: "OK"
  /*S_UNCHANGED*/            "仍处于锁定状态", // EN: "Still locked" -- = PocketOBI S_W_STILL_LOCKED
  /*S_NO_LOCKOUT*/           "无需清除", // EN: "Nothing to clear" -- OURS, provisional
  /*S_HINT_CLICK_BACK*/      "点击：返回", // EN: "Click: back" -- = PocketOBI S_H_CLICK_BACK
  /*S_TOOL_BRIDGE*/          "电脑桥接", // EN: "PC Bridge" -- = PocketOBI S_PC_BRIDGE
  /*S_TOOL_DEBUG*/           "调试 / 原始数据", // EN: "Debug / raw" -- = PocketOBI S_DEBUG_RAW
  /*S_TOOL_SETTINGS*/        "设置", // EN: "Settings" -- = PocketOBI S_SETTINGS
  /*S_SET_FLIP*/             "翻转屏幕", // EN: "Flip screen" -- = PocketOBI S_FLIP
  /*S_SET_LANG*/             "语言", // EN: "Language" -- = PocketOBI S_LANGUAGE
  /*S_HINT_TOGGLE*/          "点击：切换", // EN: "Click: toggle" -- = PocketOBI S_H_CLICK_TOGGLE
  /*S_PC_MODE*/              nullptr, // EN: "PC MODE"
  /*S_BRIDGE_ALWAYS_ON*/     nullptr, // EN: "Always running"
  /*S_PC_HELP1*/             nullptr, // EN: "Plug USB into the PC"
  /*S_PC_HELP2*/             nullptr, // EN: "Open PackScope"
  /*S_PC_HELP3*/             nullptr, // EN: "computer."
  /*S_NO_DATA*/              nullptr, // EN: "No data"
  /*S_COMM_ERROR_HDR*/       "通信错误", // EN: "Comm error" -- = PocketOBI S_HDR_COMM_ERROR
  /*S_NO_RESPONSE*/          "无响应", // EN: "No response" -- = PocketOBI S_W_NO_RESPONSE
  /*S_CHECK_WIRING*/         "检查 T/V/LS 接线", // EN: "Check T/V/LS wiring" -- OURS, provisional
  /*S_IDENTITY*/             "身份信息", // EN: "Identity" -- = PocketOBI S_HDR_IDENTITY
  /*S_SERIAL*/               "序列号", // EN: "Serial" -- = PocketOBI S_SN
  /*S_MFG_DATE*/             "生产日期", // EN: "Produced" -- = PocketOBI S_PRODUCED
  /*S_UNKNOWNV*/             "?", // EN: "?"
  /*S_SW_VERSION*/           "软件版本", // EN: "SW VERSION" -- OURS, provisional
  /*S_WAKE_TIME*/            "唤醒时间", // EN: "Wake time" -- OURS, provisional
  /*S_WORK_36V*/             "36V 工作", // EN: "Work 36V" -- OURS, provisional
  /*S_WORK_18_BL*/           "18V 无刷工作", // EN: "Work 18V BL" -- OURS, provisional
  /*S_WORK_18_BRUSH*/        "18V 有刷工作", // EN: "Work 18V brush" -- OURS, provisional
  /*S_HINT_CLICK_TOOLS*/     "点击：工具", // EN: "Click: tools" -- OURS, provisional
  /*S_RANK*/                 "#", // EN: "#"
  /*S_HINT_CLICK_ALL*/       "点击：全部", // EN: "Click: all" -- OURS, provisional
  /*S_HINT_TURN_SCROLL*/     "旋转：滚动", // EN: "Turn: scroll" -- OURS, provisional
  /*S_LBL_ACTION*/           "建议操作", // EN: "Recommended action" -- OURS, provisional
  /*S_LBL_CONFIDENCE*/       "重置成功率", // EN: "Reset confidence" -- OURS, provisional
  /*S_RC_LIKELY_W*/          "应可清除", // EN: "Should clear" -- OURS, provisional
  /*S_RC_FUTILE_W*/          "无法清除", // EN: "Won't clear" -- OURS, provisional
  /*S_RC_NONE_W*/            "无需重置", // EN: "Nothing to reset" -- OURS, provisional
  /*S_RC_LIKELY_WHY*/        "可能可清除的锁定", // EN: "Likely-clearable lockout" -- OURS, provisional
  /*S_RC_FUTILE_WHY*/        "过充电：重置无法修复", // EN: "Over-charge: reset won't fix it" -- OURS, provisional
  /*S_RC_NONE_WHY*/          "无锁定标志", // EN: "No lockout flag set" -- OURS, provisional
  /*S_RC_POSSIBLE_W*/        "或可清除", // EN: "May clear" -- OURS, provisional
  /*S_RC_POSSIBLE_WHY*/      "未经验证：可能再次锁定", // EN: "Not bench-proven: may re-lock" -- OURS, provisional
  /*S_LBL_WHAT*/             "发生了什么", // EN: "What happens"
  /*S_WHAT_LINE1*/           "仅清除锁定标志", // EN: "Clears only the lockout flag" -- OURS, provisional
  /*S_WHAT_LINE2*/           "最多试 4 次再重读", // EN: "Up to 4 tries, then re-read" -- OURS, provisional
  /*S_BTN_CANCEL*/           "取消", // EN: "Cancel"
  /*S_BTN_RESET*/            "重置", // EN: "Reset"
  /*S_RESETTING*/            "正在重置", // EN: "Resetting" -- OURS, provisional
  /*S_ATTEMPT*/              "尝试", // EN: "Attempt" -- OURS, provisional
  /*S_KEEP_PACK*/            "保持电池连接", // EN: "Keep the pack connected"
  /*S_PLEASE_WAIT*/          "请稍候", // EN: "Please wait" -- = PocketOBI S_H_PLEASE_WAIT
  /*S_RES_CLEARED*/          "已清除", // EN: "CLEARED" -- = PocketOBI S_W_CLEARED
  /*S_RES_STILL*/            "仍处于锁定状态", // EN: "STILL LOCKED" -- = PocketOBI S_W_STILL_LOCKED
  /*S_RES_NONE*/             "未锁定", // EN: "NO LOCKOUT" -- = PocketOBI S_NOT_LOCKED
  /*S_RES_NOT_SENT*/         "未发送", // EN: "NOT SENT" -- OURS, provisional
  /*S_RES_RELOCKS*/          "再次锁定：存在故障", // EN: "Re-locks: real fault" -- = PocketOBI S_SUB_RELOCKS
  /*S_LBL_VERDICT_NOW*/      "当前判定", // EN: "Verdict now"
  /*S_LBL_NEXT*/             "下一步", // EN: "Next step" -- OURS, provisional
  /*S_FAM_NONE*/             "其他代码", // EN: "Other code" -- OURS, provisional
  /*S_FAM_OVERCHARGE*/       "过充电", // EN: "Over-charge" -- OURS, provisional
  /*S_FAM_SHORT*/            "内部短路", // EN: "Internal short" -- OURS, provisional
  /*S_FAM_TEMP_SENSOR*/      "温度传感器", // EN: "Temp sensor" -- OURS, provisional
  /*S_FAM_OVERCHARGE1*/      "过充电 1", // EN: "Over-charge 1" -- OURS, provisional
  /*S_FAM_OVERCURRENT*/      "过流", // EN: "Over-current" -- OURS, provisional
  /*S_FAM_HIGH_TEMP*/        "高温", // EN: "High temp" -- OURS, provisional
  /*S_FAM_UNBALANCE*/        "不均衡", // EN: "Unbalance" -- OURS, provisional
  /*S_FAM_CELL_ABNORMAL*/    "电芯异常", // EN: "Cell abnormal" -- OURS, provisional
  /*S_FAM_SYSTEM*/           "传感器错误", // EN: "Sensor error" -- OURS, provisional
  /*S_FAM_BROKEN*/           "故障标志", // EN: "Broken flag" -- OURS, provisional
  /*S_FAM_OVERDISCHARGE*/    "过放电", // EN: "Over-discharge" -- = PocketOBI S_OVERDISCHARGE
  /*S_FAM_PARTIAL*/          "部分充电", // EN: "Partial charge" -- OURS, provisional
  /*S_FLT_CELL_DEAD*/        "L 组电芯 %d 损坏", // EN: "Bank L cell %d dead" -- OURS, provisional
  /*S_FLT_FUSE*/ "保险丝标志", // EN: "Fuse flag set" -- OURS, provisional
  /*S_FLT_MASK*/             "故障掩码", // EN: "Broken mask" -- OURS, provisional
  /*S_FLT_HISTORY*/          "已记录错误历史", // EN: "Error history logged" -- OURS, provisional
  /*S_MORE_FMT*/             "另有 %d 项", // EN: "+%d more" -- OURS, provisional
  /*S_CTX_SPREAD*/           "压差 %.2f V", // EN: "spread %.2f V" -- OURS, provisional
  /*S_CTX_NOW*/              "当前 %d C", // EN: "now %d C" -- OURS, provisional
  /*S_CTX_FIRST_TRIP*/ "首次锁定", // EN: "first trip" -- OURS, provisional
  /*S_TOTAL_CYCLES*/         "总循环次数", // EN: "total cycles" -- OURS, provisional
  /*S_PC_LINKED*/            nullptr, // EN: "CONNECTED"
  /*S_PC_WAITING*/           nullptr, // EN: "WAITING"
  /*S_NO_PC_YET*/            nullptr, // EN: "No PC seen yet"
  /*S_LAST_SEEN_FMT*/        nullptr, // EN: "Last seen %lus ago"
  /*S_LBL_HOWTO*/            nullptr, // EN: "How to"
  /*S_LBL_BRIDGE*/           nullptr, // EN: "Bridge"
  /*S_CE_LINE2*/             "电池无响应", // EN: "The pack did not answer" -- = PocketOBI S_SUB_NO_ANSWER
  /*S_LBL_TRY*/              "尝试此操作", // EN: "Try this"
  /*S_CE_TIP1*/              "按下电池电量灯按钮", // EN: "Press the pack's LED button" -- OURS, provisional
  /*S_CE_TIP3*/              "在转接器上重新插紧", // EN: "Re-seat the pack on the adapter" -- OURS, provisional
  /*S_HINT_TURN_SELECT*/     "旋转：选择", // EN: "Turn: select" -- = PocketOBI S_H_TURN_SELECT
  /*S_HINT_CLICK_OPEN*/      "点击：打开", // EN: "Click: open" -- = PocketOBI S_H_CLICK_OPEN
  /*S_HINT_BACK_TOOLS*/      "返回：工具", // EN: "Back: tools" -- = PocketOBI S_H_BACK_TOOLS
  /*S_ABOUT_DECODER*/        nullptr, // EN: "Clean-room MultiVolt decoder"
  /*S_BUILT*/                nullptr, // EN: "Built"
  /*S_SET_BRIDGE*/           "电脑桥接", // EN: "PC bridge" -- = PocketOBI S_PC_BRIDGE
  /*S_BRIDGE_ALWAYS*/        "常开", // EN: "ALWAYS" -- OURS, provisional
  /*S_BRIDGE_DEMAND*/        "按需", // EN: "ON DEMAND" -- OURS, provisional
  /*S_BRIDGE_ON_PAGE*/       nullptr, // EN: "On demand"
  /*S_SET_CALIBRATE*/        "校准触摸", // EN: "Calibrate touch" -- = PocketOBI S_CALIBRATE
  /*S_CAL_TAP*/              "点击目标位置", // EN: "Tap the target"
  /*S_CAL_SAVED*/            "已保存", // EN: "Saved"
  /*S_T_TAP_OPEN*/           "点击：打开", // EN: "Tap: open"
  /*S_T_TAP_BACK*/           "点击：返回", // EN: "Tap: back"
  /*S_T_TAP_CONTINUE*/       "点击：继续", // EN: "Tap: continue"
  /*S_T_TAP_TOGGLE*/         "点击：切换", // EN: "Tap: toggle"
  /*S_T_TAP_BUTTON*/         "点击按钮", // EN: "Tap a button"
  /*S_T_TITLE_BACK*/         "标题：返回", // EN: "Title: back"
  /*S_T_EDGES_PAGE*/         "边缘：翻页", // EN: "Edges: page"
  /*S_T_EDGES_SCROLL*/       "边缘：滚动", // EN: "Edges: scroll" -- OURS, provisional
  /*S_T_CENTRE_ALL*/         "中央：全部", // EN: "Centre: all" -- OURS, provisional
  /*S_T_CENTRE_TOOLS*/       "中央：工具", // EN: "Centre: tools" -- OURS, provisional
  /*S_T_CENTRE_BACK*/        "中央：返回", // EN: "Centre: back" -- OURS, provisional
  /*S_NO_FAULT_HIST*/        "无故障，见记录", // EN: "No fault, see log" -- OURS, provisional
  /*S_SUSPECT_BANKGAP*/      "组间不平衡", // EN: "Banks out of balance" -- OURS, provisional
  /*S_ACT_MEASURE_H*/       "测量H组电芯", // EN: "Measure bank H cells" -- OURS, provisional
  /*S_RES_RELOCKS_H*/       "再次锁定：H组电芯可能过低", // EN: "Re-locks: a bank H cell may be low" -- OURS, provisional
  /*S_CE_SILENT_W*/         "无数据", // EN: "NO DATA" -- OURS, provisional
  /*S_CE_SILENT_L2*/        "T线被拉低", // EN: "T line held low" -- OURS, provisional
  /*S_CE_NOBUS_TIP*/        "无LED按钮：不支持", // EN: "No LED button: not supported" -- OURS, provisional
  /*S_CE_OLD_W*/            "不支持", // EN: "NOT SUPPORTED" -- OURS, provisional
  /*S_CE_OLD_L2*/           "旧版电池协议", // EN: "Older pack protocol" -- OURS, provisional
  /*S_CE_OLD_NEXT*/         "暂不能读取此电池", // EN: "This pack is not read here yet" -- OURS, provisional
  /*S_CE_PARTIAL_W*/       "读取不完整", // EN: "READ INCOMPLETE" -- OURS, provisional
  /*S_CE_PARTIAL_L2*/      "有应答，读取失败", // EN: "Pack answered, a read failed" -- OURS, provisional
  /*S_CONNECT_MSG*/        "连接中...", // EN: "Connecting..." -- = PocketOBI
};
static_assert(sizeof(STRTAB_ZH) / sizeof(STRTAB_ZH[0]) == S_COUNT,
              "strings_zh.h: one entry per StrId, in enum order");
#endif // ENABLE_ZH
