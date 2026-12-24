// hostsim (PocketOBI-BSL): the REAL reset.cpp / decode.cpp / verdict.cpp / errclass.cpp, compiled on
// a PC against a fake pack bus. mvWake()/mvReadRegister() answer from scripted register arrays; the
// R1012 frames reset.cpp bit-bangs on MV_TX_PIN are decoded back from the pin levels it sets, so a
// "write" here is exactly what would leave the board. Prints one PASS/FAIL line per check.
//
// Build and run: python tools/hostsim/test_reset.py (README.md). HOSTSIM_OLD_API skips the checks
// that need the reset.h API added with them (refusal reason, expected identity, write record), so
// the same file can be run against an older tree to show which checks it fails.
// PlatformIO compiles every .cpp under the firmware root (src_dir = .), so the whole file sits
// behind POCKETOBI_HOSTSIM, which only test_reset.py defines (check_structure check 6, D34).
#ifdef POCKETOBI_HOSTSIM
#include "pocketobi_bsl.h"
#include "protocol.h"
#include "decode.h"
#include "verdict.h"
#include "reset.h"
#include "bridge.h"
#include <cmath>
#include <deque>
#include <string>
#include <vector>

MVBatteryData bat;
Verdict verdict = V_UNKNOWN;
const char* tr(StrId) { return ""; }
const char* trEn(StrId) { return ""; }

// ---------------- USB serial + screen, for bridge.cpp ----------------
static std::deque<uint8_t> g_rx;                // PC -> device
static std::vector<uint8_t> g_txBytes;          // device -> PC
int HostSerial::available() { return (int)g_rx.size(); }
int HostSerial::peek() { return g_rx.empty() ? -1 : g_rx.front(); }
int HostSerial::read() { if (g_rx.empty()) return -1; int b = g_rx.front(); g_rx.pop_front(); return b; }
size_t HostSerial::write(uint8_t b) { g_txBytes.push_back(b); return 1; }
HostSerial Serial;
int lastRenderedState = -1;
void render() {}

// ---------------- clock + TX pin ----------------
static unsigned long g_ms = 0, g_us = 0;
static int g_tx = LOW, g_bit = -1, g_cur = 0;
static std::string g_frame;
static void onFrame(const std::string &f);

unsigned long millis() { return g_ms + g_us / 1000; }
void delay(unsigned long ms) { g_ms += ms; }
void pinMode(int, int) {}
int digitalRead(int) { return HIGH; }
void digitalWrite(int pin, int v) { if (pin == MV_TX_PIN) g_tx = v; }
// Every bit of reset.cpp's 9600-baud TX is one delayMicroseconds(104): sample the line there.
// The TX pin is the true line: HIGH = space (start bit, data 0), LOW = mark (idle, stop, data 1).
void delayMicroseconds(unsigned int us) {
  g_us += us;
  if (us != 104) return;
  if (g_bit < 0) { if (g_tx == HIGH) { g_bit = 0; g_cur = 0; } return; }
  if (g_bit < 8) { if (g_tx == LOW) g_cur |= 1 << g_bit; g_bit++; return; }
  g_bit = -1;                                   // stop bit
  g_frame += (char)g_cur;
  if (g_frame.size() >= 4 && g_frame.compare(g_frame.size() - 4, 4, "\r\n\r\n") == 0) {
    onFrame(g_frame);
    g_frame.clear();
  }
}

// ---------------- fake packs ----------------
struct Pack {
  std::vector<long> r1001, r1003, r1004, r1009, r1010, r1016;   // r1016 empty = does not answer
  bool mute1016AfterWrite = false;   // R1016 stops answering once the pack has been written
  int fail1016 = 0;             // the next N R1016 reads get no valid frame (bench: #3 missed one, 2026-12-01)
  int clearAfter = -1;          // R1012 writes after which R1004[20] reads 0 (-1 = never)
  int clearAllAfter = -1;       // R1012 writes after which R1004[17..22] all read 0 (-1 = never)
  int setOtherIdx = -1;         // on that clear, also set R1004 field [idx] = setOtherVal
  long setOtherVal = 0;
  bool mute1003 = false;
  bool mute1001 = false;        // R1001 (identity) does not answer
  int writes = 0;
};
static Pack g_pack[2];
static int g_cur_pack = 0;
static int g_totalWrites = 0, g_badFrames = 0;
static int g_swapAfter = -1;                    // total writes after which pack B is attached
static int g_muteAfter = -1, g_muteSkip = 0, g_muteCount = 0;   // wakes failing after N writes
static int g_swapAtWake = -1, g_wakes = 0;     // the N-th wake since attach() finds pack B
static bool g_lastWakeOk = false;
static int g_relockAtWake = -1;                 // the N-th wake after the last write sets R1004[20] again
static int g_wakesSinceWrite = 0;

