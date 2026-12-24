// SPDX-License-Identifier: PolyForm-Noncommercial-1.0.0
// Copyright (c) 2026 TheRepairForge
// PocketOBI-BSL — HiKOKI MV transport.
//   MV_CANNED=1: S0 packless fixture (a real bench dump), so the whole
//     decode -> verdict -> UI chain builds and runs with NO hardware.
//   MV_CANNED=0 (default): S1 LIVE 3-wire complementary bit-bang, ported from the validated
//     bench reader, behind the SAME interface, so decode.cpp
//     never changes. Reads only — no R1012 write here (that is the gated reset).
#include "pocketobi_bsl.h"
#include "protocol.h"

// ---------------------------------------------------------------------------
// Transport mode. Flip to 0 for a bench bring-up (or build with -DMV_CANNED=0).
// Kept a plain top-of-file #define so "open in the Arduino IDE + flash" works with
// no external build config, matching board_config.h's board-selection pattern.
#ifndef MV_CANNED
#define MV_CANNED 0
#endif

#if MV_CANNED
// ===========================================================================
// S0 CANNED FIXTURE.
// Raw register fields captured from a real BSL36A18 (MultiVolt) on our own bench
// rig (2026-09-15). These are FACTS —
// raw numeric register values we read ourselves (DECISIONS.md D26), no vendor
// table or name. The field layout follows our own parse: index k is the
// k-th data field of the frame (listData[k+2] = numData[k+1]); out[0] = the leading
// "200" field. decode.cpp reads the same convention, so a live S1 frame decodes
// identically.
//
// This pack reads a 5th bank-L cell at 0 mV = a dead cell (the tool already sees
// the fault) -> the S0 demo lands on the HARDWARE FIX verdict, a faithful packless
// walkthrough of decode -> verdict -> UI. Replaced by live reads at S1.
//
// Provenance note also recorded in README.md.

// R1001 — identity (model id at field [2]). 64 fields; only the head carries meaning.
static const long FIX_R1001[] = {
  200,1,2,18,1,1,1,0,19,1,26,13,42,20,0,0,0,0,0,0,
  0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
  0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
  0,0,0,0
};
// R1004 — live state (banks, cells, temps, flags, fuse). 25 fields.
// [4]=bankL 14417  [5..9]=cellsL 3655,3646,3637,3479,0  [10]=bankH 13945
// [11]/[13]=temp sign  [12]/[14]=temp mag 29/29  [19]=broken mask 0  [24]=fuse 0
static const long FIX_R1004[] = {
  200,1,1,31,14417,3655,3646,3637,3479,0,13945,0,29,0,29,0,64,3,0,0,0,0,16,0,0
};
// R1010 — usage/counters (charge count at field [2]). 48 fields.
static const long FIX_R1010[] = {
  200,1,417,2480,28,19,49,20,37,0,0,53,0,0,0,10088,10004,0,0,0,
  0,0,0,0,0,1537,1519,0,0,0,0,0,0,0,0,11,16,24,0,0,
  0,0,0,0,0,0,0,0
};
// R1003 — error log. 38 fields. Recent-error flags at [2..7] (out[2]=64=0x40,
// mirrors R1004[17]); parallel arrays codes[8..17] + data[18..27]; base charge count
// at [28]=417. On this pack the 10 code slots carry no {8,9,108,109} -> no critical
// over-charge (the FAULT here is the dead cell). Raw from the same capture.
static const long FIX_R1003[] = {
  200,1,64,3,0,0,0,0,26,173,180,178,173,179,102,179,101,15,1,250,
  1,1,250,1,1,8,3,1,417,2,3,3,3,3,3,7,7,7
};
// R1009 — cumulative error counters. 42 fields. Several nonzero -> hasErrorHistory.
// The per-counter meaning is not decoded here (see decode.cpp). Raw from the same capture.
static const long FIX_R1009[] = {
  200,1,166,0,7,0,192,3,0,0,0,0,0,0,0,0,0,0,0,0,
  0,0,255,0,0,0,1,9,1,0,410,410,410,410,410,410,0,0,0,410,
  410,410
};

static int copyFixture(const long *src, int n, long *out, int maxN) {
  int c = (n < maxN) ? n : maxN;
  for (int i = 0; i < c; i++) out[i] = src[i];
  return c;
}

uint8_t mvLastWake = MW_OK;

bool mvIsCanned() { return true; }   // S0: always the fixture.

bool mvWake() {
  // S0: nothing to wake. The live wake (0x80 burst + LED-button caveat) lives in
  // the MV_CANNED=0 build below.
  mvLastWake = MW_OK;
  return true;
}

