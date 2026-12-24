"""hostsim: build and run the reset-path host test (reset_test_main.cpp, README.md).

    python tools/hostsim/test_reset.py                      # this tree
    python tools/hostsim/test_reset.py --fw-dir <old tree> --old-api   # an older tree, same checks

Compiles the firmware's real reset.cpp, decode.cpp, verdict.cpp and errclass.cpp with
MV_RESET_ENABLED=1 against shim/ and a fake pack bus. Output goes to tools/hostsim/out/ only.
Exit code 1 if any check fails. CXX overrides the compiler (default g++).
"""
import argparse
import os
import shutil
import subprocess
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
TREE = os.path.dirname(os.path.dirname(HERE))
SOURCES = ["reset.cpp", "decode.cpp", "verdict.cpp", "errclass.cpp", "bridge.cpp"]


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--fw-dir", default=TREE, help="firmware tree to test (default: this one)")
    ap.add_argument("--old-api", action="store_true",
                    help="skip the checks that need the newer reset.h API (HOSTSIM_OLD_API)")
    a = ap.parse_args()

    cxx = os.environ.get("CXX", "g++")
    if not shutil.which(cxx.split()[0]):
        sys.exit("%s not found (MinGW-w64 g++ on Windows)" % cxx)
    out = os.path.join(HERE, "out")
    os.makedirs(out, exist_ok=True)
    exe = os.path.join(out, "reset_test" + (".exe" if os.name == "nt" else ""))
    cmd = cxx.split() + ["-std=c++17", "-O1", "-Wall", "-Wno-unused-function",
                         "-DPOCKETOBI_HOSTSIM", "-DMV_RESET_ENABLED=1", "-DPOCKETOBI_BSL_BOARD=1",
                         "-I" + os.path.join(HERE, "shim"), "-I" + a.fw_dir,
                         os.path.join(HERE, "reset_test_main.cpp")]
    cmd += [os.path.join(a.fw_dir, s) for s in SOURCES]
    if a.old_api:
        cmd.append("-DHOSTSIM_OLD_API")
    cmd += ["-o", exe]
    r = subprocess.run(cmd)
    if r.returncode:
        sys.exit("build failed")
    return subprocess.run([exe]).returncode


if __name__ == "__main__":
    sys.exit(main())
