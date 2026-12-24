// SPDX-License-Identifier: PolyForm-Noncommercial-1.0.0
// Copyright (c) 2026 TheRepairForge
// PocketOBI-BSL — PC bridge. Shares the cross-brand contract with PocketOBI (the one real
// cross-brand interface, DECISIONS.md D25): opcode 0x02 answers
// [PROTOCOL_VERSION, gammeId, cellCount] so PackScope routes to the gammeId-4 decoder.
//
// S5 (DECISIONS.md D29): register pass-through, opcode 0x10. HiKOKI's New protocol
// answers in ASCII-decimal fields addressed by register number, not
// fixed-length OneWire byte frames, so it does NOT fit PocketOBI's [cmd,len,data] byte
// format verbatim -- a dedicated opcode carries
// mvReadRegister()'s own field-array convention instead of trying to force-fit it:
//
//   request  [0x01, len=2, rsp_len(ignored), 0x10, regHi, regLo]
//            reg = (regHi << 8) | regLo   (e.g. R1004 -> 0x03EC)
//   response [0x10, outLen, count, field0Lo, field0Hi, field1Lo, field1Hi, ...]
//            count  = number of fields that follow, each a little-endian uint16
//                      (every observed HiKOKI New-protocol field is < 65536 --
//                      mV-scale voltages, counts, small indices);
//                      0xFF means the register did not answer (mvReadRegister()
//                      returned -1: mute pack, timeout, or an Old-protocol reply).
//            outLen = 1 + 2*count, the ACTUAL response length -- overrides the
//                      request's declared rsp_len (which the requester can't know in
//                      advance, since HiKOKI field counts vary per register, unlike
//                      Makita's fixed rsp_len). outLen always fits the single-byte
//                      length header: MV_BRIDGE_MAX_FIELDS is capped so outLen <= 255.
//   TIMING: when no 0x10 read has answered in the last 30 s (or the last one missed), the pack is
//   woken first with mvWake() (read-only: the 0x80 burst + an R1010 probe), as the device's own read
//   does. One request then takes up to ~6 s (wake ~2.5 s + read ~3.6 s); the PC must wait for it.
//   A wake that gets no New-protocol answer ends the request with the no-reply sentinel, unread.
//   ALLOWLIST: only the read registers known to answer (R1001, R1003, R1004,
//   R1007, R1008, R1009, R1010, R1011, R1016) are passed to the pack. Any other register number --
//   R1012 (the reset register) and the declared registers whose role is unknown included --
//   answers the 0xFF "no reply" sentinel without touching the bus. PackScope reads
//   R1001/R1003/R1004/R1009/R1010 only; exploring unknown registers is a bench job, not
//   something the shipped bridge should do on a PC's say-so.
//
// Opcode 0x11 — lockout reset (S6 over the bridge; DECISIONS.md D32). The ONLY write the bridge can
// trigger, and it is the SAME resetLockout() the on-device Repair tile runs, so there is still exactly
// one write path (reset.cpp, D26). Enabled in every release env (D71); a build with
// MV_RESET_ENABLED 0 answers RS_DISABLED and never touches the bus, so a PC can ask "is the reset
// available here?" safely.
//
//   QUERY    [0x01, len=1, rsp_len(ignored), 0x11, 0x00] -> same response shape, status RS_READY if this
//            build can reset, RS_DISABLED if not. Never writes, never touches the bus: the PC uses it to
//            decide whether to offer a reset button at all.
//   request  [0x01, len=1, rsp_len(ignored), 0x11, 0xA5]
//            0xA5 = MV_BRIDGE_RESET_CONFIRM, a mandatory arming byte: a stray or truncated frame
//            cannot start a write. Anything else answers RS_BAD_REQUEST.
//   response [0x11, 4, status, maskBefore, maskAfter, survived]
//            status = ResetStatus (reset.h, wire values); maskBefore/After = the OR of the seven
//            lock bytes read before / after (reset.h; R1004[20] alone before 2026-11-22); RS_NO_PACK
//            with after 0xFF = written, then the pack never answered again);
//            survived = 1 iff the flag outlived every application (rule 5 / F5: a real fault).
//   TIMING: a real reset takes up to about a minute (up to MV_RESET_ATTEMPTS x (apply + re-wake +
//   re-read), then 3 hold reads) and blocks loop() for that long. The PC must wait for the response
//   and must NEVER resend the request on a timeout — the outcome is unknown until the pack is re-read.
//   GATE: an armed request runs the same gate as the on-device Confirm, inside resetLockoutEx(): a
//   fresh read of the whole pack (identity, live state, error log), its verdict and reset
//   confidence; a pack that survived a run or one rated RC_NONE / RC_FUTILE (dead cell, fuse flag,
//   internal short, live over-voltage bit, nothing to clear) answers RS_BAD_REQUEST with nothing written, and
//   the identity is re-checked before every application (reset.h).
//   COOLDOWN: after any run that wrote to a pack (from the bridge or the screen), further armed
//   requests are refused (RS_BAD_REQUEST, nothing done, no bus) for MV_BRIDGE_RESET_COOLDOWN_MS;
//   after an RS_SURVIVED outcome (a real fault, every application already made) they are refused
//   until the device reboots. A PC that hammers the request therefore cannot rerun the write
//   sequence back to back. The QUERY still answers RS_READY during a cooldown: it describes the
//   build, not the moment. No wire change: RS_BAD_REQUEST already means "not accepted, nothing
//   was changed".
//   SCREEN: an armed request re-reads the pack into the device's cached reading (reset.cpp), so the
//   current screen is redrawn right after the response is sent.
//
// FRAME INTEGRITY: the contract (shared with PocketOBI, D25) has no checksum byte, and adding one
// would change the wire format both PackScope and PocketOBI speak, so it is not done here. What
// the bridge does check without a wire change: each opcode's exact data length (0x10 needs 2,
// 0x11 needs 1; anything else answers the no-reply sentinel / RS_BAD_REQUEST and never reaches
// the bus), and a frame declaring more than 48 data bytes is swallowed whole and not answered,
// so its tail is never re-parsed as a fresh frame.
//
// RAW fields only, never a firmware-computed verdict (D13 "mirrored, not re-guessed",
// same rule as Makita): PackScope's future gammeId-4 decoder re-implements decode.cpp's
// own numData[k+1] convention over this pass-through and re-runs the SAME verdict.cpp
// logic on the same decoded inputs.
#include "pocketobi_bsl.h"
#include "protocol.h"
#include "bridge.h"
#include "reset.h"
#include "display.h"   // render(): repaint after a bridge reset changed the cached reading

