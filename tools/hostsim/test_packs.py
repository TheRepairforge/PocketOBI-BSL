"""hostsim: decode + verdict of recorded real packs, firmware and PackScope (README.md).

    python tools/hostsim/test_packs.py                 # firmware, and PackScope if found
    python tools/hostsim/test_packs.py --desk <dir>    # PackScope checkout (default: ../PackScope)
    python tools/hostsim/test_packs.py --show          # print every decoded field

A pack may carry "survived": true (its lock survived a full reset run this session, the D84 memory: both
sides get it after the read) and "desk_pending": {key: why} (a firmware change PackScope does not mirror
yet: that key is printed PENDING for PackScope instead of failing; remove it once PackScope follows).

packs.json holds the register frames of real packs read on the bench and, per pack, what decode and
verdict must give ('expect'). The firmware's real decode.cpp / verdict.cpp / errclass.cpp / reset.cpp
run on a fake bus answering those frames (packs_test_main.cpp); PackScope's decode_all() and verdict
run on the same frames. Each side must match 'expect', and the two sides must match each other on
every field they both compute. Exit code 1 on any failure. CXX overrides the compiler (default g++).
"""
import argparse
import json
import os
import re
import shutil
import subprocess
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
TREE = os.path.dirname(os.path.dirname(HERE))
SOURCES = ["decode.cpp", "verdict.cpp", "errclass.cpp", "reset.cpp"]
VERDICTS = {0: "UNKNOWN", 1: "HEALTHY", 2: "REPAIRABLE", 3: "SUSPECT", 4: "REAL_FAULT"}
RC = {0: "NONE", 1: "LIKELY", 2: "FUTILE", 3: "POSSIBLE"}
LC = {0: "NONE", 1: "OVERVOLT", 2: "CELL", 3: "IMBALANCE", 4: "OVERDISCH", 5: "CHARGE", 6: "CURRENT",
      7: "THERMAL", 8: "OTHER"}   # verdict.h MvLockClass


def str_ids():
    txt = open(os.path.join(TREE, "strings_i18n.h"), encoding="utf-8").read()
    body = re.search(r"enum StrId\s*\{(.*?)\};", txt, re.S).group(1)
    body = re.sub(r"//[^\n]*", "", body)
    body = re.sub(r"/\*.*?\*/", "", body, flags=re.S)
    return [n.strip() for n in body.split(",") if n.strip()]


def feed(packs):
    lines = []
    for p in packs:
        lines.append("PACK " + p["name"])
        for reg, v in p["regs"].items():
            lines.append("R %s -" % reg if v is None else "R %s %d %s" % (reg, len(v), " ".join(map(str, v))))
        if p.get("survived"):
            lines.append("SURVIVED")
        lines.append("END")
    return "\n".join(lines) + "\n"


def firmware(packs):
    cxx = os.environ.get("CXX", "g++")
    if not shutil.which(cxx.split()[0]):
        sys.exit("%s not found (MinGW-w64 g++ on Windows)" % cxx)
    out = os.path.join(HERE, "out")
    os.makedirs(out, exist_ok=True)
    exe = os.path.join(out, "packs_test" + (".exe" if os.name == "nt" else ""))
    cmd = cxx.split() + ["-std=c++17", "-O1", "-Wall", "-Wno-unused-function",
                         "-DPOCKETOBI_HOSTSIM", "-DMV_RESET_ENABLED=1", "-DPOCKETOBI_BSL_BOARD=1",
                         "-I" + os.path.join(HERE, "shim"), "-I" + TREE,
                         os.path.join(HERE, "packs_test_main.cpp")]
    cmd += [os.path.join(TREE, s) for s in SOURCES] + ["-o", exe]
    if subprocess.run(cmd).returncode:
        sys.exit("build failed")
    r = subprocess.run([exe], input=feed(packs), capture_output=True, text=True, check=True)
    names = str_ids()
    res = {}
    for ln in r.stdout.strip().splitlines():
        name, rest = ln.split(" ", 1)
        kv = dict(t.split("=", 1) for t in rest.split(" "))
        res[name] = {
            "valid": kv["valid"] == "1", "model": int(kv["model"]), "is18": kv["is18"] == "1",
            "packV": int(kv["packV"]), "bankL": int(kv["bankL"]), "bankH": int(kv["bankH"]),
            "cells": [int(x) for x in kv["cells"].split(",")], "spread": int(kv["spread"]),
            "lock": kv["lock"], "answered1016": kv["answered1016"] == "1",
            "verdict": VERDICTS[int(kv["verdict"])],
            "reason": names[int(kv["reason"])][2:], "action": names[int(kv["action"])][2:],
            "reset": RC[int(kv["rc"])], "nonResettable": kv["nonres"] == "1",
            "packLocked": kv["packLocked"] == "1", "maker": kv["maker"] == "1",
            "makerKnown": kv["makerKnown"] == "1", "soc": int(kv["soc"]),
            "fuse": kv["fuse"] == "1", "crit": kv["crit"] == "1",
            "codeFault": kv["codeFault"] == "1", "codeSuspect": kv["codeSuspect"] == "1",
            "faultFam": int(kv["faultFam"]), "suspectFam": int(kv["suspectFam"]),
            "charges": int(kv["charges"]),
            "codes": [int(x) for x in kv["codes"].split(",") if x],
            "stored": kv["stored"] == "1", "storedBankL": int(kv["storedBankL"]),
            "storedBankH": int(kv["storedBankH"]),
            "temp": int(kv["temp"]), "current": int(kv["current"]),
            "storedTemp": int(kv["storedTemp"]), "storedCurrent": int(kv["storedCurrent"]),
            "tripValid": kv["tripValid"] == "1", "trip": kv["trip"],
            "tripIo": [int(x) for x in kv["tripIo"].split(",")], "tripFuse": kv["tripFuse"] == "1",
            "tripClass": LC[int(kv["tripClass"])],
        }
    return res


