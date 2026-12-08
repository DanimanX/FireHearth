#!/usr/bin/env python3
"""Validate the extracted 1ST_READ.BIN / IP.BIN before touching Ghidra.

Checks size, SHA-256, IP header, the offsets where "SEGA SEGASATURN"
appears (to decide the real entry point) and basic SH-2 instruction
statistics. Read-only: no files are written.
"""

from __future__ import annotations

import argparse
import os
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import saturn_disc  # noqa: E402

MAGIC_SCAN = 0x4000
STATS_BYTES = 0x2000


def sh2_stats(data: bytes, base: int) -> dict:
    try:
        from capstone import Cs, CS_ARCH_SH, CS_MODE_BIG_ENDIAN, CS_MODE_SH2
    except ImportError:
        return {"available": False}
    md = Cs(CS_ARCH_SH, CS_MODE_SH2 | CS_MODE_BIG_ENDIAN)
    md.skipdata = True
    stats = {"available": True, "instructions": 0, "nop": 0, "rts": 0,
             "calls": 0, "branches": 0, "pool_words": 0, "invalid": 0}
    for insn in md.disasm(data, base):
        stats["instructions"] += 1
        m = insn.mnemonic
        if m == "nop":
            stats["nop"] += 1
        elif m == "rts":
            stats["rts"] += 1
        elif m in ("jsr", "bsr", "bsrf", "jsr/n"):
            stats["calls"] += 1
        elif m in ("jmp", "bra", "braf", "bt", "bf", "bt/s", "bf/s"):
            stats["branches"] += 1
        elif m == ".byte":
            stats["invalid"] += 1
    return stats


def main(argv: list[str] | None = None) -> int:
    ap = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    ap.add_argument("--bin", default="baserom/1ST_READ.BIN")
    ap.add_argument("--ip", default="baserom/IP.BIN")
    ap.add_argument("--base", default="0x06004000", help="load address of 1ST_READ.BIN")
    args = ap.parse_args(argv)

    base = int(args.base, 16)
    bin_path = args.bin
    if not os.path.exists(bin_path):
        print("error: %s not found." % bin_path, file=sys.stderr)
        print("       put your own Saturn dump in baserom/ and run:", file=sys.stderr)
        print("       make extract DISC=baserom/<game>.cue", file=sys.stderr)
        return 2

    size = os.path.getsize(bin_path)
    print("binary    : %s" % bin_path)
    print("size      : %d bytes (0x%X)" % (size, size))
    print("sha256    : %s" % saturn_disc.sha256_file(bin_path))
    print("load base : 0x%08X" % base)

    with open(bin_path, "rb") as f:
        head = f.read(MAGIC_SCAN)
    offsets = []
    pos = 0
    while True:
        pos = head.find(saturn_disc.SATURN_MAGIC, pos)
        if pos < 0:
            break
        offsets.append(pos)
        pos += 16

    print()
    if offsets:
        print("magic 'SEGA SEGASATURN' found at: %s"
              % ", ".join("0x%X" % o for o in offsets))
        candidates = []
        for off in offsets:
            if off in (0, 0x1000):
                candidates.append(base + off)
        if candidates:
            print("entry candidates: %s" % ", ".join("0x%08X" % c for c in candidates))
        else:
            print("entry candidates: 0x%08X (offset 0, no 0x1000 header detected)" % base)
    else:
        print("magic 'SEGA SEGASATURN' not found in the first 0x%X bytes." % MAGIC_SCAN)
        print("This file looks like raw SH-2 code; entry candidate: 0x%08X." % base)
        print("(A missing magic is normal when 1ST_READ.BIN has no header copy.)")

    print()
    with open(bin_path, "rb") as f:
        stats = sh2_stats(f.read(STATS_BYTES), base)
    if not stats.get("available"):
        print("SH-2 stats: capstone not installed, skipped (pip install capstone)")
    else:
        print("SH-2 stats (first 0x%X bytes):" % STATS_BYTES)
        print("  instructions : %d" % stats["instructions"])
        print("  nop          : %d" % stats["nop"])
        print("  rts          : %d" % stats["rts"])
        print("  calls        : %d" % stats["calls"])
        print("  branches     : %d" % stats["branches"])
        print("  undecodable  : %d" % stats["invalid"])

    rc = 0
    if os.path.exists(args.ip):
        print()
        with open(args.ip, "rb") as f:
            ip = saturn_disc.parse_ipbin(f.read(4096))
        print(saturn_disc.format_ipbin(ip))
        if not ip["magic_ok"]:
            print("warning: IP.BIN magic is missing; the dump may be misaligned.",
                  file=sys.stderr)
            rc = 1
    else:
        print()
        print("IP.BIN not present (optional once 1ST_READ.BIN is extracted).")

    print()
    print("verdict: %s" % ("OK" if rc == 0 else "WARNINGS"))
    return rc


if __name__ == "__main__":
    raise SystemExit(main())
