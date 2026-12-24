#pragma once
// Korean string column (DECISIONS.md D58). Compiled only when ENABLE_KO=1 (the Asia build).
//
// One entry per StrId, in enum order (a static_assert below checks the count). Each
// line carries the English source as a comment so a translator does not have to open
// strings_i18n.h. nullptr = not translated: the UI shows the English string. The Debug,
// PC Bridge and About screens stay English on purpose (D33), so their own strings are nullptr.
//
// THESE TRANSLATIONS ARE NOT REVIEWED BY A NATIVE SPEAKER. They are best-effort and
// published that way on purpose; corrections are very welcome (call for help as JA, D33/D58).
// Wording shared with PocketOBI's strings_ko.h is reused as is.
//
// Kept out of strings_i18n.h on purpose: STRTAB stays four-wide (EN/FR/DE/ES) for PackScope's
// catalogue tooling, and Korean only exists in the ENABLE_CJK build.
//
// Every non-ASCII character used here needs a glyph in glyphs_ko.h. After editing this
// file, regenerate it from the private root:
//   python PocketOBI/tools/gen_cjk_glyphs.py --tree PocketOBI-BSL --lang ko
// A character with no glyph draws as a hollow box on the device. A string longer than 63
// bytes does not fit the firmware's text buffers (the generator refuses it).
#include "strings_i18n.h"

