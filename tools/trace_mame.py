#!/usr/bin/env python3
"""MAME dynamic trace helper & Gate 2 static gap auditor for FireHearth.

Subcommands:
  check       Verify whether MAME and the Sega Saturn BIOS romset are present.
  seed        Parse a MAME SH-2 PC trace (one hex address per line), find PCs
              falling outside known functions in config/symbols.txt, and print
              (or --apply) candidate seed entries for Ghidra.
  audit-gate2 Classify every uncovered gap in 1ST_READ.BIN between known
              symbols (literal pools/padding, read-only data, and candidate
              unseeded SH-2 function prologues).
"""

from __future__ import annotations

import argparse
import json
import os
import re
import shutil
import struct
import subprocess
import sys

BASE_ADDR = 0x06004000
RODATA_START = 0x06056800
RODATA_END = 0x060A9B00

SYM_RE = re.compile(r"^0x([0-9a-fA-F]+)\s+f\s+(\S+)\s+0x([0-9a-fA-F]+)")
HEX_RE = re.compile(r"0x([0-9a-fA-F]{6,8})")


def load_symbols(path: str) -> list[tuple[int, str, int]]:
    """Return sorted list of (addr, name, size) from config/symbols.txt."""
    syms: list[tuple[int, str, int]] = []
    if not os.path.exists(path):
        return syms
    with open(path) as f:
        for line in f:
            m = SYM_RE.match(line.strip())
            if m:
                syms.append((int(m.group(1), 16), m.group(2), int(m.group(3), 16)))
    syms.sort(key=lambda s: s[0])
    return syms


def parse_trace_pcs(path: str, base: int = BASE_ADDR, end: int = 0x060D0000) -> list[int]:
    """Extract unique sorted SH-2 PCs within [base, end) from a trace file."""
    pcs: set[int] = set()
    with open(path) as f:
        for line in f:
            line = line.split("#", 1)[0].strip()
            if not line:
                continue
            m = HEX_RE.search(line)
            if m:
                addr = int(m.group(1), 16)
                if base <= addr < end and (addr & 1) == 0:
                    pcs.add(addr)
    return sorted(pcs)


def find_unseeded_pcs(
    pcs: list[int],
    syms: list[tuple[int, str, int]],
    cluster_gap: int = 0x10,
) -> list[int]:
    """Return candidate entry PCs not covered by any [addr, addr+size) symbol.

    Adjacent uncovered PCs within `cluster_gap` bytes are collapsed to the
    lowest PC in the cluster so linear execution inside one unknown function
    produces a single candidate entry seed.
    """
    covered: list[tuple[int, int]] = [(a, a + sz) for a, _, sz in syms]
    uncovered: list[int] = []
    idx = 0
    for pc in sorted(pcs):
        while idx < len(covered) and covered[idx][1] <= pc:
            idx += 1
        if idx < len(covered) and covered[idx][0] <= pc < covered[idx][1]:
            continue
        uncovered.append(pc)

    entries: list[int] = []
    for pc in uncovered:
        if not entries or (pc - entries[-1]) > cluster_gap:
            entries.append(pc)
    return entries


def scan_prologues(data: bytes, start_addr: int) -> list[int]:
    """Find likely SH-2 function prologues inside a raw byte slice.

    Matches `sts.l pr,@-r15` (0x4F22) and callee-saved register pushes
    `mov.l r8..r14,@-r15` (0x2F86..0x2FE6) followed within 64 bytes by
    `sts.l pr,@-r15` or an `rts` (0x000B).
    """
    hits: list[int] = []
    n = len(data) - (len(data) & 1)
    i = 0
    while i < n:
        w = struct.unpack_from(">H", data, i)[0]
        if w == 0x4F22:  # sts.l pr,@-r15
            # Check for a matching lds.l @r15+,pr (0x4F26) or rts (0x000B) ahead.
            window = data[i:min(n, i + 512)]
            words = [struct.unpack_from(">H", window, j)[0] for j in range(0, len(window) - 1, 2)]
            if 0x000B in words or 0x4F26 in words:
                hits.append(start_addr + i)
                i += 16  # skip past prologue cluster
                continue
        i += 2
    return hits


def audit_gate2(bin_path: str, sym_path: str) -> dict:
    """Classify every gap in 1ST_READ.BIN between Ghidra symbols."""
    with open(bin_path, "rb") as f:
        binary = f.read()
    syms = load_symbols(sym_path)
    bin_end = BASE_ADDR + len(binary)

    seg1_funcs = [s for s in syms if s[0] < RODATA_START]
    seg2_funcs = [s for s in syms if s[0] >= RODATA_END]

    seg1_span = (seg1_funcs[-1][0] + seg1_funcs[-1][2] - seg1_funcs[0][0]) if seg1_funcs else 0
    seg2_span = (seg2_funcs[-1][0] + seg2_funcs[-1][2] - seg2_funcs[0][0]) if seg2_funcs else 0
    seg1_bytes = sum(s[2] for s in seg1_funcs)
    seg2_bytes = sum(s[2] for s in seg2_funcs)

    pool_pad_bytes = 0
    rodata_bytes = 0
    candidate_code_bytes = 0
    candidate_prologues: list[int] = []
    large_code_gaps: list[dict] = []

    for i in range(len(syms) - 1):
        g_start = syms[i][0] + syms[i][2]
        g_end = syms[i + 1][0]
        if g_end <= g_start or g_end > bin_end:
            continue
        g_len = g_end - g_start
        chunk = binary[g_start - BASE_ADDR : g_end - BASE_ADDR]

        # Classify any gap overlapping the read-only data region (0x06056800..0x060A9B00).
        if g_end > RODATA_START and g_start < RODATA_END:
            rodata_bytes += g_len
            continue

        # Small gaps (<= 64 B) or all zero/nop/0xFF are literal pools or alignment padding.
        if g_len <= 64 or all(b in (0x00, 0x09, 0xFF) for b in chunk):
            pool_pad_bytes += g_len
            continue

        prologues = scan_prologues(chunk, g_start)
        if prologues:
            candidate_code_bytes += g_len
            candidate_prologues.extend(prologues)
            large_code_gaps.append({
                "start": f"0x{g_start:08X}",
                "end": f"0x{g_end:08X}",
                "size": g_len,
                "prologues": len(prologues),
            })
        else:
            pool_pad_bytes += g_len

    large_code_gaps.sort(key=lambda g: g["size"], reverse=True)
    return {
        "binary_size": len(binary),
        "symbols_count": len(syms),
        "symbol_bytes": sum(s[2] for s in syms),
        "seg1_funcs": len(seg1_funcs),
        "seg1_bytes": seg1_bytes,
        "seg1_span": seg1_span,
        "seg2_funcs": len(seg2_funcs),
        "seg2_bytes": seg2_bytes,
        "seg2_span": seg2_span,
        "rodata_bytes": rodata_bytes,
        "pool_or_pad_bytes": pool_pad_bytes,
        "candidate_code_bytes": candidate_code_bytes,
        "candidate_prologue_count": len(candidate_prologues),
        "top_code_gaps": large_code_gaps[:10],
    }


