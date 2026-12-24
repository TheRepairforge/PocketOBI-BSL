#pragma once
// Vietnamese string column (DECISIONS.md D50, D60, D58). Compiled only when ENABLE_VI=1 (the Asia build).
//
// One entry per StrId, in enum order (a static_assert below checks the count). Each
// line carries the English source as a comment so a translator does not have to open
// strings_i18n.h. nullptr = not translated: the UI shows the English string. The Debug,
// PC Bridge and About screens stay English on purpose (D33), so their own strings are nullptr.
//
// UTF-8 with the Vietnamese diacritics, drawn by the narrow text path (narrow_render.h).
// Wording shared with PocketOBI's strings_vi.h (translated by a community tester, PocketOBI
// discussion #22, as plain ASCII) is reused as is, diacritics as PocketOBI restored them. Lines tagged
// "OURS, provisional" are BSL-only strings with no PocketOBI counterpart, written by us. The diacritics
// of every line are PROVISIONAL: a native review is wanted.
//
// Kept out of strings_i18n.h on purpose: STRTAB stays four-wide (EN/FR/DE/ES) for PackScope's
// catalogue tooling.
#include "strings_i18n.h"

#if ENABLE_VI
const char* const STRTAB_VI[] = {
  /*S_DASHBOARD*/            "Tổng quan", // EN: "Dashboard" -- OURS, provisional
  /*S_CELLS_BANKS*/          "Cell / Nhóm", // EN: "Cells / Banks" -- OURS, provisional
  /*S_FAULTS*/               "Lỗi", // EN: "Faults" -- = PocketOBI S_FAULTV
  /*S_HEALTHY*/              "TỐT", // EN: "HEALTHY"
  /*S_UNLOCK*/               "MỞ KHÓA", // EN: "UNLOCK"
  /*S_SUSPECT*/              "KIỂM TRA", // EN: "CHECK" -- OURS, provisional
  /*S_HARDWARE_FIX*/         "SỬA PHẦN CỨNG", // EN: "HARDWARE FIX"
  /*S_NO_PACK*/              "KHÔNG CÓ PIN", // EN: "NO PACK"
  /*S_PACK*/                 "Pin", // EN: "Pack"
  /*S_MODEL*/                "Model", // EN: "Model"
  /*S_TEMP*/                 "Nhiệt", // EN: "Temp"
  /*S_CHARGES*/              "Số lần sạc", // EN: "Charges"
  /*S_VERDICT*/              "Đánh giá", // EN: "Verdict" -- OURS, provisional
  /*S_BANK_L*/               "Nhóm L", // EN: "Bank L" -- OURS, provisional
  /*S_BANK_H*/               "Nhóm H", // EN: "Bank H" -- OURS, provisional
  /*S_TOTAL_ONLY*/           "chỉ tổng", // EN: "total only" -- OURS, provisional
  /*S_DEAD_CELL*/            "Hỏng", // EN: "DEAD" -- = PocketOBI S_BADV
  /*S_SPREAD*/               "Chênh lệch", // EN: "Spread" -- OURS, provisional
  /*S_SUM_OK*/               "tổng OK", // EN: "sum OK" -- OURS, provisional
  /*S_SUM_BAD*/              "tổng SAI LỆCH", // EN: "sum MISMATCH" -- OURS, provisional
  /*S_NO_FAULT*/             "Không phát hiện lỗi", // EN: "No fault detected" -- OURS, provisional
  /*S_FAULT_DEAD*/           "Cell hỏng", // EN: "Dead cell" -- OURS, provisional
  /*S_FAULT_FUSE*/ "Cờ cầu chì", // EN: "Fuse flag set" -- OURS, provisional
  /*S_FAULT_OVERCHG*/        "Quá sạc (nặng)", // EN: "Over-charge (crit)" -- OURS, provisional
  /*S_FAULT_IMB*/            "Lệch áp cell", // EN: "Cell imbalance" -- = PocketOBI S_HW_IMB
  /*S_FAULT_LOCK*/           "Bị khóa (cứng)", // EN: "Locked (hard)" -- OURS, provisional
  /*S_FAULT_RELOCK*/         "Khóa lại (sau xóa)", // EN: "Re-locked (reset)" -- OURS, provisional
  /*S_FAULT_SHORT*/          "Chập mạch trong", // EN: "Internal short" -- OURS, provisional
  /*S_FAULT_SENSOR*/         "Lỗi cảm biến nhiệt", // EN: "Temp sensor fault" -- OURS, provisional
  /*S_FAULT_CODE*/           "Đã ghi mã lỗi", // EN: "Fault code logged" -- OURS, provisional
  /*S_REPAIR_LOCK*/          "Khóa giả?", // EN: "False lockout?" -- OURS, provisional
  /*S_REPAIR_OD*/            "Quá xả", // EN: "Over-discharge" -- = PocketOBI S_OVERDISCHARGE
  /*S_SUSPECT_TEMP*/         "Sự cố nhiệt - xem lại", // EN: "Temp event - recheck" -- OURS, provisional
  /*S_SUSPECT_CURRENT*/      "Sự cố quá dòng", // EN: "Over-current event" -- OURS, provisional
  /*S_SUSPECT_UNBAL*/        "Đã ghi lệch áp", // EN: "Unbalance logged" -- OURS, provisional
  /*S_SUSPECT_CHECK*/        "Kiểm tra nhật ký lỗi", // EN: "Check error log" -- OURS, provisional
  /*S_SUSPECT_LOCK*/         "Khóa không xác định", // EN: "Unknown lock flag" -- OURS, provisional
  /*S_LC_OVERVOLT*/ "Khóa quá áp", // EN: "Over-voltage latch" -- OURS, provisional
  /*S_LC_CELL*/ "Khóa lỗi cell", // EN: "Cell fault latch" -- OURS, provisional
  /*S_LC_IMBALANCE*/ "Khóa lệch áp", // EN: "Imbalance latch" -- OURS, provisional
  /*S_LC_OVERDISCH*/ "Khóa quá xả", // EN: "Over-discharge latch" -- OURS, provisional
  /*S_LC_CHARGE*/ "Khóa sạc", // EN: "Charge latch" -- OURS, provisional
  /*S_LC_CURRENT*/ "Khóa quá dòng", // EN: "Over-current latch" -- OURS, provisional
  /*S_LC_THERMAL*/ "Khóa nhiệt độ", // EN: "Temperature latch" -- OURS, provisional
  /*S_FLT_MAKER*/ "KT hãng: hỏng", // EN: "Maker check: broken" -- OURS, provisional
  /*S_FLT_PACKLOCK*/ "Pin đang bị khóa", // EN: "Pack lock active" -- OURS, provisional
  /*S_CTX_CLEARABLE*/ "đã xóa khi thử", // EN: "bench-cleared" -- OURS, provisional
  /*S_SOC_EST*/ "Ước tính", // EN: "Charge (est.)" -- OURS, provisional
  /*S_ACT_USE*/              "Sẵn sàng dùng", // EN: "Ready to use" -- OURS, provisional
  /*S_ACT_UNLOCK*/           "Thử xóa lỗi (mở khóa)", // EN: "Try reset (unlock)" -- OURS, provisional
  /*S_ACT_RECHARGE*/         "Sạc lại pin", // EN: "Recharge the pack" -- OURS, provisional
  /*S_ACT_INVESTIGATE*/      "Đọc lại / xem nhật ký", // EN: "Re-read / check log" -- OURS, provisional
  /*S_ACT_REPAIR_SENSOR*/    "Sửa cảm biến nhiệt", // EN: "Repair temp sensor" -- OURS, provisional
  /*S_ACT_REPLACE_CELL*/     "Thay nhóm cell", // EN: "Replace cell group" -- OURS, provisional
  /*S_ACT_REBALANCE*/        "Sạc chậm, kiểm tra lại", // EN: "Slow-charge, recheck" -- OURS, provisional
  /*S_ACT_CHECK_FUSE*/       "Đọc lại; còn thì mở pin", // EN: "Re-read; if set, open" -- OURS, provisional
  /*S_ACT_SCRAP*/            "Khó phục hồi", // EN: "Likely unrecoverable" -- OURS, provisional
  /*S_RESET_LIKELY*/         "Xóa lỗi: sẽ được", // EN: "Reset: should clear" -- OURS, provisional
  /*S_RESET_NA*/             "Xóa lỗi: không khóa", // EN: "Reset: no lockout" -- OURS, provisional
  /*S_WARN_NORESET*/         "Xóa lỗi không được", // EN: "Reset won't clear" -- OURS, provisional
  /*S_RESET*/                "Xóa lỗi", // EN: "RESET" -- = PocketOBI S_BTN_RESET
  /*S_RESET_BENCH*/          "Không có trong bản này", // EN: "Not in this build" -- OURS, provisional
  /*S_RESET_DONE*/           "ĐÃ MỞ KHÓA", // EN: "Lockout cleared" -- = PocketOBI S_W_UNLOCKED
  /*S_USAGE*/                "Sử dụng", // EN: "Usage" -- OURS, provisional
  /*S_CATEGORY*/             "Loại", // EN: "Category" -- OURS, provisional
  /*S_ID*/                   "ID", // EN: "ID"
  /*S_USES*/                 "Số lần", // EN: "Uses" -- OURS, provisional
  /*S_NO_USAGE*/             "Không có dữ liệu", // EN: "No usage data" -- OURS, provisional
  /*S_SINGLE*/               "1 nhóm", // EN: "single bank" -- OURS, provisional
  /*S_DUAL*/                 "2 nhóm", // EN: "dual bank" -- OURS, provisional
  /*S_FIXTURE*/              "FIXTURE", // EN: "FIXTURE"
  /*S_HINT_TURN*/            "Xoay: trang", // EN: "Turn: page" -- = PocketOBI S_H_TURN_PAGE
  /*S_18V*/                  "18V", // EN: "18V"
  /*S_36V*/                  "36V", // EN: "36V"
  /*S_18V_NOM*/              "Danh định 18V", // EN: "18 V nominal" -- OURS, provisional
  /*S_36V_NOM*/              "Danh định 36V", // EN: "36 V nominal" -- OURS, provisional
  /*S_LAUNCHER_BATTERY*/     "Pin", // EN: "Battery" -- = PocketOBI S_BATTERY
  /*S_LAUNCHER_REPAIR*/      "Sửa chữa", // EN: "Repair" -- = PocketOBI S_REPAIR
  /*S_LAUNCHER_TOOLS*/       "Công cụ", // EN: "Tools" -- = PocketOBI S_TOOLS
  /*S_LAUNCHER_ABOUT*/       "Giới thiệu", // EN: "About" -- = PocketOBI S_ABOUT
  /*S_HINT_BACK*/            "Quay lại menu", // EN: "Back: menu" -- = PocketOBI S_H_BACK_MENU
  /*S_RESET_LOCKOUT_Q*/      "Xóa khóa?", // EN: "Reset lockout?" -- OURS, provisional
  /*S_CMD_SENT*/             "Lệnh:", // EN: "Command:" -- OURS, provisional
  /*S_CLICK_CONFIRM*/        "Nhấn: xác nhận", // EN: "Click: confirm" -- = PocketOBI S_H_CLICK_CONFIRM
  /*S_TURN_CANCEL*/          "Xoay: hủy", // EN: "Turn: cancel" -- = PocketOBI S_H_TURN_CANCEL
  /*S_HINT_CLICK_CONTINUE*/  "Nhấn: tiếp tục", // EN: "Click: continue" -- = PocketOBI S_H_CLICK_CONTINUE
  /*S_RESET_RESULT_HDR*/     "Kết quả xóa lỗi", // EN: "Reset result" -- = PocketOBI S_HDR_RESET_RESULT
  /*S_BEFORE*/               "Trước", // EN: "Before"
  /*S_AFTER*/                "Sau", // EN: "After"
  /*S_LOCKEDV*/              "ĐÃ KHÓA", // EN: "LOCKED"
  /*S_OKSTATE*/              "OK", // EN: "OK"
  /*S_UNCHANGED*/            "VẪN BỊ KHÓA", // EN: "Still locked" -- = PocketOBI S_W_STILL_LOCKED
  /*S_NO_LOCKOUT*/           "Không có gì để xóa", // EN: "Nothing to clear" -- OURS, provisional
  /*S_HINT_CLICK_BACK*/      "Nhấn: quay lại", // EN: "Click: back" -- = PocketOBI S_H_CLICK_BACK
  /*S_TOOL_BRIDGE*/          "Cầu nối PC", // EN: "PC Bridge" -- = PocketOBI S_PC_BRIDGE
  /*S_TOOL_DEBUG*/           "Lỗi / thô", // EN: "Debug / raw" -- = PocketOBI S_DEBUG_RAW
  /*S_TOOL_SETTINGS*/        "Cài đặt", // EN: "Settings" -- = PocketOBI S_SETTINGS
  /*S_SET_FLIP*/             "Xoay màn hình", // EN: "Flip screen" -- = PocketOBI S_FLIP
  /*S_SET_LANG*/             "Ngôn ngữ", // EN: "Language" -- = PocketOBI S_LANGUAGE
  /*S_HINT_TOGGLE*/          "Nhấn: bật tắt", // EN: "Click: toggle" -- = PocketOBI S_H_CLICK_TOGGLE
  /*S_PC_MODE*/              nullptr, // EN: "PC MODE"
  /*S_BRIDGE_ALWAYS_ON*/     nullptr, // EN: "Always running"
  /*S_PC_HELP1*/             nullptr, // EN: "Plug USB into the PC"
  /*S_PC_HELP2*/             nullptr, // EN: "Open PackScope"
  /*S_PC_HELP3*/             nullptr, // EN: "computer."
  /*S_NO_DATA*/              nullptr, // EN: "No data"
  /*S_COMM_ERROR_HDR*/       "Lỗi giao tiếp", // EN: "Comm error" -- = PocketOBI S_HDR_COMM_ERROR
  /*S_NO_RESPONSE*/          "KHÔNG PHẢN HỒI", // EN: "No response" -- = PocketOBI S_W_NO_RESPONSE
  /*S_CHECK_WIRING*/         "Kiểm tra dây T/V/LS", // EN: "Check T/V/LS wiring" -- OURS, provisional
  /*S_IDENTITY*/             "Thông tin", // EN: "Identity" -- = PocketOBI S_HDR_IDENTITY
  /*S_SERIAL*/               "S/N", // EN: "Serial" -- = PocketOBI S_SN
  /*S_MFG_DATE*/             "Sản xuất", // EN: "Produced" -- = PocketOBI S_PRODUCED
  /*S_UNKNOWNV*/             "?", // EN: "?"
  /*S_SW_VERSION*/           "PHIÊN BẢN SW", // EN: "SW VERSION" -- OURS, provisional
  /*S_WAKE_TIME*/            "Thời gian thức", // EN: "Wake time" -- OURS, provisional
  /*S_WORK_36V*/             "Chạy 36V", // EN: "Work 36V" -- OURS, provisional
  /*S_WORK_18_BL*/           "Chạy 18V BL", // EN: "Work 18V BL" -- OURS, provisional
  /*S_WORK_18_BRUSH*/        "Chạy 18V chổi than", // EN: "Work 18V brush" -- OURS, provisional
  /*S_HINT_CLICK_TOOLS*/     "Nhấn: công cụ", // EN: "Click: tools" -- OURS, provisional
  /*S_RANK*/                 "#", // EN: "#"
  /*S_HINT_CLICK_ALL*/       "Nhấn: tất cả", // EN: "Click: all" -- OURS, provisional
  /*S_HINT_TURN_SCROLL*/     "Xoay: cuộn", // EN: "Turn: scroll" -- OURS, provisional
  /*S_LBL_ACTION*/           "Nên làm", // EN: "Recommended action" -- OURS, provisional
  /*S_LBL_CONFIDENCE*/       "Khả năng xóa lỗi", // EN: "Reset confidence" -- OURS, provisional
  /*S_RC_LIKELY_W*/          "Có thể xóa", // EN: "Should clear" -- OURS, provisional
  /*S_RC_FUTILE_W*/          "Không xóa được", // EN: "Won't clear" -- OURS, provisional
  /*S_RC_NONE_W*/            "Không cần xóa", // EN: "Nothing to reset" -- OURS, provisional
  /*S_RC_LIKELY_WHY*/        "Khóa có thể xóa", // EN: "Likely-clearable lockout" -- OURS, provisional
  /*S_RC_FUTILE_WHY*/        "Quá sạc: xóa lỗi không sửa được", // EN: "Over-charge: reset won't fix it" -- OURS, provisional
  /*S_RC_NONE_WHY*/          "Không có cờ khóa", // EN: "No lockout flag set" -- OURS, provisional
  /*S_RC_POSSIBLE_W*/        "Chưa chắc xóa được", // EN: "May clear" -- OURS, provisional
  /*S_RC_POSSIBLE_WHY*/      "Chưa kiểm chứng: có thể khóa lại", // EN: "Not bench-proven: may re-lock" -- OURS, provisional
  /*S_LBL_WHAT*/             "Diễn biến", // EN: "What happens"
  /*S_WHAT_LINE1*/           "Chỉ xóa cờ khóa", // EN: "Clears only the lockout flag" -- OURS, provisional
  /*S_WHAT_LINE2*/           "Tối đa 4 lần, rồi đọc lại", // EN: "Up to 4 tries, then re-read" -- OURS, provisional
  /*S_BTN_CANCEL*/           "Hủy", // EN: "Cancel"
  /*S_BTN_RESET*/            "Xóa lỗi", // EN: "Reset"
  /*S_RESETTING*/            "Đang xóa lỗi", // EN: "Resetting" -- OURS, provisional
  /*S_ATTEMPT*/              "Lần thử", // EN: "Attempt" -- OURS, provisional
  /*S_KEEP_PACK*/            "Giữ pin đang kết nối", // EN: "Keep the pack connected"
  /*S_PLEASE_WAIT*/          "Vui lòng đợi", // EN: "Please wait" -- = PocketOBI S_H_PLEASE_WAIT
  /*S_RES_CLEARED*/          "ĐÃ XÓA", // EN: "CLEARED" -- = PocketOBI S_W_CLEARED
  /*S_RES_STILL*/            "VẪN BỊ KHÓA", // EN: "STILL LOCKED" -- = PocketOBI S_W_STILL_LOCKED
  /*S_RES_NONE*/             "KHÔNG BỊ KHÓA", // EN: "NO LOCKOUT" -- = PocketOBI S_NOT_LOCKED
  /*S_RES_NOT_SENT*/         "CHƯA GỬI", // EN: "NOT SENT" -- OURS, provisional
  /*S_RES_RELOCKS*/          "Khóa lại: lỗi thật", // EN: "Re-locks: real fault" -- = PocketOBI S_SUB_RELOCKS
  /*S_LBL_VERDICT_NOW*/      "Đánh giá hiện tại", // EN: "Verdict now"
  /*S_LBL_NEXT*/             "Bước tiếp", // EN: "Next step" -- OURS, provisional
  /*S_FAM_NONE*/             "Mã khác", // EN: "Other code" -- OURS, provisional
  /*S_FAM_OVERCHARGE*/       "Quá sạc", // EN: "Over-charge" -- OURS, provisional
  /*S_FAM_SHORT*/            "Chập mạch trong", // EN: "Internal short" -- OURS, provisional
  /*S_FAM_TEMP_SENSOR*/      "Cảm biến nhiệt", // EN: "Temp sensor" -- OURS, provisional
  /*S_FAM_OVERCHARGE1*/      "Quá sạc 1", // EN: "Over-charge 1" -- OURS, provisional
  /*S_FAM_OVERCURRENT*/      "Quá dòng", // EN: "Over-current" -- OURS, provisional
  /*S_FAM_HIGH_TEMP*/        "Nhiệt cao", // EN: "High temp" -- OURS, provisional
  /*S_FAM_UNBALANCE*/        "Lệch áp", // EN: "Unbalance" -- OURS, provisional
  /*S_FAM_CELL_ABNORMAL*/    "Cell bất thường", // EN: "Cell abnormal" -- OURS, provisional
  /*S_FAM_SYSTEM*/           "Lỗi cảm biến", // EN: "Sensor error" -- OURS, provisional
  /*S_FAM_BROKEN*/           "Cờ hỏng", // EN: "Broken flag" -- OURS, provisional
  /*S_FAM_OVERDISCHARGE*/    "Quá xả", // EN: "Over-discharge" -- = PocketOBI S_OVERDISCHARGE
  /*S_FAM_PARTIAL*/          "Sạc một phần", // EN: "Partial charge" -- OURS, provisional
  /*S_FLT_CELL_DEAD*/        "Nhóm L cell %d hỏng", // EN: "Bank L cell %d dead" -- OURS, provisional
  /*S_FLT_FUSE*/ "Cờ cầu chì", // EN: "Fuse flag set" -- OURS, provisional
  /*S_FLT_MASK*/             "Mặt nạ hỏng", // EN: "Broken mask" -- OURS, provisional
  /*S_FLT_HISTORY*/          "Có lịch sử lỗi", // EN: "Error history logged" -- OURS, provisional
  /*S_MORE_FMT*/             "+%d nữa", // EN: "+%d more" -- OURS, provisional
  /*S_CTX_SPREAD*/           "lệch %.2f V", // EN: "spread %.2f V" -- OURS, provisional
  /*S_CTX_NOW*/              "hiện %d C", // EN: "now %d C" -- OURS, provisional
  /*S_CTX_FIRST_TRIP*/ "lần khóa đầu", // EN: "first trip" -- OURS, provisional
  /*S_TOTAL_CYCLES*/         "tổng chu kỳ", // EN: "total cycles" -- OURS, provisional
  /*S_PC_LINKED*/            nullptr, // EN: "CONNECTED"
  /*S_PC_WAITING*/           nullptr, // EN: "WAITING"
  /*S_NO_PC_YET*/            nullptr, // EN: "No PC seen yet"
  /*S_LAST_SEEN_FMT*/        nullptr, // EN: "Last seen %lus ago"
  /*S_LBL_HOWTO*/            nullptr, // EN: "How to"
  /*S_LBL_BRIDGE*/           nullptr, // EN: "Bridge"
  /*S_CE_LINE2*/             "Pin không phản hồi", // EN: "The pack did not answer" -- = PocketOBI S_SUB_NO_ANSWER
  /*S_LBL_TRY*/              "Thử cách này", // EN: "Try this"
  /*S_CE_TIP1*/              "Nhấn nút đèn trên pin", // EN: "Press the pack's LED button" -- OURS, provisional
  /*S_CE_TIP3*/              "Lắp lại pin vào bộ chuyển", // EN: "Re-seat the pack on the adapter" -- OURS, provisional
  /*S_HINT_TURN_SELECT*/     "Xoay: chọn", // EN: "Turn: select" -- = PocketOBI S_H_TURN_SELECT
  /*S_HINT_CLICK_OPEN*/      "Nhấn: mở", // EN: "Click: open" -- = PocketOBI S_H_CLICK_OPEN
  /*S_HINT_BACK_TOOLS*/      "Quay lại công cụ", // EN: "Back: tools" -- = PocketOBI S_H_BACK_TOOLS
  /*S_ABOUT_DECODER*/        nullptr, // EN: "Clean-room MultiVolt decoder"
  /*S_BUILT*/                nullptr, // EN: "Built"
  /*S_SET_BRIDGE*/           "Cầu nối PC", // EN: "PC bridge" -- = PocketOBI S_PC_BRIDGE
  /*S_BRIDGE_ALWAYS*/        "LUÔN BẬT", // EN: "ALWAYS" -- OURS, provisional
  /*S_BRIDGE_DEMAND*/        "KHI CẦN", // EN: "ON DEMAND" -- OURS, provisional
  /*S_BRIDGE_ON_PAGE*/       nullptr, // EN: "On demand"
  /*S_SET_CALIBRATE*/        "Hiệu chỉnh cảm ứng", // EN: "Calibrate touch" -- = PocketOBI S_CALIBRATE
  /*S_CAL_TAP*/              "Chạm mục tiêu", // EN: "Tap the target"
  /*S_CAL_SAVED*/            "Đã lưu", // EN: "Saved"
  /*S_T_TAP_OPEN*/           "Chạm: mở", // EN: "Tap: open"
  /*S_T_TAP_BACK*/           "Chạm: quay lại", // EN: "Tap: back"
  /*S_T_TAP_CONTINUE*/       "Chạm: tiếp tục", // EN: "Tap: continue"
  /*S_T_TAP_TOGGLE*/         "Chạm: bật tắt", // EN: "Tap: toggle"
  /*S_T_TAP_BUTTON*/         "Chạm một nút", // EN: "Tap a button"
  /*S_T_TITLE_BACK*/         "Tiêu đề: lùi", // EN: "Title: back"
  /*S_T_EDGES_PAGE*/         "Mép: trang", // EN: "Edges: page"
  /*S_T_EDGES_SCROLL*/       "Mép: cuộn", // EN: "Edges: scroll" -- OURS, provisional
  /*S_T_CENTRE_ALL*/         "Giữa: tất cả", // EN: "Centre: all" -- OURS, provisional
  /*S_T_CENTRE_TOOLS*/       "Giữa: công cụ", // EN: "Centre: tools" -- OURS, provisional
  /*S_T_CENTRE_BACK*/        "Giữa: quay lại", // EN: "Centre: back" -- OURS, provisional
  /*S_NO_FAULT_HIST*/        "Không lỗi, xem nhật ký", // EN: "No fault, see log" -- OURS, provisional
  /*S_SUSPECT_BANKGAP*/      "Lệch áp giữa hai nhóm", // EN: "Banks out of balance" -- OURS, provisional
  /*S_ACT_MEASURE_H*/       "Đo các cell nhóm H", // EN: "Measure bank H cells" -- OURS, provisional
  /*S_RES_RELOCKS_H*/       "Khóa lại: cell nhóm H có thể thấp", // EN: "Re-locks: a bank H cell may be low" -- OURS, provisional
  /*S_CE_SILENT_W*/         "KHÔNG CÓ DỮ LIỆU", // EN: "NO DATA" -- OURS, provisional
  /*S_CE_SILENT_L2*/        "Dây T bị kéo thấp", // EN: "T line held low" -- OURS, provisional
  /*S_CE_NOBUS_TIP*/        "Không nút LED: không hỗ trợ", // EN: "No LED button: not supported" -- OURS, provisional
  /*S_CE_OLD_W*/            "KHÔNG HỖ TRỢ", // EN: "NOT SUPPORTED" -- OURS, provisional
  /*S_CE_OLD_L2*/           "Giao thức pin cũ", // EN: "Older pack protocol" -- OURS, provisional
  /*S_CE_OLD_NEXT*/         "Chưa đọc được pin này", // EN: "This pack is not read here yet" -- OURS, provisional
  /*S_CE_PARTIAL_W*/       "ĐỌC CHƯA ĐỦ", // EN: "READ INCOMPLETE" -- OURS, provisional
  /*S_CE_PARTIAL_L2*/      "Pin trả lời, đọc bị lỗi", // EN: "Pack answered, a read failed" -- OURS, provisional
  /*S_CONNECT_MSG*/        "Đang kết nối...", // EN: "Connecting..." -- = PocketOBI
};
static_assert(sizeof(STRTAB_VI) / sizeof(STRTAB_VI[0]) == S_COUNT,
              "strings_vi.h: one entry per StrId, in enum order");
#endif // ENABLE_VI