static void onFrame(const std::string &f) {
  int reg = 0, n = 0, val = 0, cs = 0;
  if (sscanf(f.c_str(), "R%d\r\n%d\r\n%d\r\n%d", &reg, &n, &val, &cs) != 4 || reg != 1012 ||
      n != 2 || cs != val || (val != 50 && val != 51)) { g_badFrames++; return; }
  g_totalWrites++;
  g_wakesSinceWrite = 0;
  Pack &p = g_pack[g_cur_pack];
  p.writes++;
  if (p.clearAfter > 0 && p.writes >= p.clearAfter && p.r1004[19] != 0) {
    p.r1004[19] = 0;
    if (p.setOtherIdx >= 0) p.r1004[p.setOtherIdx] = p.setOtherVal;
  }
  if (p.clearAllAfter > 0 && p.writes >= p.clearAllAfter)
    for (int i = 16; i <= 21; i++) p.r1004[i] = 0;
  if (g_swapAfter > 0 && g_totalWrites == g_swapAfter) g_cur_pack = 1;
}

bool mvIsCanned() { return false; }
bool mvWake() {
  bool ok = true;
  if (++g_wakes == g_swapAtWake) g_cur_pack = 1;
  if (g_totalWrites > 0 && ++g_wakesSinceWrite == g_relockAtWake) g_pack[g_cur_pack].r1004[19] = 0x80;
  if (g_muteAfter >= 0 && g_totalWrites >= g_muteAfter) {
    if (g_muteSkip > 0) g_muteSkip--;
    else if (g_muteCount > 0) { g_muteCount--; ok = false; }
  }
  g_lastWakeOk = ok;
  mvLastWake = ok ? MW_OK : MW_MUTE;
  return ok;
}
uint8_t mvLastWake = MW_OK;                    // protocol.cpp is not linked: the fake wake sets it
static int g_reads = 0;                         // mvReadRegister() calls, answered or not
int mvReadRegister(int reg, long *out, int maxN) {
  g_reads++;
  if (!g_lastWakeOk) return -1;
  Pack &p = g_pack[g_cur_pack];
  const std::vector<long> *v = nullptr;
  switch (reg) {
    case 1001: if (p.mute1001) return -1; v = &p.r1001; break;
    case 1003: if (p.mute1003) return -1; v = &p.r1003; break;
    case 1004: v = &p.r1004; break;
    case 1009: v = &p.r1009; break;
    case 1010: v = &p.r1010; break;
    case 1016:
      if (p.r1016.empty() || (p.mute1016AfterWrite && p.writes > 0)) return -1;
      if (p.fail1016 > 0) { p.fail1016--; return -1; }
      v = &p.r1016; break;
    default: return -1;
  }
  int n = (int)v->size() < maxN ? (int)v->size() : maxN;
  for (int i = 0; i < n; i++) out[i] = (*v)[i];
  return n;
}

// ---------------- fixtures (register shapes as the bench packs answer them) ----------------
static std::vector<long> R1001(int model, int serialTail) {
  return {200, 1, model, 18, 0, 0, 0, 0, 19, 1, 26, serialTail, 1, 2, 0, 0, 0, 0, 0, 0};
}
struct Flags { long f16 = 0, f17 = 0, f18 = 0, m20 = 0, f20 = 0, f21 = 0, fuse = 0; };
static std::vector<long> R1004(const int mv[5], Flags fl) {
  long sum = 0;
  for (int i = 0; i < 5; i++) sum += mv[i];
  return {200, 1, 0, 0, sum, mv[0], mv[1], mv[2], mv[3], mv[4], sum, 0, 23, 0, 23, 5,
          fl.f16, fl.f17, fl.f18, fl.m20, fl.f20, fl.f21, 20, 1, fl.fuse};
}
static std::vector<long> R1003(int code0) {
  std::vector<long> v(38, 0); v[0] = 200; v[1] = 1; v[8] = code0; return v;
}
static std::vector<long> zeros(int n) { std::vector<long> v(n, 0); v[0] = 200; v[1] = 1; return v; }

static const int CELLS_OK[5]       = {3600, 3600, 3600, 3600, 3600};
static const int CELLS_FLAT[5]     = {2984, 2966, 2946, 2933, 2935};   // the shape of the pack that cleared
static const int CELLS_STRADDLE[5] = {2450, 2550, 2600, 2580, 2520};   // 2.5 V straddled, spread 0.15 V
static const int CELLS_DEAD[5]     = {3600, 3600, 3600, 3600, 0};

static Pack makePack(int model, int serialTail, const int cells[5], Flags fl, int code0 = 0) {
  Pack p;
  p.r1001 = R1001(model, serialTail);
  p.r1004 = R1004(cells, fl);
  p.r1003 = R1003(code0);
  p.r1009 = zeros(32);
  p.r1010 = zeros(48);
  return p;
}
static Flags locked() { Flags f; f.m20 = 0x80; return f; }