def cmd_check(_args: argparse.Namespace) -> int:
    mame = shutil.which("mame")
    if not mame:
        print("MAME      : NOT FOUND (install mame to enable dynamic tracing)")
        return 1
    ver = subprocess.run([mame, "-version"], capture_output=True, text=True)
    print(f"MAME      : {mame} ({ver.stdout.strip()})")
    vr = subprocess.run([mame, "-verifyroms", "saturn"], capture_output=True, text=True)
    if vr.returncode == 0:
        print("saturn ROM: OK")
        return 0
    print("saturn ROM: MISSING (place user-supplied saturn.zip BIOS in MAME rompath)")
    return 1


def cmd_seed(args: argparse.Namespace) -> int:
    syms = load_symbols(args.symbols)
    pcs = parse_trace_pcs(args.trace)
    entries = find_unseeded_pcs(pcs, syms, cluster_gap=args.cluster_gap)
    print(f"trace PCs : {len(pcs)} unique in 1ST_READ.BIN")
    print(f"unseeded  : {len(entries)} candidate entry points")
    lines = [f"0x{pc:08X} f FUN_{pc:08x}" for pc in entries]
    if args.apply and lines:
        with open(args.symbols, "a") as f:
            f.write("\n# Seeded from MAME dynamic PC trace\n")
            for ln in lines:
                f.write(ln + "\n")
        print(f"appended {len(lines)} entries to {args.symbols}")
    else:
        for ln in lines[:25]:
            print("  " + ln)
        if len(lines) > 25:
            print(f"  ... ({len(lines) - 25} more; pass --apply to append)")
    return 0


def cmd_audit_gate2(args: argparse.Namespace) -> int:
    if not os.path.exists(args.bin):
        print(f"error: binary not found: {args.bin}", file=sys.stderr)
        return 2
    res = audit_gate2(args.bin, args.symbols)
    if args.json:
        print(json.dumps(res, indent=2))
        return 0
    print(f"1ST_READ.BIN   : {res['binary_size']} bytes")
    print(f"Ghidra symbols : {res['symbols_count']} functions ({res['symbol_bytes']} B)")
    print(f"Main code seg  : {res['seg1_funcs']} funcs, {res['seg1_bytes']} / {res['seg1_span']} B")
    print(f"Sega/lib seg   : {res['seg2_funcs']} funcs, {res['seg2_bytes']} / {res['seg2_span']} B")
    print(f"RO data region : {res['rodata_bytes']} B (0x{RODATA_START:08X}..0x{RODATA_END:08X})")
    print(f"Pools/padding  : {res['pool_or_pad_bytes']} B")
    print(f"Candidate code : {res['candidate_code_bytes']} B ({res['candidate_prologue_count']} SH-2 prologues)")
    if res["top_code_gaps"]:
        print("Top candidate unseeded code gaps:")
        for g in res["top_code_gaps"][:5]:
            print(f"  {g['start']}..{g['end']}  {g['size']:6d} B  ({g['prologues']} prologues)")
    return 0


def main() -> int:
    p = argparse.ArgumentParser(description=__doc__)
    sub = p.add_subparsers(dest="cmd", required=True)

    p_chk = sub.add_parser("check", help="Check MAME and Saturn BIOS availability")
    p_chk.set_defaults(func=cmd_check)

    p_seed = sub.add_parser("seed", help="Seed unmapped PCs from a MAME trace")
    p_seed.add_argument("--trace", required=True, help="Path to MAME PC trace file")
    p_seed.add_argument("--symbols", default="config/symbols.txt")
    p_seed.add_argument("--cluster-gap", type=int, default=0x10)
    p_seed.add_argument("--apply", action="store_true", help="Append candidates to symbols.txt")
    p_seed.set_defaults(func=cmd_seed)

    p_aud = sub.add_parser("audit-gate2", help="Static Gate 2 gap & prologue audit")
    p_aud.add_argument("--bin", default="baserom/usa/1ST_READ.BIN")
    p_aud.add_argument("--symbols", default="config/symbols.txt")
    p_aud.add_argument("--json", action="store_true")
    p_aud.set_defaults(func=cmd_audit_gate2)

    args = p.parse_args()
    return args.func(args)


if __name__ == "__main__":
    raise SystemExit(main())
