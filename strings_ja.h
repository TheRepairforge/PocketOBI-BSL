#pragma once
// Japanese string column (DECISIONS.md D19/D33/D41). Compiled only when ENABLE_JA=1.
//
// One entry per StrId, in enum order (a static_assert below checks the count). Each
// line carries the English source as a comment so a translator does not have to open
// strings_i18n.h. nullptr = not translated: the UI shows the English string. The Debug,
// PC Bridge and About screens stay English on purpose (D33), so their own strings are nullptr.
//
// THESE TRANSLATIONS ARE NOT REVIEWED BY A NATIVE SPEAKER. They are best-effort and
// published that way on purpose; corrections are very welcome (see D33's call for help).
//
// Kept out of strings_i18n.h on purpose: STRTAB stays four-wide (EN/FR/DE/ES) for PackScope's
// catalogue tooling, and Japanese only exists in the ENABLE_CJK build.
//
// Every non-ASCII character used here needs a glyph in glyphs_ja.h. After editing this
// file, regenerate it from the private root:
//   python PocketOBI/tools/gen_cjk_glyphs.py --tree PocketOBI-BSL
// A character with no glyph draws as a hollow box on the device. A string longer than 63
// bytes does not fit the firmware's text buffers (the generator refuses it).
#include "strings_i18n.h"