int mvReadRegister(int reg, long *out, int maxN) {
  switch (reg) {
    case 1001: return copyFixture(FIX_R1001, (int)(sizeof(FIX_R1001)/sizeof(long)), out, maxN);
    case 1003: return copyFixture(FIX_R1003, (int)(sizeof(FIX_R1003)/sizeof(long)), out, maxN);
    case 1004: return copyFixture(FIX_R1004, (int)(sizeof(FIX_R1004)/sizeof(long)), out, maxN);
    case 1009: return copyFixture(FIX_R1009, (int)(sizeof(FIX_R1009)/sizeof(long)), out, maxN);
    case 1010: return copyFixture(FIX_R1010, (int)(sizeof(FIX_R1010)/sizeof(long)), out, maxN);
    default:   return -1;   // NO_REPLY in canned mode
  }
}

#else   // ====================== MV_CANNED == 0 ======================
// ===========================================================================
// S1 LIVE TRANSPORT — 3-wire complementary bit-bang.
// Ported from our own validated bench reader (bench-
// proven on two distinct BSL36A18 packs, checksums matched). NO code copied from
// any third party. The pack RECEIVES on a complementary pair LS(true)+V(inverted)
// and TRANSMITS on T; 9600 8N1, INVERTED line. Pins come from board_config.h.
//
// V drive: MV_TX_INV_PIN < 0 means "V is produced by the shipping HW inverter from
// LS" (the 2-MCU-pin design) -> the MCU drives only LS.
// MV_TX_INV_PIN >= 0 drives V from a 3rd GPIO (the bare-board wiring). Both
// present the same waveform on the wire.
//
// ESP32-C3 trap: NO hardware Serial1 here — its default
// TX grabs the native-USB pins and kills USB-CDC. Everything below is pure GPIO.
//
// *** READS ONLY. This module never writes R1012. *** The lockout reset is the
// gated write path and lives in reset.cpp, behind an explicit UI confirm.

// ---- Bit timing: 9600 8N1 ----
static const uint32_t BIT_US  = 104;   // 1e6 / 9600 = 104.17
static const uint32_t HALF_US = 52;

// How many times to re-request a register until the checksum validates. The pack
// answer is cheap; the official flow retries 5. A few is plenty within the awake
// window. If none validates, the read FAILS: an unvalidated frame is never decoded.
static const int MV_READ_RETRIES = 3;

// Parsed answer frame (New protocol). Same shape as our bench reader's.
struct Parsed {
  bool ok      = false;     // checksum matches (the frame's own integrity proof)
  bool isOld   = false;     // first token was "O" (Old-protocol pack)
  int  n       = 0;         // declared N (= data-field count + 1)
  long echo    = -1;        // register number echoed in "A{reg}" (-1 if absent)
  long fields[80];          // data fields (listData[2..]); longest seen ~71 (R1001)
  int  nfields = 0;
  long csRx = 0, csCalc = 0;
};

// ---- Bit-bang TX (complementary; V driven only when MV_TX_INV_PIN >= 0) ----
static inline void setInv(int level) {
#if MV_TX_INV_PIN >= 0
  digitalWrite(MV_TX_INV_PIN, level);   // drive V (inverted TX)
#else
  (void)level;                          // V produced by the HW inverter from LS
#endif
}

static inline void txIdle() {
  digitalWrite(MV_TX_PIN, LOW);         // idle: true LOW, inv HIGH
  setInv(HIGH);
}

static void txByte(uint8_t b) {
  // start bit: true HIGH / inv LOW
  digitalWrite(MV_TX_PIN, HIGH);
  setInv(LOW);
  delayMicroseconds(BIT_US);
  // 8 data bits, LSB first: bit 1 => true LOW/inv HIGH ; bit 0 => true HIGH/inv LOW
  for (uint8_t m = 1; m; m <<= 1) {
    if (b & m) { digitalWrite(MV_TX_PIN, LOW);  setInv(HIGH); }
    else       { digitalWrite(MV_TX_PIN, HIGH); setInv(LOW);  }
    delayMicroseconds(BIT_US);
  }
  // stop bit + return to idle (both are true LOW / inv HIGH)
  txIdle();
  delayMicroseconds(BIT_US);
}

static void txStr(const char *s) { while (*s) txByte((uint8_t)*s++); }