def desk(packs, desk_dir):
    sys.path.insert(0, desk_dir)
    from packscope.gammes.hikoki.decode import decode_all
    from packscope.gammes.hikoki import verdict as V

    def mv(x):
        return int(round(x * 1000))

    res = {}
    for p in packs:
        regs = {int(k): v for k, v in p["regs"].items()}
        b = decode_all(lambda reg: regs.get(reg))
        if b.valid and p.get("survived"):
            b.mask_survived_reset = True           # the session memory after a run (D84)
        v = V.compute_verdict(b) if b.valid else None
        maker, known = V.mv_maker_broken(b.model_id, b.lock_flags)
        res[p["name"]] = {
            "valid": b.valid, "model": b.model_id, "is18": b.is_18v, "packV": mv(b.pack_v),
            "bankL": mv(b.bank_l_v), "bankH": mv(b.bank_h_v), "cells": [mv(c) for c in b.cell_l],
            "spread": mv(b.cell_spread_l), "lock": ",".join("%02X" % x for x in b.lock_flags),
            "verdict": v.name if v is not None else "UNKNOWN",
            "reason": V.verdict_reason(b, v) if v is not None else None,
            "action": V.verdict_action(b, v) if v is not None else None,
            "reset": V.reset_confidence(b, v).name if v is not None else "NONE",
            "nonResettable": V.reset_non_resettable_warning(b),
            "packLocked": V.mv_pack_locked(b.model_id, b.lock_flags), "maker": maker,
            "makerKnown": known, "soc": int(round(b.soc_pct)), "fuse": b.fuse_blown,
            "crit": b.critical_over_charge, "codeFault": b.code_fault,
            "codeSuspect": b.code_suspect, "faultFam": int(b.fault_fam),
            "suspectFam": int(b.suspect_fam), "charges": b.charge_count,
            "codes": list(b.error_code), "stored": b.stored_valid,
            "storedBankL": mv(b.stored_bank_l_v), "storedBankH": mv(b.stored_bank_h_v),
            "temp": int(b.temp_c), "current": b.current_raw, "storedTemp": int(b.stored_temp_c),
            "storedCurrent": b.stored_current_raw, "tripValid": b.trip_valid,
            "trip": ",".join("%02X" % x for x in b.trip_flags), "tripIo": list(b.trip_io),
            "tripFuse": b.trip_fuse, "tripClass": V.mv_trip_class(b.model_id, b.trip_flags).name,
        }
    return res


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--desk", default=os.path.join(os.path.dirname(TREE), "PackScope"))
    ap.add_argument("--show", action="store_true")
    a = ap.parse_args()
    data = json.load(open(os.path.join(HERE, "packs.json"), encoding="utf-8"))
    packs = data["packs"]
    sides = {"firmware": firmware(packs)}
    if os.path.isdir(os.path.join(a.desk, "packscope")):
        sides["PackScope"] = desk(packs, a.desk)
    else:
        print("PackScope not found at %s: firmware only" % a.desk)
    fail = 0
    for p in packs:
        n = p["name"]
        for side, res in sides.items():
            got = res[n]
            if a.show:
                print("%-4s %-9s %s" % (n, side, json.dumps(got)))
            pending = p.get("desk_pending", {}) if side == "PackScope" else {}
            for k, want in p.get("expect", {}).items():
                if k in pending:
                    print("PENDING %s %s: %s = %r, firmware expects %r  (%s)" % (n, side, k, got.get(k), want, pending[k]))
                    continue
                if got.get(k) != want:
                    fail += 1
                    print("FAIL %s %s: %s = %r, expected %r  (%s)" % (n, side, k, got.get(k), want, p["desc"]))
        if len(sides) == 2:
            fw, dk = sides["firmware"][n], sides["PackScope"][n]
            for k in fw:
                if k in p.get("desk_pending", {}):
                    continue                       # reported as PENDING above
                if k in dk and fw[k] != dk[k]:
                    fail += 1
                    print("FAIL %s firmware vs PackScope: %s = %r vs %r" % (n, k, fw[k], dk[k]))
        if not p.get("expect"):
            fail += 1
            print("FAIL %s: no 'expect' block" % n)
    print("%d packs, %s: %s" % (len(packs), " + ".join(sides), "%d failure(s)" % fail if fail else "all pass"))
    return 1 if fail else 0


if __name__ == "__main__":
    sys.exit(main())