#if ENABLE_JA
const char* const STRTAB_JA[] = {
  /*S_DASHBOARD*/            "ダッシュボード", // EN: "Dashboard"
  /*S_CELLS_BANKS*/          "セル / バンク", // EN: "Cells / Banks"
  /*S_FAULTS*/               "故障", // EN: "Faults"
  /*S_HEALTHY*/              "正常", // EN: "HEALTHY"
  /*S_UNLOCK*/               "ロック解除", // EN: "UNLOCK"
  /*S_SUSPECT*/              "要確認", // EN: "CHECK"
  /*S_HARDWARE_FIX*/         "ハード修理", // EN: "HARDWARE FIX"
  /*S_NO_PACK*/              "パックなし", // EN: "NO PACK"
  /*S_PACK*/                 "パック", // EN: "Pack"
  /*S_MODEL*/                "型式", // EN: "Model"
  /*S_TEMP*/                 "温度", // EN: "Temp"
  /*S_CHARGES*/              "充電回数", // EN: "Charges"
  /*S_VERDICT*/              "判定", // EN: "Verdict"
  /*S_BANK_L*/               "バンクL", // EN: "Bank L"
  /*S_BANK_H*/               "バンクH", // EN: "Bank H"
  /*S_TOTAL_ONLY*/           "合計のみ", // EN: "total only"
  /*S_DEAD_CELL*/            "不良", // EN: "DEAD"
  /*S_SPREAD*/               "セル間差", // EN: "Spread"
  /*S_SUM_OK*/               "合計OK", // EN: "sum OK"
  /*S_SUM_BAD*/              "合計不一致", // EN: "sum MISMATCH"
  /*S_NO_FAULT*/             "異常なし", // EN: "No fault detected"
  /*S_FAULT_DEAD*/           "セル不良", // EN: "Dead cell"
  /*S_FAULT_FUSE*/ "ヒューズフラグ", // EN: "Fuse flag set" -- OURS, provisional
  /*S_FAULT_OVERCHG*/        "過充電 (重大)", // EN: "Over-charge (crit)"
  /*S_FAULT_IMB*/            "セル不均衡", // EN: "Cell imbalance"
  /*S_FAULT_LOCK*/           "ロック (固定)", // EN: "Locked (hard)"
  /*S_FAULT_RELOCK*/         "再ロック (リセット後)", // EN: "Re-locked (reset)"
  /*S_FAULT_SHORT*/          "内部ショート", // EN: "Internal short"
  /*S_FAULT_SENSOR*/         "温度センサ異常", // EN: "Temp sensor fault"
  /*S_FAULT_CODE*/           "故障コード記録", // EN: "Fault code logged"
  /*S_REPAIR_LOCK*/          "誤ロックの可能性?", // EN: "False lockout?"
  /*S_REPAIR_OD*/            "過放電", // EN: "Over-discharge"
  /*S_SUSPECT_TEMP*/         "温度イベント - 再確認", // EN: "Temp event - recheck"
  /*S_SUSPECT_CURRENT*/      "過電流イベント", // EN: "Over-current event"
  /*S_SUSPECT_UNBAL*/        "不均衡を記録", // EN: "Unbalance logged"
  /*S_SUSPECT_CHECK*/        "エラーログを確認", // EN: "Check error log"
  /*S_SUSPECT_LOCK*/         "不明なロック", // EN: "Unknown lock flag" -- OURS, provisional
  /*S_LC_OVERVOLT*/ "過電圧ラッチ", // EN: "Over-voltage latch" -- OURS, provisional
  /*S_LC_CELL*/ "セル異常ラッチ", // EN: "Cell fault latch" -- OURS, provisional
  /*S_LC_IMBALANCE*/ "不均衡ラッチ", // EN: "Imbalance latch" -- OURS, provisional
  /*S_LC_OVERDISCH*/ "過放電ラッチ", // EN: "Over-discharge latch" -- OURS, provisional
  /*S_LC_CHARGE*/ "充電ラッチ", // EN: "Charge latch" -- OURS, provisional
  /*S_LC_CURRENT*/ "過電流ラッチ", // EN: "Over-current latch" -- OURS, provisional
  /*S_LC_THERMAL*/ "温度ラッチ", // EN: "Temperature latch" -- OURS, provisional
  /*S_FLT_MAKER*/ "メーカー判定: 故障", // EN: "Maker check: broken" -- OURS, provisional
  /*S_FLT_PACKLOCK*/ "パックロック有効", // EN: "Pack lock active" -- OURS, provisional
  /*S_CTX_CLEARABLE*/ "ベンチで解除済", // EN: "bench-cleared" -- OURS, provisional
  /*S_SOC_EST*/ "残量 (推定)", // EN: "Charge (est.)" -- OURS, provisional
  /*S_ACT_USE*/              "使用可能", // EN: "Ready to use"
  /*S_ACT_UNLOCK*/           "リセットを試す", // EN: "Try reset (unlock)"
  /*S_ACT_RECHARGE*/         "充電する", // EN: "Recharge the pack"
  /*S_ACT_INVESTIGATE*/      "再読込 / ログ確認", // EN: "Re-read / check log"
  /*S_ACT_REPAIR_SENSOR*/    "温度センサを修理", // EN: "Repair temp sensor"
  /*S_ACT_REPLACE_CELL*/     "セルを交換", // EN: "Replace cell group"
  /*S_ACT_REBALANCE*/        "低速充電して再確認", // EN: "Slow-charge, recheck"
  /*S_ACT_CHECK_FUSE*/       "再読込・続けば開封", // EN: "Re-read; if set, open" -- OURS, provisional
  /*S_ACT_SCRAP*/            "復旧は困難", // EN: "Likely unrecoverable"
  /*S_RESET_LIKELY*/         "リセット: 解除見込み", // EN: "Reset: should clear"
  /*S_RESET_NA*/             "リセット: ロックなし", // EN: "Reset: no lockout"
  /*S_WARN_NORESET*/         "リセットでは直らない", // EN: "Reset won't clear"
  /*S_RESET*/                "リセット", // EN: "RESET"
  /*S_RESET_BENCH*/          "このビルドでは無効", // EN: "Not in this build" -- OURS, provisional
  /*S_RESET_DONE*/           "ロック解除済み", // EN: "Lockout cleared"
  /*S_USAGE*/                "使用状況", // EN: "Usage"
  /*S_CATEGORY*/             "カテゴリ", // EN: "Category"
  /*S_ID*/                   "ID", // EN: "ID"
  /*S_USES*/                 "回数", // EN: "Uses"
  /*S_NO_USAGE*/             "使用データなし", // EN: "No usage data"
  /*S_SINGLE*/               "単一バンク", // EN: "single bank"
  /*S_DUAL*/                 "デュアルバンク", // EN: "dual bank"
  /*S_FIXTURE*/              "FIXTURE", // EN: "FIXTURE"
  /*S_HINT_TURN*/            "回す＝ページ", // EN: "Turn: page"
  /*S_18V*/                  "18V", // EN: "18V"
  /*S_36V*/                  "36V", // EN: "36V"
  /*S_18V_NOM*/              "公称18V", // EN: "18 V nominal"
  /*S_36V_NOM*/              "公称36V", // EN: "36 V nominal"
  /*S_LAUNCHER_BATTERY*/     "バッテリー", // EN: "Battery"
  /*S_LAUNCHER_REPAIR*/      "修理", // EN: "Repair"
  /*S_LAUNCHER_TOOLS*/       "ツール", // EN: "Tools"
  /*S_LAUNCHER_ABOUT*/       "バージョン情報", // EN: "About"
  /*S_HINT_BACK*/            "戻る＝メニュー", // EN: "Back: menu"
  /*S_RESET_LOCKOUT_Q*/      "ロックをリセット?", // EN: "Reset lockout?"
  /*S_CMD_SENT*/             "コマンド:", // EN: "Command:"
  /*S_CLICK_CONFIRM*/        "クリック＝確定", // EN: "Click: confirm"
  /*S_TURN_CANCEL*/          "回す＝中止", // EN: "Turn: cancel"
  /*S_HINT_CLICK_CONTINUE*/  "クリック＝続行", // EN: "Click: continue"
  /*S_RESET_RESULT_HDR*/     "リセット結果", // EN: "Reset result"
  /*S_BEFORE*/               "前", // EN: "Before"
  /*S_AFTER*/                "後", // EN: "After"
  /*S_LOCKEDV*/              "ロック中", // EN: "LOCKED"
  /*S_OKSTATE*/              "正常", // EN: "OK"
  /*S_UNCHANGED*/            "ロックのまま", // EN: "Still locked"
  /*S_NO_LOCKOUT*/           "解除するものなし", // EN: "Nothing to clear"
  /*S_HINT_CLICK_BACK*/      "クリック＝戻る", // EN: "Click: back"
  /*S_TOOL_BRIDGE*/          "PCブリッジ", // EN: "PC Bridge"
  /*S_TOOL_DEBUG*/           "デバッグ / 生データ", // EN: "Debug / raw"
  /*S_TOOL_SETTINGS*/        "設定", // EN: "Settings"
  /*S_SET_FLIP*/             "画面反転", // EN: "Flip screen"
  /*S_SET_LANG*/             "言語", // EN: "Language"
  /*S_HINT_TOGGLE*/          "クリック＝切替", // EN: "Click: toggle"
  /*S_PC_MODE*/              nullptr, // EN: "PC MODE"
  /*S_BRIDGE_ALWAYS_ON*/     nullptr, // EN: "Always running"
  /*S_PC_HELP1*/             nullptr, // EN: "Plug USB into the PC"
  /*S_PC_HELP2*/             nullptr, // EN: "Open PackScope"
  /*S_PC_HELP3*/             nullptr, // EN: "computer."
  /*S_NO_DATA*/              nullptr, // EN: "No data"
  /*S_COMM_ERROR_HDR*/       "通信エラー", // EN: "Comm error"
  /*S_NO_RESPONSE*/          "応答なし", // EN: "No response"
  /*S_CHECK_WIRING*/         "T/V/LS配線を確認", // EN: "Check T/V/LS wiring"
  /*S_IDENTITY*/             "識別情報", // EN: "Identity"
  /*S_SERIAL*/               "シリアル", // EN: "Serial"
  /*S_MFG_DATE*/             "製造日", // EN: "Produced"
  /*S_UNKNOWNV*/             "?", // EN: "?"
  /*S_SW_VERSION*/           "SWバージョン", // EN: "SW VERSION"
  /*S_WAKE_TIME*/            "起動時間", // EN: "Wake time"
  /*S_WORK_36V*/             "36V稼働", // EN: "Work 36V"
  /*S_WORK_18_BL*/           "18V BL稼働", // EN: "Work 18V BL"
  /*S_WORK_18_BRUSH*/        "18Vブラシ稼働", // EN: "Work 18V brush"
  /*S_HINT_CLICK_TOOLS*/     "クリック＝ツール", // EN: "Click: tools"
  /*S_RANK*/                 "#", // EN: "#"
  /*S_HINT_CLICK_ALL*/       "クリック＝全て", // EN: "Click: all"
  /*S_HINT_TURN_SCROLL*/     "回す＝スクロール", // EN: "Turn: scroll"
  /*S_LBL_ACTION*/           "推奨アクション", // EN: "Recommended action"
  /*S_LBL_CONFIDENCE*/       "リセット成功見込み", // EN: "Reset confidence"
  /*S_RC_LIKELY_W*/          "解除できる見込み", // EN: "Should clear"
  /*S_RC_FUTILE_W*/          "解除できない", // EN: "Won't clear"
  /*S_RC_NONE_W*/            "リセット不要", // EN: "Nothing to reset"
  /*S_RC_LIKELY_WHY*/        "解除可能性の高いロック", // EN: "Likely-clearable lockout"
  /*S_RC_FUTILE_WHY*/        "過充電: リセットでは直らない", // EN: "Over-charge: reset won't fix it"
  /*S_RC_NONE_WHY*/          "ロックフラグなし", // EN: "No lockout flag set"
  /*S_RC_POSSIBLE_W*/        "解除できる可能性", // EN: "May clear" -- OURS, provisional
  /*S_RC_POSSIBLE_WHY*/      "未検証: 再ロックの可能性", // EN: "Not bench-proven: may re-lock" -- OURS, provisional
  /*S_LBL_WHAT*/             "実行内容", // EN: "What happens"
  /*S_WHAT_LINE1*/           "ロックフラグのみ解除", // EN: "Clears only the lockout flag"
  /*S_WHAT_LINE2*/           "最大4回試行し再読込", // EN: "Up to 4 tries, then re-read"
  /*S_BTN_CANCEL*/           "中止", // EN: "Cancel"
  /*S_BTN_RESET*/            "リセット", // EN: "Reset"
  /*S_RESETTING*/            "リセット中", // EN: "Resetting"
  /*S_ATTEMPT*/              "試行", // EN: "Attempt"
  /*S_KEEP_PACK*/            "パックを接続したまま", // EN: "Keep the pack connected"
  /*S_PLEASE_WAIT*/          "お待ちください", // EN: "Please wait"
  /*S_RES_CLEARED*/          "解除完了", // EN: "CLEARED"
  /*S_RES_STILL*/            "まだロック中", // EN: "STILL LOCKED"
  /*S_RES_NONE*/             "ロックなし", // EN: "NO LOCKOUT"
  /*S_RES_NOT_SENT*/         "未送信", // EN: "NOT SENT"
  /*S_RES_RELOCKS*/          "再ロック: 実故障", // EN: "Re-locks: real fault"
  /*S_LBL_VERDICT_NOW*/      "現在の判定", // EN: "Verdict now"
  /*S_LBL_NEXT*/             "次の手順", // EN: "Next step"
  /*S_FAM_NONE*/             "その他のコード", // EN: "Other code"
  /*S_FAM_OVERCHARGE*/       "過充電", // EN: "Over-charge"
  /*S_FAM_SHORT*/            "内部ショート", // EN: "Internal short"
  /*S_FAM_TEMP_SENSOR*/      "温度センサ", // EN: "Temp sensor"
  /*S_FAM_OVERCHARGE1*/      "過充電1", // EN: "Over-charge 1"
  /*S_FAM_OVERCURRENT*/      "過電流", // EN: "Over-current"
  /*S_FAM_HIGH_TEMP*/        "高温", // EN: "High temp"
  /*S_FAM_UNBALANCE*/        "不均衡", // EN: "Unbalance"
  /*S_FAM_CELL_ABNORMAL*/    "セル異常", // EN: "Cell abnormal"
  /*S_FAM_SYSTEM*/           "センサ異常", // EN: "Sensor error"
  /*S_FAM_BROKEN*/           "故障フラグ", // EN: "Broken flag"
  /*S_FAM_OVERDISCHARGE*/    "過放電", // EN: "Over-discharge"
  /*S_FAM_PARTIAL*/          "部分充電", // EN: "Partial charge"
  /*S_FLT_CELL_DEAD*/        "バンクL セル%d不良", // EN: "Bank L cell %d dead"
  /*S_FLT_FUSE*/ "ヒューズフラグ", // EN: "Fuse flag set" -- OURS, provisional
  /*S_FLT_MASK*/             "故障マスク", // EN: "Broken mask"
  /*S_FLT_HISTORY*/          "エラー履歴あり", // EN: "Error history logged"
  /*S_MORE_FMT*/             "他%d件", // EN: "+%d more"
  /*S_CTX_SPREAD*/           "差 %.2f V", // EN: "spread %.2f V"
  /*S_CTX_NOW*/              "現在 %d C", // EN: "now %d C"
  /*S_CTX_FIRST_TRIP*/ "初回ロック", // EN: "first trip" -- OURS, provisional
  /*S_TOTAL_CYCLES*/         "総サイクル", // EN: "total cycles"
  /*S_PC_LINKED*/            nullptr, // EN: "CONNECTED"
  /*S_PC_WAITING*/           nullptr, // EN: "WAITING"
  /*S_NO_PC_YET*/            nullptr, // EN: "No PC seen yet"
  /*S_LAST_SEEN_FMT*/        nullptr, // EN: "Last seen %lus ago"
  /*S_LBL_HOWTO*/            nullptr, // EN: "How to"
  /*S_LBL_BRIDGE*/           nullptr, // EN: "Bridge"
  /*S_CE_LINE2*/             "パックが応答しません", // EN: "The pack did not answer"
  /*S_LBL_TRY*/              "試すこと", // EN: "Try this"
  /*S_CE_TIP1*/              "パックのLEDボタンを押す", // EN: "Press the pack's LED button"
  /*S_CE_TIP3*/              "アダプタに挿し直す", // EN: "Re-seat the pack on the adapter"
  /*S_HINT_TURN_SELECT*/     "回す＝選択", // EN: "Turn: select"
  /*S_HINT_CLICK_OPEN*/      "クリック＝開く", // EN: "Click: open"
  /*S_HINT_BACK_TOOLS*/      "戻る＝ツール", // EN: "Back: tools"
  /*S_ABOUT_DECODER*/        nullptr, // EN: "Clean-room MultiVolt decoder"
  /*S_BUILT*/                nullptr, // EN: "Built"
  /*S_SET_BRIDGE*/           "PCブリッジ", // EN: "PC bridge"
  /*S_BRIDGE_ALWAYS*/        "常時", // EN: "ALWAYS"
  /*S_BRIDGE_DEMAND*/        "必要時", // EN: "ON DEMAND"
  /*S_BRIDGE_ON_PAGE*/       nullptr, // EN: "On demand"
  /*S_SET_CALIBRATE*/        "タッチ調整", // EN: "Calibrate touch"
  /*S_CAL_TAP*/              "ターゲットをタップ", // EN: "Tap the target"
  /*S_CAL_SAVED*/            "保存しました", // EN: "Saved"
  /*S_T_TAP_OPEN*/           "タップ＝開く", // EN: "Tap: open"
  /*S_T_TAP_BACK*/           "タップ＝戻る", // EN: "Tap: back"
  /*S_T_TAP_CONTINUE*/       "タップ＝続行", // EN: "Tap: continue"
  /*S_T_TAP_TOGGLE*/         "タップ＝切替", // EN: "Tap: toggle"
  /*S_T_TAP_BUTTON*/         "ボタンをタップ", // EN: "Tap a button"
  /*S_T_TITLE_BACK*/         "タイトル＝戻る", // EN: "Title: back"
  /*S_T_EDGES_PAGE*/         "左右＝ページ", // EN: "Edges: page"
  /*S_T_EDGES_SCROLL*/       "左右＝スクロール", // EN: "Edges: scroll"
  /*S_T_CENTRE_ALL*/         "中央＝全て", // EN: "Centre: all"
  /*S_T_CENTRE_TOOLS*/       "中央＝ツール", // EN: "Centre: tools"
  /*S_T_CENTRE_BACK*/        "中央＝戻る", // EN: "Centre: back"
  /*S_NO_FAULT_HIST*/        "異常なし・ログ確認", // EN: "No fault, see log" -- OURS, provisional
  /*S_SUSPECT_BANKGAP*/      "バンク間の不均衡", // EN: "Banks out of balance" -- OURS, provisional
  /*S_ACT_MEASURE_H*/       "バンクHのセルを測定", // EN: "Measure bank H cells" -- OURS, provisional
  /*S_RES_RELOCKS_H*/       "再ロック: バンクHのセル低下?", // EN: "Re-locks: a bank H cell may be low" -- OURS, provisional
  /*S_CE_SILENT_W*/         "データなし", // EN: "NO DATA" -- OURS, provisional
  /*S_CE_SILENT_L2*/        "T線がLow", // EN: "T line held low" -- OURS, provisional
  /*S_CE_NOBUS_TIP*/        "LEDボタンなし: 非対応", // EN: "No LED button: not supported" -- OURS, provisional
  /*S_CE_OLD_W*/            "非対応", // EN: "NOT SUPPORTED" -- OURS, provisional
  /*S_CE_OLD_L2*/           "旧プロトコルのパック", // EN: "Older pack protocol" -- OURS, provisional
  /*S_CE_OLD_NEXT*/         "このパックはまだ読めません", // EN: "This pack is not read here yet" -- OURS, provisional
  /*S_CE_PARTIAL_W*/       "読込不完全", // EN: "READ INCOMPLETE" -- OURS, provisional
  /*S_CE_PARTIAL_L2*/      "応答あり・読込失敗", // EN: "Pack answered, a read failed" -- OURS, provisional
  /*S_CONNECT_MSG*/        "接続中...", // EN: "Connecting..." -- = PocketOBI
};
static_assert(sizeof(STRTAB_JA) / sizeof(STRTAB_JA[0]) == S_COUNT,
              "strings_ja.h: one entry per StrId, in enum order");
#endif // ENABLE_JA