// ---- Bit-bang RX (absolute micros() timing — no cumulative drift) ----
// INVERTED line: T idles LOW, start bit = LOW->HIGH edge, a data '1' reads LOW.
// All 8 samples are scheduled from ONE captured start time so per-loop overhead
// does not accumulate. Returns the byte, or -1 on timeout.
static int rxByte(uint32_t timeoutUs) {
  uint32_t t0 = micros();
  while (digitalRead(MV_RX_PIN) == LOW) {            // idle LOW; wait for the start edge
    if (micros() - t0 > timeoutUs) return -1;
  }
  uint32_t start = micros();                         // start bit began here
  int data = 0;
  for (int i = 0; i < 8; i++) {
    uint32_t target = start + HALF_US + (uint32_t)(i + 1) * BIT_US;   // center of data bit i
    while ((int32_t)(micros() - target) < 0) { /* spin */ }
    if (digitalRead(MV_RX_PIN) == LOW) data |= (1 << i);   // mark ('1') reads LOW (inverted)
  }
  uint32_t stopT = start + HALF_US + 9UL * BIT_US;   // let the stop bit pass
  while ((int32_t)(micros() - stopT) < 0) { /* spin */ }
  return data;
}

// Read a whole response into `out` (ASCII). Waits up to firstMs for the first
// byte, then interMs of silence ends the frame. 700-char cap holds the longest
// frame (R1011/R1016 ~500 raw chars) with headroom.
static int readResponse(String &out, uint32_t firstMs, uint32_t interMs) {
  out = "";
  int b = rxByte(firstMs * 1000UL);
  if (b < 0) return 0;
  out += (char)b;
  while ((b = rxByte(interMs * 1000UL)) >= 0) {
    out += (char)b;
    if (out.length() > 700) break;                   // safety
  }
  return out.length();
}

// Wake burst (StartRoutine): 8 bytes 0x80 x50 @15 ms (~750 ms), 150 ms settle.
// 0x80 is the on-wire-equivalent value for our direct/inverting front end (the
// official tool sends 0x00 through a non-inverting FTDI).
static void wakeBurst() {
  for (int i = 0; i < 50; i++) {
    for (int b = 0; b < 8; b++) txByte(0x80);
    delay(15);
  }
  delay(150);
}

// First 'A...'/'O' line of a raw reply (New = "A{n}", Old = "O").
static String answerLine(const String &raw) {
  int i = 0, n = raw.length();
  while (i < n) {
    int j = i;
    while (j < n && raw.charAt(j) != '\r' && raw.charAt(j) != '\n') j++;
    String line = raw.substring(i, j); line.trim();
    if (line.length()) {
      char c0 = line.charAt(0);
      if (c0 == 'A' || c0 == 'O') return line;
    }
    i = j;
    while (i < n && (raw.charAt(i) == '\r' || raw.charAt(i) == '\n')) i++;
  }
  return "";
}

// Layout: tok[0]=echo "A{n}", tok[1]=N, tok[2..]=fields, last=checksum
// (16-bit arithmetic sum of the fields). p.fields[] = the data fields = listData[2..].
static Parsed parseAnswer(const String &raw) {
  Parsed p;
  String toks[80]; int nt = 0;
  int i = 0, n = raw.length();
  while (i < n && nt < 80) {
    int j = i;
    while (j < n && raw.charAt(j) != '\r' && raw.charAt(j) != '\n') j++;
    String t = raw.substring(i, j); t.trim();
    if (t.length()) toks[nt++] = t;
    i = j;
    while (i < n && (raw.charAt(i) == '\r' || raw.charAt(i) == '\n')) i++;
  }
  int a = -1;
  for (int t = 0; t < nt; t++) {
    char c0 = toks[t].charAt(0);
    if (c0 == 'A') { a = t; break; }
    if (toks[t] == "O") { p.isOld = true; return p; }
  }
  if (a < 0 || a + 1 >= nt) return p;
  if (toks[a].length() > 1) p.echo = toks[a].substring(1).toInt();
  p.n = toks[a + 1].toInt();
  int csIdx = nt - 1;
  for (int t = a + 2; t < csIdx && p.nfields < 80; t++) p.fields[p.nfields++] = toks[t].toInt();
  p.csRx = toks[csIdx].toInt();
  long sum = 0; for (int f = 0; f < p.nfields; f++) sum += p.fields[f];
  p.csCalc = sum & 0xFFFF;
  // Both checks: N = nfields + 1 (it counts the checksum). The sum alone cannot see a zero-valued
  // field lost to noise (the sum is unchanged), and every later field would then shift down one
  // index -- a lock byte read from its neighbour. N == nfields + 1 on every register of the field
  // logs (R1001 72/71, R1003 39/38, R1004 26/25, R1009 43/42, R1010 49/48).
  p.ok = (p.csCalc == (p.csRx & 0xFFFF)) && (p.n == p.nfields + 1);
  return p;
}