// 80 fields is the longest frame ever parsed (protocol.cpp's Parsed::fields cap,
// R1001/R1016 are the longest live frames seen). 80*2 + 1 = 161, safely under the
// response header's single-byte length limit (255).
static const int MV_BRIDGE_MAX_FIELDS = 80;

// Arming byte of opcode 0x11 (see the header comment): without it nothing is written.
static const uint8_t MV_BRIDGE_RESET_CONFIRM = 0xA5;
// Query byte of opcode 0x11: asks whether the reset is available, never starts one.
static const uint8_t MV_BRIDGE_RESET_QUERY = 0x00;

// Last time a request was serviced (millis()), 0 = never. Surfaced on the PC Bridge
// status page (display.cpp's drawPcBridge()) next to the bridge mode (cfgBridgeAlways:
// always in the background, or on demand while that page is open -- D29 amendment).
unsigned long bridgeLastMs = 0;

// Wake before a 0x10 read when the pack may have gone back to sleep, as the device's own read
// does (decode.cpp readAllData -> mvWake). A woken pack re-sleeps after ~60-75 s idle
// 30 s keeps a margin. Last answered 0x10 read (millis()), 0 = never or failed.
static const unsigned long MV_BRIDGE_WAKE_IDLE_MS = 30000UL;
static unsigned long mvLastAnswerMs = 0;

// 0x10 allowlist (see the header comment): the read registers known as
// answering. Everything else gets the no-reply sentinel and never reaches the bus.
static const uint16_t MV_BRIDGE_READABLE[] = { 1001, 1003, 1004, 1007, 1008, 1009, 1010, 1011, 1016 };

static bool bridgeRegisterAllowed(int reg) {
  for (uint16_t r : MV_BRIDGE_READABLE) if (reg == (int)r) return true;
  return false;
}

// 0x11 cooldown (see the header comment). Any run that WROTE (RS_CLEARED, RS_SURVIVED, or
// RS_NO_PACK with after = 0xFF: written, then outcome unknown) starts it, whether the bridge or
// the on-device Repair flow ran it: reset.cpp keeps the one record, so a 0x11 queued in the USB
// buffer during a screen run is refused when loop() reaches it. RS_NOTHING, a plain RS_NO_PACK
// and a refusal wrote nothing and leave it alone. After any RS_SURVIVED the bridge refuses until
// reboot; reset.cpp also refuses the pack that survived, whichever side asks.
static const unsigned long MV_BRIDGE_RESET_COOLDOWN_MS = 60000UL;

static bool bridgeResetCoolingDown() {
  return resetAnySurvived() || resetWroteSince(MV_BRIDGE_RESET_COOLDOWN_MS);
}

static int bridgeReadByte(uint16_t timeoutMs) {
  unsigned long t0 = millis();
  while (!Serial.available()) { if (millis() - t0 > timeoutMs) return -1; }
  return (uint8_t)Serial.read();
}

