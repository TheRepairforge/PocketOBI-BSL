// hostsim (PocketOBI-BSL): the REAL decode.cpp / verdict.cpp / errclass.cpp / reset.cpp run on the
// register frames of real packs (packs.json, captured on the bench). A fake bus answers
// mvWake()/mvReadRegister() from those frames; readAllData() and computeVerdict() run unchanged.
//
// Input on stdin, one pack per block:
//   PACK <name>
//   R <reg> <n> <v0> ... <vn-1>      (a register that answered)
//   R <reg> -                         (a register that did not answer)
//   SURVIVED                          (optional: this pack's lock survived a full reset run this
//                                      session, the memory reset.cpp keeps, D84; set after the read)
//   END
// Output: one line per pack, "<name> key=value ...", parsed by test_packs.py.
//
// Build and run: python tools/hostsim/test_packs.py (README.md). Wrapped in POCKETOBI_HOSTSIM like
// reset_test_main.cpp: PlatformIO compiles every .cpp under the firmware root (check 6, D34).
#ifdef POCKETOBI_HOSTSIM
#include "pocketobi_bsl.h"
#include "protocol.h"
#include "decode.h"
#include "verdict.h"
#include "reset.h"
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <map>
#include <string>
#include <vector>

MVBatteryData bat;
Verdict verdict = V_UNKNOWN;
const char* tr(StrId) { return ""; }
const char* trEn(StrId) { return ""; }

static unsigned long g_ms = 0;
unsigned long millis() { return g_ms; }
void delay(unsigned long ms) { g_ms += ms; }
void delayMicroseconds(unsigned int) {}
void pinMode(int, int) {}
int digitalRead(int) { return HIGH; }
void digitalWrite(int, int) {}

// reg -> fields; a register absent from the map does not answer.
static std::map<int, std::vector<long>> g_regs;

bool mvIsCanned() { return false; }
uint8_t mvLastWake = MW_OK;     // protocol.cpp is not linked (decode.cpp's mvCommErrorClass reads it)
bool mvWake() { return true; }
int mvReadRegister(int reg, long *out, int maxN) {
  auto it = g_regs.find(reg);
  if (it == g_regs.end()) return -1;
  int n = (int)it->second.size() < maxN ? (int)it->second.size() : maxN;
  for (int i = 0; i < n; i++) out[i] = it->second[i];
  return n;
}

static long mV(float v) { return std::isfinite(v) ? lroundf(v * 1000.0f) : -999999; }

static void report(const std::string &name, bool survived) {
  bool ok = readAllData();
  if (ok && survived) bat.maskSurvivedReset = true;   // what resetSurvivedFor() gives after a run
  Verdict v = ok ? computeVerdict(bat) : V_UNKNOWN;
  bool known = false;
  bool maker = mvMakerBroken(bat.modelId, bat.lockFlags, &known);
  printf("%s valid=%d model=%u is18=%d packV=%ld bankL=%ld bankH=%ld cells=%ld,%ld,%ld,%ld,%ld"
         " spread=%ld lock=%02X,%02X,%02X,%02X,%02X,%02X,%02X answered1016=%d"
         " verdict=%d reason=%d action=%d rc=%d nonres=%d packLocked=%d maker=%d makerKnown=%d"
         " soc=%ld fuse=%d crit=%d codeFault=%d codeSuspect=%d faultFam=%u suspectFam=%u"
         " charges=%u codes=",
         name.c_str(), (int)ok, bat.modelId, (int)bat.is18V, mV(bat.packV), mV(bat.bankLV),
         mV(bat.bankHV), mV(bat.cellL[0]), mV(bat.cellL[1]), mV(bat.cellL[2]), mV(bat.cellL[3]),
         mV(bat.cellL[4]), mV(bat.cellSpreadL), bat.lockFlags[0], bat.lockFlags[1],
         bat.lockFlags[2], bat.lockFlags[3], bat.lockFlags[4], bat.lockFlags[5], bat.lockFlags[6],
         (int)bat.answered1016, (int)v, (int)verdictReason(bat, v), (int)verdictAction(bat, v),
         (int)resetConfidence(bat, v), (int)resetNonResettableWarning(bat),
         (int)mvPackLocked(bat.modelId, bat.lockFlags), (int)maker, (int)known,
         std::isfinite(bat.socPct) ? lroundf(bat.socPct) : -1, (int)bat.fuseBlown,
         (int)bat.criticalOverCharge, (int)bat.codeFault, (int)bat.codeSuspect, bat.faultFam,
         bat.suspectFam, bat.chargeCount);
  for (int i = 0; i < bat.errorCodeCount; i++) printf("%s%u", i ? "," : "", bat.errorCode[i]);
  printf(" stored=%d storedBankL=%ld storedBankH=%ld", (int)bat.storedValid,
         mV(bat.storedBankLV), mV(bat.storedBankHV));
  printf(" temp=%d current=%ld storedTemp=%d storedCurrent=%ld tripValid=%d"
         " trip=%02X,%02X,%02X,%02X,%02X,%02X tripIo=%u,%u tripFuse=%d tripClass=%d\n",
         (int)bat.tempC, bat.currentRaw, (int)bat.storedTempC, bat.storedCurrentRaw,
         (int)bat.tripValid, bat.tripFlags[0], bat.tripFlags[1], bat.tripFlags[2], bat.tripFlags[3],
         bat.tripFlags[4], bat.tripFlags[5], bat.tripIo[0], bat.tripIo[1], (int)bat.tripFuse,
         (int)mvTripClass(bat.modelId, bat.tripFlags));
}

int main() {
  static char line[4096];
  std::string name;
  bool survived = false;
  while (fgets(line, sizeof line, stdin)) {
    char *s = line;
    if (!strncmp(s, "PACK ", 5)) {
      name = s + 5;
      while (!name.empty() && (name.back() == '\n' || name.back() == '\r')) name.pop_back();
      g_regs.clear();
      survived = false;
    } else if (!strncmp(s, "SURVIVED", 8)) {
      survived = true;
    } else if (!strncmp(s, "R ", 2)) {
      char *p = s + 2;
      int reg = (int)strtol(p, &p, 10);
      while (*p == ' ') p++;
      if (*p == '-') continue;
      int n = (int)strtol(p, &p, 10);
      std::vector<long> v;
      for (int i = 0; i < n; i++) v.push_back(strtol(p, &p, 10));
      g_regs[reg] = v;
    } else if (!strncmp(s, "END", 3)) {
      report(name, survived);
    }
  }
  return 0;
}
#endif