// Print a raw frame with control chars made visible (\r \n), capped, for COMM_DEBUG.
#if COMM_DEBUG
static void debugPrintRaw(const String &raw) {
  int n = raw.length();
  Serial.printf("  rx %d bytes: \"", n);
  for (int i = 0; i < n && i < 120; i++) {
    char c = raw.charAt(i);
    if (c == '\r') Serial.print("\\r");
    else if (c == '\n') Serial.print("\\n");
    else if (c >= 0x20 && c < 0x7F) Serial.print(c);
    else Serial.printf("\\x%02X", (uint8_t)c);
  }
  if (n > 120) Serial.print("...");
  Serial.println("\"");
}
#endif

// Send "R{reg}\r\n", collect the reply. No echo (separate TX/RX lines).
static String transact(int reg, uint32_t firstMs, uint32_t interMs) {
  char cmd[12];
  snprintf(cmd, sizeof(cmd), "R%d\r\n", reg);
  txStr(cmd);
  String raw;
  readResponse(raw, firstMs, interMs);
#if COMM_DEBUG
  Serial.printf("R%d ->", reg);
  debugPrintRaw(raw);
#endif
  return raw;
}

// One-time pin setup (idempotent). External 4.7k pull-up on T (board, not code).
static void ensurePins() {
  static bool ready = false;
  if (ready) return;
  pinMode(MV_TX_PIN, OUTPUT);
#if MV_TX_INV_PIN >= 0
  pinMode(MV_TX_INV_PIN, OUTPUT);
#endif
  pinMode(MV_RX_PIN, INPUT);
  txIdle();
  delay(50);
  ready = true;
}

bool mvIsCanned() { return false; }   // S1: live pack I/O.

uint8_t mvLastWake = MW_OK;

// After a wake that got no answer: is something holding T low? T idles HIGH on our pull-up with
// nothing attached; a pack on the blades pulls it down through its own T-to-GND path (or drives it
// low). Sampled over ~10 ms so one noise edge does not decide it. A resistor that leaves T between
// the input thresholds may read either way: then the screen stays the generic "no response" one.
static bool tHeldLow() {
  int low = 0;
  for (int i = 0; i < 20; i++) {
    if (digitalRead(MV_RX_PIN) == LOW) low++;
    delayMicroseconds(500);
  }
  return low >= 18;
}

// Wake the BMS, then confirm it answers the New protocol. The LED fuel-gauge
// button is the reliable physical wake on MultiVolt packs;
// the 0x80 burst alone is marginal. Returns true only for a New-protocol answer;
// an Old-protocol pack ("O") returns false at S1 (the Old path lands later).
bool mvWake() {
  ensurePins();
#if COMM_DEBUG
  Serial.printf("mvWake: pins TX=%d RX=%d INV=%d, sending burst...\n", MV_TX_PIN, MV_RX_PIN, MV_TX_INV_PIN);
#endif
  wakeBurst();
  String ans = answerLine(transact(1010, 800, 40));  // probe R1010 to detect the pack
#if COMM_DEBUG
  Serial.printf("mvWake: answerLine=\"%s\" (len=%d)\n", ans.c_str(), ans.length());
#endif
  if (!ans.length()) {                               // mute (not woken / not present)
    mvLastWake = tHeldLow() ? MW_HELD_LOW : MW_MUTE;
    return false;
  }
  if (ans.charAt(0) == 'O') { mvLastWake = MW_OLD; return false; }   // Old protocol: not read here
  mvLastWake = MW_OK;                                 // 'A...' = New
  return true;
}

// Read one New-protocol register "R{reg}" into out[] (the data-field convention
// decode.cpp expects: out[k] = the k-th field, out[0] = the leading tag). Returns
// the field count, or -1 if the register did not answer / was Old / never produced a
// VALID frame. Retries until a frame validates: checksum match AND the "A{reg}" echo
// naming the register asked for. A frame failing either check is never returned, so
// decode / reset / the bridge only ever see validated data.
int mvReadRegister(int reg, long *out, int maxN) {
  for (int attempt = 0; attempt < MV_READ_RETRIES; attempt++) {
    String raw = transact(reg, 400, 40);
    if (!answerLine(raw).length()) { delay(30); continue; }
    Parsed p = parseAnswer(raw);
    if (p.isOld) return -1;                           // New-only at S1
#if COMM_DEBUG
    Serial.printf("  R%d attempt %d: echo=%ld nfields=%d ok=%d csRx=%ld csCalc=%ld\n",
                  reg, attempt, p.echo, p.nfields, p.ok ? 1 : 0, p.csRx, p.csCalc);
#endif
    if (p.nfields && p.ok && p.echo == reg) {         // validated -> done
      int c = (p.nfields < maxN) ? p.nfields : maxN;
      for (int i = 0; i < c; i++) out[i] = p.fields[i];
      return c;
    }
    delay(30);
  }
  return -1;                                          // nothing validated: not read
}

#endif  // MV_CANNED