#if ENABLE_KO
const char* const STRTAB_KO[] = {
  /*S_DASHBOARD*/            "대시보드", // EN: "Dashboard"
  /*S_CELLS_BANKS*/          "셀 / 뱅크", // EN: "Cells / Banks"
  /*S_FAULTS*/               "고장", // EN: "Faults"
  /*S_HEALTHY*/              "정상", // EN: "HEALTHY"
  /*S_UNLOCK*/               "잠금 해제", // EN: "UNLOCK"
  /*S_SUSPECT*/              "확인 필요", // EN: "CHECK"
  /*S_HARDWARE_FIX*/         "하드웨어 수리", // EN: "HARDWARE FIX"
  /*S_NO_PACK*/              "팩 없음", // EN: "NO PACK"
  /*S_PACK*/                 "팩", // EN: "Pack"
  /*S_MODEL*/                "모델", // EN: "Model"
  /*S_TEMP*/                 "온도", // EN: "Temp"
  /*S_CHARGES*/              "충전 횟수", // EN: "Charges"
  /*S_VERDICT*/              "판정", // EN: "Verdict"
  /*S_BANK_L*/               "뱅크 L", // EN: "Bank L"
  /*S_BANK_H*/               "뱅크 H", // EN: "Bank H"
  /*S_TOTAL_ONLY*/           "합계만", // EN: "total only"
  /*S_DEAD_CELL*/            "불량", // EN: "DEAD"
  /*S_SPREAD*/               "셀 편차", // EN: "Spread"
  /*S_SUM_OK*/               "합계 OK", // EN: "sum OK"
  /*S_SUM_BAD*/              "합계 불일치", // EN: "sum MISMATCH"
  /*S_NO_FAULT*/             "고장 없음", // EN: "No fault detected"
  /*S_FAULT_DEAD*/           "셀 불량", // EN: "Dead cell"
  /*S_FAULT_FUSE*/ "퓨즈 플래그", // EN: "Fuse flag set" -- OURS, provisional
  /*S_FAULT_OVERCHG*/        "과충전 (심각)", // EN: "Over-charge (crit)"
  /*S_FAULT_IMB*/            "셀 불균형", // EN: "Cell imbalance"
  /*S_FAULT_LOCK*/           "잠김 (고정)", // EN: "Locked (hard)"
  /*S_FAULT_RELOCK*/         "재잠김 (초기화 후)", // EN: "Re-locked (reset)"
  /*S_FAULT_SHORT*/          "내부 단락", // EN: "Internal short"
  /*S_FAULT_SENSOR*/         "온도 센서 이상", // EN: "Temp sensor fault"
  /*S_FAULT_CODE*/           "고장 코드 기록", // EN: "Fault code logged"
  /*S_REPAIR_LOCK*/          "오잠금 가능성?", // EN: "False lockout?"
  /*S_REPAIR_OD*/            "과방전", // EN: "Over-discharge"
  /*S_SUSPECT_TEMP*/         "온도 이벤트 - 재확인", // EN: "Temp event - recheck"
  /*S_SUSPECT_CURRENT*/      "과전류 이벤트", // EN: "Over-current event"
  /*S_SUSPECT_UNBAL*/        "불균형 기록", // EN: "Unbalance logged"
  /*S_SUSPECT_CHECK*/        "오류 로그 확인", // EN: "Check error log"
  /*S_SUSPECT_LOCK*/         "알 수 없는 잠금", // EN: "Unknown lock flag" -- OURS, provisional
  /*S_LC_OVERVOLT*/ "과전압 래치", // EN: "Over-voltage latch" -- OURS, provisional
  /*S_LC_CELL*/ "셀 이상 래치", // EN: "Cell fault latch" -- OURS, provisional
  /*S_LC_IMBALANCE*/ "불균형 래치", // EN: "Imbalance latch" -- OURS, provisional
  /*S_LC_OVERDISCH*/ "과방전 래치", // EN: "Over-discharge latch" -- OURS, provisional
  /*S_LC_CHARGE*/ "충전 래치", // EN: "Charge latch" -- OURS, provisional
  /*S_LC_CURRENT*/ "과전류 래치", // EN: "Over-current latch" -- OURS, provisional
  /*S_LC_THERMAL*/ "온도 래치", // EN: "Temperature latch" -- OURS, provisional
  /*S_FLT_MAKER*/ "제조사 판정: 고장", // EN: "Maker check: broken" -- OURS, provisional
  /*S_FLT_PACKLOCK*/ "팩 잠금 활성", // EN: "Pack lock active" -- OURS, provisional
  /*S_CTX_CLEARABLE*/ "벤치에서 해제됨", // EN: "bench-cleared" -- OURS, provisional
  /*S_SOC_EST*/ "잔량 (추정)", // EN: "Charge (est.)" -- OURS, provisional
  /*S_ACT_USE*/              "사용 가능", // EN: "Ready to use"
  /*S_ACT_UNLOCK*/           "초기화 시도", // EN: "Try reset (unlock)"
  /*S_ACT_RECHARGE*/         "팩 충전", // EN: "Recharge the pack"
  /*S_ACT_INVESTIGATE*/      "재판독 / 로그 확인", // EN: "Re-read / check log"
  /*S_ACT_REPAIR_SENSOR*/    "온도 센서 수리", // EN: "Repair temp sensor"
  /*S_ACT_REPLACE_CELL*/     "셀 교체", // EN: "Replace cell group"
  /*S_ACT_REBALANCE*/        "저속 충전 후 재확인", // EN: "Slow-charge, recheck"
  /*S_ACT_CHECK_FUSE*/       "재측정, 계속되면 분해", // EN: "Re-read; if set, open" -- OURS, provisional
  /*S_ACT_SCRAP*/            "복구 어려움", // EN: "Likely unrecoverable"
  /*S_RESET_LIKELY*/         "초기화: 해제 예상", // EN: "Reset: should clear"
  /*S_RESET_NA*/             "초기화: 잠금 없음", // EN: "Reset: no lockout"
  /*S_WARN_NORESET*/         "초기화로 해결 안 됨", // EN: "Reset won't clear"
  /*S_RESET*/                "초기화", // EN: "RESET"
  /*S_RESET_BENCH*/          "이 빌드에서 비활성", // EN: "Not in this build" -- OURS, provisional
  /*S_RESET_DONE*/           "잠금 해제됨", // EN: "Lockout cleared"
  /*S_USAGE*/                "사용 현황", // EN: "Usage"
  /*S_CATEGORY*/             "분류", // EN: "Category"
  /*S_ID*/                   "ID", // EN: "ID"
  /*S_USES*/                 "횟수", // EN: "Uses"
  /*S_NO_USAGE*/             "사용 데이터 없음", // EN: "No usage data"
  /*S_SINGLE*/               "단일 뱅크", // EN: "single bank"
  /*S_DUAL*/                 "듀얼 뱅크", // EN: "dual bank"
  /*S_FIXTURE*/              "FIXTURE", // EN: "FIXTURE"
  /*S_HINT_TURN*/            "회전: 페이지", // EN: "Turn: page"
  /*S_18V*/                  "18V", // EN: "18V"
  /*S_36V*/                  "36V", // EN: "36V"
  /*S_18V_NOM*/              "공칭 18V", // EN: "18 V nominal"
  /*S_36V_NOM*/              "공칭 36V", // EN: "36 V nominal"
  /*S_LAUNCHER_BATTERY*/     "배터리", // EN: "Battery"
  /*S_LAUNCHER_REPAIR*/      "수리", // EN: "Repair"
  /*S_LAUNCHER_TOOLS*/       "도구", // EN: "Tools"
  /*S_LAUNCHER_ABOUT*/       "정보", // EN: "About"
  /*S_HINT_BACK*/            "뒤로: 메뉴", // EN: "Back: menu"
  /*S_RESET_LOCKOUT_Q*/      "잠금 초기화?", // EN: "Reset lockout?"
  /*S_CMD_SENT*/             "명령:", // EN: "Command:"
  /*S_CLICK_CONFIRM*/        "클릭: 확인", // EN: "Click: confirm"
  /*S_TURN_CANCEL*/          "회전: 취소", // EN: "Turn: cancel"
  /*S_HINT_CLICK_CONTINUE*/  "클릭: 계속", // EN: "Click: continue"
  /*S_RESET_RESULT_HDR*/     "초기화 결과", // EN: "Reset result"
  /*S_BEFORE*/               "전", // EN: "Before"
  /*S_AFTER*/                "후", // EN: "After"
  /*S_LOCKEDV*/              "잠김", // EN: "LOCKED"
  /*S_OKSTATE*/              "정상", // EN: "OK"
  /*S_UNCHANGED*/            "여전히 잠김", // EN: "Still locked"
  /*S_NO_LOCKOUT*/           "해제할 것 없음", // EN: "Nothing to clear"
  /*S_HINT_CLICK_BACK*/      "클릭: 뒤로", // EN: "Click: back"
  /*S_TOOL_BRIDGE*/          "PC 브리지", // EN: "PC Bridge"
  /*S_TOOL_DEBUG*/           "디버그 / 원시", // EN: "Debug / raw"
  /*S_TOOL_SETTINGS*/        "설정", // EN: "Settings"
  /*S_SET_FLIP*/             "화면 뒤집기", // EN: "Flip screen"
  /*S_SET_LANG*/             "언어", // EN: "Language"
  /*S_HINT_TOGGLE*/          "클릭: 전환", // EN: "Click: toggle"
  /*S_PC_MODE*/              nullptr, // EN: "PC MODE"
  /*S_BRIDGE_ALWAYS_ON*/     nullptr, // EN: "Always running"
  /*S_PC_HELP1*/             nullptr, // EN: "Plug USB into the PC"
  /*S_PC_HELP2*/             nullptr, // EN: "Open PackScope"
  /*S_PC_HELP3*/             nullptr, // EN: "computer."
  /*S_NO_DATA*/              nullptr, // EN: "No data"
  /*S_COMM_ERROR_HDR*/       "통신 오류", // EN: "Comm error"
  /*S_NO_RESPONSE*/          "응답 없음", // EN: "No response"
  /*S_CHECK_WIRING*/         "T/V/LS 배선 확인", // EN: "Check T/V/LS wiring"
  /*S_IDENTITY*/             "식별 정보", // EN: "Identity"
  /*S_SERIAL*/               "시리얼", // EN: "Serial"
  /*S_MFG_DATE*/             "제조일", // EN: "Produced"
  /*S_UNKNOWNV*/             "?", // EN: "?"
  /*S_SW_VERSION*/           "SW 버전", // EN: "SW VERSION"
  /*S_WAKE_TIME*/            "작동 시간", // EN: "Wake time"
  /*S_WORK_36V*/             "36V 작업", // EN: "Work 36V"
  /*S_WORK_18_BL*/           "18V BL 작업", // EN: "Work 18V BL"
  /*S_WORK_18_BRUSH*/        "18V 브러시 작업", // EN: "Work 18V brush"
  /*S_HINT_CLICK_TOOLS*/     "클릭: 도구", // EN: "Click: tools"
  /*S_RANK*/                 "#", // EN: "#"
  /*S_HINT_CLICK_ALL*/       "클릭: 전체", // EN: "Click: all"
  /*S_HINT_TURN_SCROLL*/     "회전: 스크롤", // EN: "Turn: scroll"
  /*S_LBL_ACTION*/           "권장 조치", // EN: "Recommended action"
  /*S_LBL_CONFIDENCE*/       "초기화 성공 가능성", // EN: "Reset confidence"
  /*S_RC_LIKELY_W*/          "해제 예상", // EN: "Should clear"
  /*S_RC_FUTILE_W*/          "해제 안 됨", // EN: "Won't clear"
  /*S_RC_NONE_W*/            "초기화 불필요", // EN: "Nothing to reset"
  /*S_RC_LIKELY_WHY*/        "해제 가능성이 높은 잠금", // EN: "Likely-clearable lockout"
  /*S_RC_FUTILE_WHY*/        "과충전: 초기화로 해결 안 됨", // EN: "Over-charge: reset won't fix it"
  /*S_RC_NONE_WHY*/          "잠금 플래그 없음", // EN: "No lockout flag set"
  /*S_RC_POSSIBLE_W*/        "해제 가능성", // EN: "May clear" -- OURS, provisional
  /*S_RC_POSSIBLE_WHY*/      "미검증: 다시 잠길 수 있음", // EN: "Not bench-proven: may re-lock" -- OURS, provisional
  /*S_LBL_WHAT*/             "동작 내용", // EN: "What happens"
  /*S_WHAT_LINE1*/           "잠금 플래그만 삭제", // EN: "Clears only the lockout flag"
  /*S_WHAT_LINE2*/           "최대 4회 시도 후 재판독", // EN: "Up to 4 tries, then re-read"
  /*S_BTN_CANCEL*/           "취소", // EN: "Cancel"
  /*S_BTN_RESET*/            "초기화", // EN: "Reset"
  /*S_RESETTING*/            "초기화 중", // EN: "Resetting"
  /*S_ATTEMPT*/              "시도", // EN: "Attempt"
  /*S_KEEP_PACK*/            "팩을 연결한 채로 두세요", // EN: "Keep the pack connected"
  /*S_PLEASE_WAIT*/          "잠시 기다리세요", // EN: "Please wait"
  /*S_RES_CLEARED*/          "해제됨", // EN: "CLEARED"
  /*S_RES_STILL*/            "여전히 잠김", // EN: "STILL LOCKED"
  /*S_RES_NONE*/             "잠금 없음", // EN: "NO LOCKOUT"
  /*S_RES_NOT_SENT*/         "미전송", // EN: "NOT SENT"
  /*S_RES_RELOCKS*/          "재잠김: 실제 고장", // EN: "Re-locks: real fault"
  /*S_LBL_VERDICT_NOW*/      "현재 판정", // EN: "Verdict now"
  /*S_LBL_NEXT*/             "다음 단계", // EN: "Next step"
  /*S_FAM_NONE*/             "기타 코드", // EN: "Other code"
  /*S_FAM_OVERCHARGE*/       "과충전", // EN: "Over-charge"
  /*S_FAM_SHORT*/            "내부 단락", // EN: "Internal short"
  /*S_FAM_TEMP_SENSOR*/      "온도 센서", // EN: "Temp sensor"
  /*S_FAM_OVERCHARGE1*/      "과충전 1", // EN: "Over-charge 1"
  /*S_FAM_OVERCURRENT*/      "과전류", // EN: "Over-current"
  /*S_FAM_HIGH_TEMP*/        "고온", // EN: "High temp"
  /*S_FAM_UNBALANCE*/        "불균형", // EN: "Unbalance"
  /*S_FAM_CELL_ABNORMAL*/    "셀 이상", // EN: "Cell abnormal"
  /*S_FAM_SYSTEM*/           "센서 오류", // EN: "Sensor error"
  /*S_FAM_BROKEN*/           "고장 플래그", // EN: "Broken flag"
  /*S_FAM_OVERDISCHARGE*/    "과방전", // EN: "Over-discharge"
  /*S_FAM_PARTIAL*/          "부분 충전", // EN: "Partial charge"
  /*S_FLT_CELL_DEAD*/        "뱅크 L 셀 %d 불량", // EN: "Bank L cell %d dead"
  /*S_FLT_FUSE*/ "퓨즈 플래그", // EN: "Fuse flag set" -- OURS, provisional
  /*S_FLT_MASK*/             "고장 마스크", // EN: "Broken mask"
  /*S_FLT_HISTORY*/          "오류 이력 있음", // EN: "Error history logged"
  /*S_MORE_FMT*/             "외 %d건", // EN: "+%d more"
  /*S_CTX_SPREAD*/           "편차 %.2f V", // EN: "spread %.2f V"
  /*S_CTX_NOW*/              "현재 %d C", // EN: "now %d C"
  /*S_CTX_FIRST_TRIP*/ "최초 잠금", // EN: "first trip" -- OURS, provisional
  /*S_TOTAL_CYCLES*/         "총 사이클", // EN: "total cycles"
  /*S_PC_LINKED*/            nullptr, // EN: "CONNECTED"
  /*S_PC_WAITING*/           nullptr, // EN: "WAITING"
  /*S_NO_PC_YET*/            nullptr, // EN: "No PC seen yet"
  /*S_LAST_SEEN_FMT*/        nullptr, // EN: "Last seen %lus ago"
  /*S_LBL_HOWTO*/            nullptr, // EN: "How to"
  /*S_LBL_BRIDGE*/           nullptr, // EN: "Bridge"
  /*S_CE_LINE2*/             "팩이 응답하지 않음", // EN: "The pack did not answer"
  /*S_LBL_TRY*/              "시도", // EN: "Try this"
  /*S_CE_TIP1*/              "팩의 LED 버튼 누르기", // EN: "Press the pack's LED button"
  /*S_CE_TIP3*/              "어댑터에 팩 다시 장착", // EN: "Re-seat the pack on the adapter"
  /*S_HINT_TURN_SELECT*/     "회전: 선택", // EN: "Turn: select"
  /*S_HINT_CLICK_OPEN*/      "클릭: 열기", // EN: "Click: open"
  /*S_HINT_BACK_TOOLS*/      "뒤로: 도구", // EN: "Back: tools"
  /*S_ABOUT_DECODER*/        nullptr, // EN: "Clean-room MultiVolt decoder"
  /*S_BUILT*/                nullptr, // EN: "Built"
  /*S_SET_BRIDGE*/           "PC 브리지", // EN: "PC bridge"
  /*S_BRIDGE_ALWAYS*/        "항상", // EN: "ALWAYS"
  /*S_BRIDGE_DEMAND*/        "필요 시", // EN: "ON DEMAND"
  /*S_BRIDGE_ON_PAGE*/       nullptr, // EN: "On demand"
  /*S_SET_CALIBRATE*/        "터치 보정", // EN: "Calibrate touch"
  /*S_CAL_TAP*/              "대상을 탭하세요", // EN: "Tap the target"
  /*S_CAL_SAVED*/            "저장됨", // EN: "Saved"
  /*S_T_TAP_OPEN*/           "탭: 열기", // EN: "Tap: open"
  /*S_T_TAP_BACK*/           "탭: 뒤로", // EN: "Tap: back"
  /*S_T_TAP_CONTINUE*/       "탭: 계속", // EN: "Tap: continue"
  /*S_T_TAP_TOGGLE*/         "탭: 전환", // EN: "Tap: toggle"
  /*S_T_TAP_BUTTON*/         "버튼을 탭하세요", // EN: "Tap a button"
  /*S_T_TITLE_BACK*/         "제목: 뒤로", // EN: "Title: back"
  /*S_T_EDGES_PAGE*/         "양쪽: 페이지", // EN: "Edges: page"
  /*S_T_EDGES_SCROLL*/       "양쪽: 스크롤", // EN: "Edges: scroll"
  /*S_T_CENTRE_ALL*/         "가운데: 전체", // EN: "Centre: all"
  /*S_T_CENTRE_TOOLS*/       "가운데: 도구", // EN: "Centre: tools"
  /*S_T_CENTRE_BACK*/        "가운데: 뒤로", // EN: "Centre: back"
  /*S_NO_FAULT_HIST*/        "고장 없음, 로그 확인", // EN: "No fault, see log" -- OURS, provisional
  /*S_SUSPECT_BANKGAP*/      "뱅크 간 불균형", // EN: "Banks out of balance" -- OURS, provisional
  /*S_ACT_MEASURE_H*/       "뱅크 H 셀 측정", // EN: "Measure bank H cells" -- OURS, provisional
  /*S_RES_RELOCKS_H*/       "재잠금: 뱅크 H 셀 저전압?", // EN: "Re-locks: a bank H cell may be low" -- OURS, provisional
  /*S_CE_SILENT_W*/         "데이터 없음", // EN: "NO DATA" -- OURS, provisional
  /*S_CE_SILENT_L2*/        "T 라인 Low", // EN: "T line held low" -- OURS, provisional
  /*S_CE_NOBUS_TIP*/        "LED 버튼 없음: 미지원", // EN: "No LED button: not supported" -- OURS, provisional
  /*S_CE_OLD_W*/            "미지원", // EN: "NOT SUPPORTED" -- OURS, provisional
  /*S_CE_OLD_L2*/           "구형 팩 프로토콜", // EN: "Older pack protocol" -- OURS, provisional
  /*S_CE_OLD_NEXT*/         "이 팩은 아직 읽을 수 없음", // EN: "This pack is not read here yet" -- OURS, provisional
  /*S_CE_PARTIAL_W*/       "읽기 불완전", // EN: "READ INCOMPLETE" -- OURS, provisional
  /*S_CE_PARTIAL_L2*/      "응답 있음, 읽기 실패", // EN: "Pack answered, a read failed" -- OURS, provisional
  /*S_CONNECT_MSG*/        "연결 중...", // EN: "Connecting..." -- = PocketOBI
};
static_assert(sizeof(STRTAB_KO) / sizeof(STRTAB_KO[0]) == S_COUNT,
              "strings_ko.h: one entry per StrId, in enum order");
#endif // ENABLE_KO