void serviceBridge() {
  if (Serial.available() < 1) return;
  if ((uint8_t)Serial.peek() != 0x01) { Serial.read(); return; }   // resync on junk
  Serial.read();                                                   // consume start byte 0x01

  int len    = bridgeReadByte(50);
  int rspLen = bridgeReadByte(50);
  int cmd    = bridgeReadByte(50);
  if (len < 0 || rspLen < 0 || cmd < 0) return;
  if (len > 48) {
    // Not a frame the contract defines (the longest is a few bytes): swallow the declared data so
    // its tail is not re-parsed as a new frame, and answer nothing. Stops at the first gap.
    for (int i = 0; i < len; i++) if (bridgeReadByte(50) < 0) break;
    return;
  }
  if (rspLen > 40) rspLen = 40;

  uint8_t data[48];
  for (int i = 0; i < len; i++) { int b = bridgeReadByte(50); if (b < 0) return; data[i] = (uint8_t)b; }
  bool screenStale = false;     // set when a bridge reset changed the cached reading

  uint8_t rsp[1 + 2 * MV_BRIDGE_MAX_FIELDS] = {0};   // zeroed: 0x01/0x02 echo rspLen bytes, never stack junk
  int outLen = rspLen;          // default: echo the request's declared length (0x01/0x02)
  int outRspLen = rspLen;       // the length byte actually WRITTEN in the response header

  if (cmd == 0x01) {                       // interface version query
    rsp[0] = FW_VER_MAJOR; rsp[1] = FW_VER_MINOR; rsp[2] = FW_VER_PATCH;
  } else if (cmd == 0x02) {                // compatibility-contract query (shared with PocketOBI)
    rsp[0] = PROTOCOL_VERSION;             // app warns on mismatch
    rsp[1] = gammeId;                      // = GAMME_MV (4) -> Desk routes to the MV decoder
    rsp[2] = cellCount;                    // active cell count (10 for 36 V, 5 for 18 V)
  } else if (cmd == 0x10) {                // register read pass-through (see header comment)
    long fields[MV_BRIDGE_MAX_FIELDS];
    int reg = (len == 2) ? ((data[0] << 8) | data[1]) : -1;
    int n = -1;
    if (reg >= 0 && bridgeRegisterAllowed(reg)) {   // not allowed: sentinel, no wake, no bus
      // A wake that got no New-protocol answer (mute, T held low, Old protocol: mvLastWake, #77)
      // ends the request with the sentinel, as the device's own read stops there (#94 B2): reading
      // anyway cost every register its full retry budget on a dead bus, and sent New reads to an
      // Old pack. The next request wakes again (mvLastAnswerMs stays 0).
      const bool needWake = (mvLastAnswerMs == 0 || millis() - mvLastAnswerMs > MV_BRIDGE_WAKE_IDLE_MS);
      if (!needWake || mvWake()) n = mvReadRegister(reg, fields, MV_BRIDGE_MAX_FIELDS);
      mvLastAnswerMs = (n < 0) ? 0 : millis();   // a miss forces a wake on the next read
    }
    if (n < 0) {
      rsp[0] = 0xFF;                        // sentinel: no reply
      outLen = 1;
    } else {
      rsp[0] = (uint8_t)n;
      for (int i = 0; i < n; i++) {
        uint16_t v = (uint16_t)fields[i];   // truncates only if a field ever exceeds 65535
        rsp[1 + 2 * i]     = (uint8_t)(v & 0xFF);
        rsp[1 + 2 * i + 1] = (uint8_t)(v >> 8);
      }
      outLen = 1 + 2 * n;
    }
    outRspLen = outLen;                     // the actual length, not the (unknowable) request one
  } else if (cmd == 0x11) {                // lockout reset (disabled by default, see header comment)
    uint8_t before = 0, after = 0;
    ResetStatus st = RS_BAD_REQUEST;
    if (len == 1 && data[0] == MV_BRIDGE_RESET_QUERY) {
#if MV_RESET_ENABLED
      st = RS_READY;
#else
      st = RS_DISABLED;
#endif
    } else if (len == 1 && data[0] == MV_BRIDGE_RESET_CONFIRM) {
      if (bridgeResetCoolingDown()) {
        st = RS_BAD_REQUEST;                // cooldown: refused, nothing done (header comment)
      } else {
        // Re-reads the whole pack first and applies the screen's gate (reset.h): the request
        // carries no identity, so the pack attached now is judged on its own fresh reading.
        st = resetLockoutEx(before, after);
        if (st != RS_DISABLED) screenStale = true;   // `bat` now holds the pack just read
      }
    }
    rsp[0] = (uint8_t)st;
    rsp[1] = before;
    rsp[2] = after;
    rsp[3] = (st == RS_SURVIVED) ? 1 : 0;
    outLen = 4;
    outRspLen = 4;
  } else {
    outLen = 0;
    outRspLen = 0;
  }

  Serial.write((uint8_t)cmd);
  Serial.write((uint8_t)outRspLen);
  for (int i = 0; i < outLen; i++) Serial.write(rsp[i]);
  bridgeLastMs = millis();

  // The response goes out first; then the screen catches up with the reading the reset changed
  // (otherwise it kept showing the pre-reset mask / verdict until the next encoder or touch event).
  if (screenStale) {
    lastRenderedState = -1;
    render();
  }
}
