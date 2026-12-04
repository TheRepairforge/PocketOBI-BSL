// SPDX-License-Identifier: PolyForm-Noncommercial-1.0.0
// Copyright (c) 2026 TheRepairForge
// PocketOBI-BSL — HiKOKI MV error-code classifier.
// Range map derived clean-room (D26); ships ranges + our own labels only, never a
// vendor string.
#include "errclass.h"

// The 255-code space is two near-mirror blocks (1..100 / 101..200; the +100 is a second
// set, NOT charge vs discharge) plus the Protect block (201..222). We classify by family,
// never by code%100. Order matters: the critical over-charge set is tested before the
// milder Over-Charge-1, and Intermittent Shorts before the generic ranges.
MvErrFamily mvErrFamily(int code) {
  if (code <= 0) return MVF_NONE;
  // FAULT families first (most severe / most specific).
  if (code == 8 || code == 9 || code == 108 || code == 109 ||
      code == 216 || code == 217) return MVF_OVERCHARGE;          // OC2 + Protect Over-Voltage
  if (code >= 186 && code <= 188) return MVF_SHORT;               // Intermittent Shorts
  // Broken temperature sensor: disconnect / short / resistor-detect. A physical, non-
  // transient, safety-critical sensor fault the BMS itself reports -> FAULT, but a
  // REPAIRABLE one (resolder/replace the NTC). Split out from the generic detect errors.
  if (code == 67 || code == 68 || code == 69 || code == 70 || code == 75 ||
      code == 167 || code == 168 || code == 169 || code == 170 || code == 175)
    return MVF_TEMP_SENSOR;
  // SUSPECT families.
  if ((code >= 1 && code <= 6) || (code >= 101 && code <= 106)) return MVF_OVERCHARGE1;
  if (code == 19 || (code >= 144 && code <= 149) || code == 206 || code == 207) return MVF_OVERCURRENT;
  if (code == 11 || code == 12 || (code >= 51 && code <= 60) || code == 82 || code == 83 ||
      code == 89 || (code >= 151 && code <= 160) || code == 182 || code == 183 ||
      code == 189 || code == 201 || code == 202) return MVF_HIGH_TEMP;
  if (code == 78 || code == 79 || code == 80 || code == 85 ||
      code == 178 || code == 179 || code == 180 || code == 185) return MVF_UNBALANCE;
  if (code >= 21 && code <= 26) return MVF_CELL_ABNORMAL;
  // OTHER detect errors (current / cell-voltage / VIN12 / bank-voltage) — often SECONDARY
  // to another fault or transient, so ambiguous -> SUSPECT (the thermistor ones split off
  // above to FAULT). 71/171 are empty placeholders and fall through to MVF_NONE.
  if (code == 72 || code == 73 || code == 74 || code == 76 ||
      code == 172 || code == 173 || code == 174 || code == 176) return MVF_SYSTEM;
  if (code == 221 || code == 222) return MVF_BROKEN_DETECT;
  // INFO families.
  if ((code >= 28 && code <= 43) || (code >= 128 && code <= 143) ||
      code == 211 || code == 212 || code == 90 || code == 190) return MVF_OVERDISCHARGE;
  if ((code >= 14 && code <= 17) || (code >= 162 && code <= 165)) return MVF_PARTIAL_CHG;
  return MVF_NONE;                                                // empty index / uncharacterised
}

MvErrClass mvErrClass(MvErrFamily f) {
  switch (f) {
    case MVF_OVERCHARGE:
    case MVF_SHORT:
    case MVF_TEMP_SENSOR:
      return MVC_FAULT;
    case MVF_OVERCHARGE1:
    case MVF_OVERCURRENT:
    case MVF_HIGH_TEMP:
    case MVF_UNBALANCE:
    case MVF_CELL_ABNORMAL:
    case MVF_SYSTEM:
    case MVF_BROKEN_DETECT:
      return MVC_SUSPECT;
    default:
      return MVC_INFO;                                            // OVERDISCHARGE / PARTIAL_CHG / NONE
  }
}

bool mvErrNonResettable(MvErrFamily f) { return f == MVF_OVERCHARGE; }

const char* mvErrFamilyLabel(MvErrFamily f) {
  switch (f) {
    case MVF_OVERCHARGE:    return "Over-charge";
    case MVF_SHORT:         return "Internal short";
    case MVF_TEMP_SENSOR:   return "Temp sensor";
    case MVF_OVERCHARGE1:   return "Over-charge 1";
    case MVF_OVERCURRENT:   return "Over-current";
    case MVF_HIGH_TEMP:     return "High temp";
    case MVF_UNBALANCE:     return "Unbalance";
    case MVF_CELL_ABNORMAL: return "Cell abnormal";
    case MVF_SYSTEM:        return "Sensor error";
    case MVF_BROKEN_DETECT: return "Broken flag";
    case MVF_OVERDISCHARGE: return "Over-discharge";
    case MVF_PARTIAL_CHG:   return "Partial charge";
    default:                return "-";
  }
}