static void attach(const Pack &a, const Pack &b = Pack()) {
  g_pack[0] = a; g_pack[1] = b; g_cur_pack = 0;
  g_totalWrites = 0; g_badFrames = 0; g_swapAfter = -1;
  g_muteAfter = -1; g_muteSkip = 0; g_muteCount = 0;
  g_bit = -1; g_frame.clear();
}

// ---------------- checks ----------------
static int g_fail = 0, g_pass = 0;
static void check(const char *name, bool ok, const char *detail = "") {
  printf("%s %s%s%s\n", ok ? "PASS" : "FAIL", name, detail[0] ? "  -- " : "", detail);
  if (ok) g_pass++; else g_fail++;
}
static Verdict readVerdict(const Pack &p) {
  attach(p);
  if (!readAllData()) return V_UNKNOWN;
  verdict = computeVerdict(bat);
  return verdict;
}
struct Run { ResetStatus st; uint8_t before, after; };
#ifdef HOSTSIM_OLD_API
struct ResetExpect { uint8_t model; char serial[16]; };
#endif
static Run runReset(const ResetExpect *e = nullptr) {
  Run r; r.before = r.after = 0;
#ifdef HOSTSIM_OLD_API
  (void)e;
  r.st = resetLockoutEx(r.before, r.after);
#else
  r.st = resetLockoutEx(r.before, r.after, nullptr, e);
#endif
  return r;
}
static char g_buf[160];
static const char *desc(const Run &r) {
  snprintf(g_buf, sizeof g_buf, "status %d before 0x%02X after 0x%02X, writes A %d B %d, bad frames %d",
           (int)r.st, r.before, r.after, g_pack[0].writes, g_pack[1].writes, g_badFrames);
  return g_buf;
}

// One 0x10 register read through serviceBridge(), as PackScope frames it; returns the response bytes.
static std::vector<uint8_t> bridge10(int reg) {
  g_rx.clear(); g_txBytes.clear();
  for (uint8_t b : std::initializer_list<uint8_t>{0x01, 0x02, 0x00, 0x10, (uint8_t)(reg >> 8), (uint8_t)(reg & 0xFF)}) g_rx.push_back(b);
  serviceBridge();
  return g_txBytes;
}

int main() {
  // ---- verdict (finding #2: straddling pack; #4: the other lock flags of R1004[17..22]) ----
  {
    Verdict v = readVerdict(makePack(2, 1, CELLS_STRADDLE, locked()));
    check("verdict: locked pack straddling 2.5 V is REPAIRABLE", v == V_REPAIRABLE);
    check("verdict: its reset is rated LIKELY", resetConfidence(bat, v) == RC_LIKELY);
  }
  {
    Flags f = locked(); f.f17 = 0x01;           // R1004[18] b0, carried by the pack that cleared
    check("verdict: locked pack with R1004[18]=0x01 stays REPAIRABLE",
          readVerdict(makePack(2, 2, CELLS_FLAT, f)) == V_REPAIRABLE);
  }
  {
    Flags f; f.f17 = 0x01;
    check("verdict: unlocked pack with R1004[18]=0x01 stays HEALTHY",
          readVerdict(makePack(2, 3, CELLS_OK, f)) == V_HEALTHY);
  }
  {
    Flags f = locked(); f.f16 = 0x40;           // R1004[17] 0x40 beside the characterised bit
    Verdict v = readVerdict(makePack(2, 4, CELLS_OK, f));
    check("verdict (D83): R1004[20]=0x80 plus R1004[17]=0x40 is REPAIRABLE, reset POSSIBLE",
          v == V_REPAIRABLE && resetConfidence(bat, v) == RC_POSSIBLE);
  }
  {
    Flags f; f.f21 = 0x13;                      // R1004[22] alone, healthy cells
    Verdict v = readVerdict(makePack(2, 5, CELLS_OK, f));
    check("verdict (D83): another lock flag alone is REPAIRABLE, reset POSSIBLE",
          v == V_REPAIRABLE && resetConfidence(bat, v) == RC_POSSIBLE);
  }
  {
    Flags f; f.f17 = 0x02;                      // R1004[18] b1: not the tolerated status bit
    check("verdict (D83): R1004[18]=0x02 alone is REPAIRABLE", readVerdict(makePack(2, 6, CELLS_OK, f)) == V_REPAIRABLE);
  }

  // ---- reset path ----
  {   // baseline: clears on the 2nd application, as on the bench
    Pack a = makePack(2, 10, CELLS_FLAT, locked()); a.clearAfter = 24;
    attach(a);
    Run r = runReset();
    check("reset: baseline pack clears on application 2 (24 writes)",
          r.st == RS_CLEARED && g_pack[0].writes == 24 && g_badFrames == 0, desc(r));
  }
  {   // #2 end to end: the straddling pack is written and clears
    Pack a = makePack(2, 11, CELLS_STRADDLE, locked()); a.clearAfter = 12;
    attach(a);
    Run r = runReset();
    check("reset: straddling locked pack is written and clears", r.st == RS_CLEARED && g_pack[0].writes == 12, desc(r));
  }
  {   // #1: swapped for another locked pack after application 1
    Pack a = makePack(2, 12, CELLS_FLAT, locked());
    Pack b = makePack(2, 13, CELLS_FLAT, locked());
    attach(a, b); g_swapAfter = 12;
    Run r = runReset();
    check("reset #1: pack swapped mid-run gets no write", g_pack[1].writes == 0, desc(r));
    check("reset #1: swap ends 'written, outcome unknown'", r.st == RS_NO_PACK && r.after == 0xFF, desc(r));
  }
  {   // #1: swapped for a healthy pack: never reported CLEARED for the first one
    Pack a = makePack(2, 14, CELLS_FLAT, locked());
    Pack b = makePack(2, 15, CELLS_OK, Flags());
    attach(a, b); g_swapAfter = 12;
    Run r = runReset();
    check("reset #1: swap to a healthy pack is not CLEARED", r.st != RS_CLEARED, desc(r));
  }
  {   // #1: mute after application 1, then mute again: no blind write
    Pack a = makePack(2, 16, CELLS_FLAT, locked());
    attach(a); g_muteAfter = 12; g_muteCount = 2;
    Run r = runReset();
    check("reset #1: twice mute after a write, no further write",
          g_pack[0].writes == 12 && r.st == RS_NO_PACK && r.after == 0xFF, desc(r));
  }
  {   // #1: one mute read after a write is still retried (bench behaviour kept)
    Pack a = makePack(2, 17, CELLS_FLAT, locked()); a.clearAfter = 24;
    attach(a); g_muteAfter = 12; g_muteCount = 1;
    Run r = runReset();
    check("reset #1: a single mute read, the run goes on and clears",
          r.st == RS_CLEARED && g_pack[0].writes == 24, desc(r));
  }
  {   // #3: dead cell (FAULT, RC_NONE): the bridge path used to write 48 times
    Pack a = makePack(2, 18, CELLS_DEAD, locked());
    attach(a);
    Run r = runReset();
    check("reset #3: dead-cell pack is refused, no write", r.st == RS_BAD_REQUEST && g_pack[0].writes == 0, desc(r));
  }
  {   // #3: internal short code in the error log
    Pack a = makePack(2, 19, CELLS_OK, locked(), 187);
    attach(a);
    Run r = runReset();
    check("reset #3: internal-short code is refused, no write", r.st == RS_BAD_REQUEST && g_pack[0].writes == 0, desc(r));
  }
  {   // #3: blown fuse
    Flags f = locked(); f.fuse = 1;
    attach(makePack(2, 20, CELLS_OK, f));
    Run r = runReset();
    check("reset #3: blown-fuse pack is refused, no write", r.st == RS_BAD_REQUEST && g_pack[0].writes == 0, desc(r));
  }
  {   // #3: no error log, no write
    Pack a = makePack(2, 21, CELLS_OK, locked()); a.mute1003 = true;
    attach(a);
    Run r = runReset();
    check("reset #3: no error log read, no write", r.st == RS_NO_PACK && g_pack[0].writes == 0, desc(r));
  }
  {   // L31: no identity (R1001 mute) = no reading: no guessed model id, no verdict, no write
    Pack a = makePack(2, 21, CELLS_OK, locked()); a.mute1001 = true;
    attach(a);
    bool read = readAllData();
    Run r = runReset();
    check("review: R1001 mute -> no reading, no write", !read && !bat.valid && g_pack[0].writes == 0, desc(r));
  }
  {   // D83: another lock flag beside R1004[20] is written (POSSIBLE) and judged on every byte
    Flags f = locked(); f.f16 = 0x40;
    Pack a = makePack(2, 22, CELLS_OK, f); a.clearAllAfter = 12;
    attach(a);
    Run r = runReset();
    check("reset (D83): R1004[17]=0x40 beside [20] is written and clears",
          r.st == RS_CLEARED && g_pack[0].writes == 12, desc(r));
  }
  {   // D83: a live over-voltage bit is never written
    Flags f = locked(); f.f16 = 0x01;
    attach(makePack(2, 32, CELLS_OK, f));
    Run r = runReset();
    check("reset (D83): R1004[17] b0 (over-voltage) beside [20] is refused, no write",
          r.st == RS_BAD_REQUEST && resetLastRefusal() == RR_GATE && g_pack[0].writes == 0, desc(r));
  }
  {   // #4: the tolerated status bit does not block the pack that cleared
    Flags f = locked(); f.f17 = 0x01;
    Pack a = makePack(2, 23, CELLS_FLAT, f); a.clearAfter = 12;
    attach(a);
    Run r = runReset();
    check("reset #4: R1004[18]=0x01 pack is written and clears", r.st == RS_CLEARED && g_pack[0].writes == 12, desc(r));
  }
  {   // #4: [20] clears but another flag appears: never CLEARED
    Pack a = makePack(2, 24, CELLS_FLAT, locked()); a.clearAfter = 12; a.setOtherIdx = 16; a.setOtherVal = 0x40;
    attach(a);
    Run r = runReset();
    check("reset #4: [20] cleared with another flag set is not CLEARED", r.st != RS_CLEARED, desc(r));
  }
  {   // #10: every hold read mute: the clear is not believed
    Pack a = makePack(2, 25, CELLS_FLAT, locked()); a.clearAfter = 12;
    attach(a); g_muteAfter = 12; g_muteSkip = 1; g_muteCount = 3;
    Run r = runReset();
    check("reset #10: clear with all hold reads mute is not CLEARED",
          r.st == RS_NO_PACK && r.after == 0xFF, desc(r));
  }
  {   // reviewer #2: mute after attempt 1, the re-read sees it clear, a hold read sees it relock
    Pack a = makePack(2, 30, CELLS_FLAT, locked()); a.clearAfter = 12;
    attach(a); g_muteAfter = 12; g_muteCount = 1;
    // wakes after the last write: 1 after-read (mute), 2 re-read (clear), 3 hold read 1 (relocked)
    g_relockAtWake = 3;
    Run r = runReset();
    g_relockAtWake = -1;
    check("reset: relock seen on a hold read after a mute/clear re-read is SURVIVED",
          r.st == RS_SURVIVED && g_pack[0].writes == 12, desc(r));
  }
  {   // reviewer #7: R1004[20] changes to another non-zero value: stop writing
    Pack a = makePack(2, 31, CELLS_FLAT, locked()); a.clearAfter = 12;
    a.setOtherIdx = 19; a.setOtherVal = 0xC0;       // [20] 0x80 -> 0xC0 instead of 0
    attach(a);
    Run r = runReset();
    check("reset: R1004[20] turning into another value stops the run",
          r.st == RS_SURVIVED && g_pack[0].writes == 12, desc(r));
  }
  {   // honest limit: survives 48 writes, then refused
    Pack a = makePack(2, 26, CELLS_FLAT, locked());
    attach(a);
    Run r = runReset();
    check("reset: never-clearing pack survives after 48 writes",
          r.st == RS_SURVIVED && g_pack[0].writes == 48 && r.after == 0x80, desc(r));
    Run r2 = runReset();
    check("reset: the survived pack is refused on the next run", r2.st == RS_BAD_REQUEST && g_pack[0].writes == 48, desc(r2));
    check("reset: its verdict stays FAULT on re-read", readVerdict(g_pack[0]) == V_FAULT);
  }
#ifndef HOSTSIM_OLD_API
  {   // the screen passes the diagnosed pack: another one is refused before any write
    attach(makePack(2, 27, CELLS_FLAT, locked()));
    ResetExpect e; e.model = 2; strcpy(e.serial, "190126990102");
    Run r = runReset(&e);
    check("reset: pack other than the diagnosed one is refused (RR_PACK_CHANGED)",
          r.st == RS_BAD_REQUEST && resetLastRefusal() == RR_PACK_CHANGED && g_pack[0].writes == 0, desc(r));
  }
  {   // #5: the write record the bridge cooldown reads covers every path
    check("reset #5: a run that wrote is on record for the bridge cooldown", resetWroteSince(60000UL));
    g_ms += 61000;
    check("reset #5: the record expires after the window", !resetWroteSince(60000UL));
    check("reset #5: a survived run is on record until reboot", resetAnySurvived());
  }
  {   // #7: the refusal says why
    Flags f = locked(); f.f16 = 0x01;
    attach(makePack(2, 28, CELLS_OK, f));
    runReset();
    check("reset #7: over-voltage refusal is RR_GATE", resetLastRefusal() == RR_GATE);
    attach(makePack(2, 29, CELLS_DEAD, locked()));
    runReset();
    check("reset #7: hardware-fault refusal is RR_GATE", resetLastRefusal() == RR_GATE);
  }
  // ---- 2026-11-22: the seven-byte fingerprint, R1004[22] b4, model families, 18 V, SOC ----
  {   // BSL36A18 with R1004[22]=0x10 alone (bench pack #8): characterised -> REPAIRABLE, reset clears
    Flags f; f.f21 = 0x10;
    Verdict v = readVerdict(makePack(2, 40, CELLS_OK, f));
    check("fingerprint: A18 R1004[22]=0x10 alone is REPAIRABLE", v == V_REPAIRABLE);
    check("fingerprint: its reset is rated LIKELY", resetConfidence(bat, v) == RC_LIKELY);
    Pack a = makePack(2, 41, CELLS_OK, f); a.clearAllAfter = 12;
    attach(a);
    Run r = runReset();
    check("fingerprint: A18 R1004[22]=0x10 pack is written and clears (12 writes)",
          r.st == RS_CLEARED && g_pack[0].writes == 12 && r.before == 0x10 && r.after == 0, desc(r));
  }
  {   // R1004[22]=0x13: b0/b1 are not characterised -> POSSIBLE, written (D83)
    Flags f; f.f21 = 0x13;
    Pack a = makePack(2, 42, CELLS_OK, f); a.clearAllAfter = 12;
    attach(a);
    Run r = runReset();
    check("fingerprint (D83): A18 R1004[22]=0x13 is written and clears",
          r.st == RS_CLEARED && r.before == 0x13 && g_pack[0].writes == 12, desc(r));
  }
  {   // the characterised pair is per model: R1004[20]=0x80 on a B pack (id 10) is POSSIBLE, not LIKELY
    Verdict v = readVerdict(makePack(10, 43, CELLS_OK, locked()));
    check("fingerprint: B pack with R1004[20]=0x80 is REPAIRABLE, reset POSSIBLE",
          v == V_REPAIRABLE && resetConfidence(bat, v) == RC_POSSIBLE);
    check("fingerprint: ... and the maker mask of a B pack ignores R1004[20]", bat.makerKnown && !bat.makerBroken);
  }
  {   // a new bit appearing during the run stops it, never CLEARED
    Flags f; f.f21 = 0x10;
    Pack a = makePack(2, 44, CELLS_OK, f); a.clearAfter = 12; a.setOtherIdx = 16; a.setOtherVal = 0x40;
    a.r1004[19] = 0x80;                                   // [20] too, so the fake clear path runs
    attach(a);
    Run r = runReset();
    check("fingerprint: a bit appearing mid-run is not CLEARED", r.st != RS_CLEARED, desc(r));
  }
  {   // named reasons: an over-discharge bit wants a charge, a charge latch reads "Charge latch"
    Flags f; f.f17 = 0x02;                                // R1004[18] b1
    Verdict v = readVerdict(makePack(2, 45, CELLS_OK, f));
    check("reason (D83): R1004[18] b1 names an over-discharge latch and says unlock",
          v == V_REPAIRABLE && verdictReason(bat, v) == S_LC_OVERDISCH && verdictAction(bat, v) == S_ACT_UNLOCK);
    Flags g; g.f21 = 0x20;                                // R1004[22] b5, not characterised on A18
    v = readVerdict(makePack(2, 46, CELLS_OK, g));
    check("reason: R1004[22] b5 names a charge latch", v == V_REPAIRABLE && verdictReason(bat, v) == S_LC_CHARGE);
    Flags h; h.f16 = 0x01;                                // R1004[17] b0: over-voltage, reset futile
    v = readVerdict(makePack(2, 47, CELLS_OK, h));
    check("reason: R1004[17] b0 names over-voltage, SUSPECT, reset rated FUTILE",
          v == V_SUSPECT && verdictReason(bat, v) == S_LC_OVERVOLT && resetConfidence(bat, v) == RC_FUTILE);
    Flags k = locked();                                   // the characterised bit keeps the generic line
    v = readVerdict(makePack(2, 49, CELLS_OK, k));
    check("reason: a characterised lock reads the generic lockout line", verdictReason(bat, v) == S_REPAIR_LOCK);
  }
  {   // 18 V: BSL1820M (id 13), one 5S bank reported in both bank fields
    readVerdict(makePack(13, 48, CELLS_OK, Flags()));
    check("18V: id 13 is the 18 V line, pack voltage = one bank",
          bat.is18V && fabsf(bat.packV - 18.0f) < 0.01f && strcmp(bat.model, "BSL1820M") == 0);
  }
  {   // the pack's own lock mask against the bench packs of 2026-11-22 (fault LEDs seen)
    struct { uint8_t model; uint8_t fl[7]; bool ledLocked; } P[] = {
      {2,  {0x40, 0x02, 0, 0, 0, 0, 0}, true},             // #1 (R1004[18] b0 masked on read)
      {2,  {0, 0, 0, 0, 0, 0, 0}, false},                  // #2
      {2,  {0, 0, 0, 0x80, 0, 0, 0}, true},                // #3
      {13, {0, 0, 0, 0, 0, 0, 0}, false},                  // #4 (18 V)
      {3,  {0x01, 0x02, 0, 0x80, 0, 0x10, 0x02}, true},    // #5
      {2,  {0, 0, 0, 0, 0, 0x10, 0}, true},                // #6
      {2,  {0x20, 0x02, 0, 0x80, 0x01, 0, 0}, true},       // #7
      {2,  {0, 0, 0, 0, 0, 0x10, 0}, true},                // #8
    };
    bool all = true;
    for (auto &p : P) if (mvPackLocked(p.model, p.fl) != p.ledLocked) all = false;
    check("pack lock mask: agrees with the fault LEDs of the bench packs", all);
  }
  {   // review 2026-11-22: lock bytes and R1016
    Flags f; f.f17 = 0x01;                                // R1004[18] b0 on a B pack: a lock there
    check("review: B pack with R1004[18]=0x01 is not HEALTHY (D83: REPAIRABLE)",
          readVerdict(makePack(10, 50, CELLS_OK, f)) == V_REPAIRABLE);
    Pack a = makePack(2, 51, CELLS_OK, Flags());          // R1016[69] b1 (imbalance) on an A18
    a.r1016 = zeros(70); a.r1016[68] = 0x02;
    check("review (D83): R1016[69]=0x02 alone is REPAIRABLE", readVerdict(a) == V_REPAIRABLE && bat.answered1016);
    Flags g; g.f16 = 300;                                 // out of byte range: never a silent clear
    check("review: an out-of-range lock field reads as locked", readVerdict(makePack(2, 52, CELLS_OK, g)) == V_SUSPECT);
  }
  {   // review #3: the pack-lock and maker lines follow a clear
    Flags f; f.f21 = 0x10;
    Pack a = makePack(2, 53, CELLS_OK, f); a.clearAllAfter = 12;
    attach(a);
    Run r = runReset();
    check("review: after a clear the pack-lock and maker lines are off",
          r.st == RS_CLEARED && !bat.lockedFw && !bat.makerBroken, desc(r));
  }
  {   // review #4: a pack that answered R1016 and goes mute on it after a write is never CLEARED
    Flags f; f.f21 = 0x10;
    Pack a = makePack(2, 54, CELLS_OK, f); a.clearAllAfter = 12;
    a.r1016 = zeros(70); a.mute1016AfterWrite = true;
    attach(a);
    Run r = runReset();
    check("review: R1016 mute after a write is not CLEARED", r.st != RS_CLEARED && r.after == 0xFF, desc(r));
  }
  // ---- #94 B1: a missed R1016 read never stands for "R1016[69] clear" ----
  {   // the reset's fresh read misses R1016 (and its retry); the write clears R1004 only
    Flags f; f.f21 = 0x10;
    Pack a = makePack(2, 60, CELLS_OK, f); a.clearAllAfter = 12;
    a.r1016 = zeros(70); a.r1016[68] = 0x02; a.fail1016 = 2;
    attach(a);
    Run r = runReset();
    check("B1: R1016 missed on the fresh read, R1016[69] still armed: not CLEARED",
          r.st != RS_CLEARED && (r.after & 0x02), desc(r));
  }
  {   // a read that misses R1016 once tries again: a pack locked by R1016[69] alone is not HEALTHY
    Pack a = makePack(2, 61, CELLS_OK, Flags()); a.r1016 = zeros(70); a.r1016[68] = 0x02; a.fail1016 = 1;
    Verdict v = readVerdict(a);
    check("B1: R1016 missed once is read again, R1016[69] alone stays REPAIRABLE",
          v == V_REPAIRABLE && bat.answered1016);
  }
#ifndef HOSTSIM_NO_READ_STATE   // mvLastRead (decode.h, #94 B1); defined to run these lines on an older tree
  {   // a pack that answered R1016 this session and misses it now: no reading, and the screen knows it answered
    Pack a = makePack(2, 62, CELLS_OK, Flags()); a.r1016 = zeros(70); a.r1016[68] = 0x02;
    readVerdict(a);
    g_pack[0].fail1016 = 2;
    bool ok = readAllData();
    check("B1: a pack that answered R1016 and misses it now gives no reading (MR_PARTIAL)",
          !ok && mvLastRead == MR_PARTIAL);
  }
  {   // R1016 first seen inside a reset run is remembered: a later read that misses it gives no reading
    Flags f; f.f21 = 0x10;
    Pack a = makePack(2, 67, CELLS_OK, f); a.clearAllAfter = 12;
    a.r1016 = zeros(70); a.r1016[68] = 0x02; a.fail1016 = 2;   // the fresh read misses it twice
    attach(a);
    runReset();
    g_pack[0].fail1016 = 2;
    bool ok = readAllData();
    check("B1 review: R1016 seen during a run, then missed on a re-read: no reading (MR_PARTIAL)",
          !ok && mvLastRead == MR_PARTIAL);
  }
  {   // a validated but short R1016 frame: the seventh byte is unknown, no reading
    Pack a = makePack(2, 63, CELLS_OK, Flags()); a.r1016 = zeros(40);
    attach(a);
    bool ok = readAllData();
    check("B1: a short R1016 frame gives no reading (MR_PARTIAL)", !ok && mvLastRead == MR_PARTIAL);
  }
  {   // a pack that never answers R1016 (the sw-18 BSL36A18) still reads, byte 7 = 0
    attach(makePack(2, 64, CELLS_OK, Flags()));
    bool ok = readAllData();
    check("B1: a pack without R1016 still reads", ok && !bat.answered1016 && mvLastRead == MR_OK);
  }
  {   // #94 B-1: R1016 missed, then the re-wake before its retry fails: the pack answered, never "no response"
    Pack a = makePack(2, 68, CELLS_OK, Flags()); a.r1016 = zeros(70); a.fail1016 = 1;
    attach(a);
    g_muteAfter = 0; g_muteSkip = 1; g_muteCount = 2;      // first wake answers, the re-wake and its retry do not
    bool ok = readAllData();
    check("B-1: R1016 missed and the re-wake fails: the comm-error screen says READ INCOMPLETE",
          !ok && mvLastRead == MR_PARTIAL && mvCommErrorClass() == CE_PARTIAL);
  }
  {   // 1.2.0 review: one missed re-wake does not cost a pack without R1016 its reading
    attach(makePack(2, 72, CELLS_OK, Flags()));
    g_muteAfter = 0; g_muteSkip = 1; g_muteCount = 1;
    bool ok = readAllData();
    check("review 1.2.0: a pack without R1016 still reads when the re-wake misses once", ok && mvLastRead == MR_OK);
  }
  {   // 1.2.0 review: pack A (no R1016) swapped for B before the R1016 retry: B's byte is never A's
    Pack b = makePack(2, 74, CELLS_OK, Flags()); b.r1016 = zeros(70); b.r1016[68] = 0x02;
    attach(makePack(2, 73, CELLS_OK, Flags()), b);
    g_wakes = 0; g_swapAtWake = 2;
    bool ok = readAllData();
    check("review 1.2.0: a pack swapped before the R1016 retry gives no reading", !ok && mvLastRead == MR_PARTIAL);
    g_swapAtWake = -1;
    attach(makePack(2, 73, CELLS_OK, Flags()));
    ok = readAllData();
    check("review 1.2.0: ... and pack A is not remembered as answering R1016", ok);
  }
#endif
  {   // ... and its reset still clears on R1004 alone
    Flags f; f.f21 = 0x10;
    Pack a = makePack(2, 66, CELLS_OK, f); a.clearAllAfter = 12;
    attach(a);
    Run r = runReset();
    check("B1: a pack without R1016 still clears", r.st == RS_CLEARED, desc(r));
  }
  {   // #94 B-2: R1016 missed until the write, then R1016[69] seen on the hold reads: not a new lock
    Flags f; f.f21 = 0x10;
    Pack a = makePack(2, 69, CELLS_OK, f); a.clearAllAfter = 1;
    a.r1016 = zeros(70); a.r1016[68] = 0x01; a.fail1016 = 3;   // fresh x2 and the pre-write read miss it
    attach(a);
    Run r = runReset();
    MVBatteryData probe = bat;
    check("B-2: R1016[69] first seen after the pre-write read: not SURVIVED, nothing recorded",
          r.st != RS_SURVIVED && r.st != RS_CLEARED && !resetSurvivedFor(probe) && !bat.maskSurvivedReset, desc(r));
#ifndef HOSTSIM_NO_READ_STATE
    check("review 1.2.0: ... and the screen is told the pack answered", resetLastRefusal() == RR_LATE_LOCK, desc(r));
#endif
  }
  {   // ... but R1004 re-locking on the same hold read is still a re-lock
    Flags f; f.f21 = 0x10;
    Pack a = makePack(2, 71, CELLS_OK, f); a.clearAllAfter = 1;
    a.r1016 = zeros(70); a.r1016[68] = 0x01; a.fail1016 = 3;
    attach(a); g_relockAtWake = 2;                            // the after-read is clear, the first hold read relocks
    Run r = runReset();
    check("B-2: R1004 re-locks with a late R1016[69]: still SURVIVED", r.st == RS_SURVIVED, desc(r));
    g_relockAtWake = -1;
  }
  // ---- #94 B2: the bridge's 0x10 read honours its wake ----
  {   // a mute pack: the failed wake answers the no-reply sentinel at once, no register read on a dead bus
    attach(makePack(2, 70, CELLS_OK, Flags()));
    g_muteAfter = 0; g_muteCount = 1;                     // the next wake gets no answer
    g_reads = 0;
    std::vector<uint8_t> rsp = bridge10(1004);
    check("B2: bridge read after a failed wake answers no-reply without reading the bus",
          rsp == std::vector<uint8_t>({0x10, 1, 0xFF}) && g_reads == 0);
    rsp = bridge10(1004);                                 // the pack answers again: woken, read
    check("B2: ... and the next request wakes again and reads it", rsp.size() == 3 + 2 * 25 && rsp[2] == 25);
  }
  {   // SOC estimate breakpoints
    check("soc: 14.5 V -> 0 %, 17.93 V -> 40 %, 20.25 V -> 100 %",
          mvSocPct(14.5f) == 0 && fabsf(mvSocPct(17.93f) - 40) < 0.01f && mvSocPct(20.25f) == 100);
  }
#endif
  printf("%d passed, %d failed\n", g_pass, g_fail);
  return g_fail ? 1 : 0;
}
#endif  // POCKETOBI_HOSTSIM
