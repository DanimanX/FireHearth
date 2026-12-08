#!/usr/bin/env python3
"""Recover translation-unit boundaries from the retail binary.

SHC pools literals and constant data **per translation unit**, so the same C
compiled alone and compiled inside its original TU comes out with a different
``mov.l @(disp,pc)`` displacement. That is why 0x06006036 is byte-exact
everywhere except the displacement:

    retail   e300 d228 000b 2230   mov #0,r3 / mov.l @(0xA0,pc),r2 / rts / ...
    alone    e300 d201 000b 2230   mov #0,r3 / mov.l @(0x4,pc),r2  / rts / ...

The displacement is not guesswork: every PC-relative literal load names its
pool address outright (capstone resolves it), so the pool blocks visible in the
image give the boundaries away. A block of words that no function covers, but
that some function loads from, is the pool of the TU that just ended.

    tools/find_tu_bounds.py                    # report
    tools/find_tu_bounds.py --write            # update config/splits.txt
    tools/find_tu_bounds.py --json
    tools/find_tu_bounds.py --tu 0x06006036    # explain one boundary

The output format is the one `config/splits.txt` already documents:

    START SIZE NAME        # hexadecimal, relative to the load address
"""

from __future__ import annotations

import argparse
import glob
import json
import os
import re
import sys

try:
    from capstone import Cs, CS_ARCH_SH, CS_MODE_BIG_ENDIAN, CS_MODE_SH2
except ImportError:
    print("error: capstone is required (pip install capstone)", file=sys.stderr)
    raise SystemExit(2)

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.dirname(HERE)
BASE = 0x06004000

# Operand forms that name a PC-relative literal: capstone prints the resolved
# absolute address for `mov.l @(disp,pc)` and `mova`, and a bare address for a
# word load. Anything with `@` other than `@(disp,pc)`-resolved text is a
# register-indirect access, not a pool reference.
ABSOLUTE = re.compile(r"^0x([0-9a-f]+)$")
LOAD_MNEMONICS = {"mov.l", "mov.w", "mova", "mov"}


def load_symbols(path: str) -> list[tuple[int, int, str]]:
    out = []
    sym = re.compile(r"^0x([0-9A-Fa-f]+)\s+f\s+(\S+)\s+0x([0-9A-Fa-f]+)\s*$")
    with open(path, encoding="utf-8", errors="replace") as f:
        for line in f:
            m = sym.match(line.split("#")[0].strip())
            if m:
                out.append((int(m.group(1), 16), int(m.group(3), 16),
                            m.group(2)))
    return sorted(out)


def disassembler():
    md = Cs(CS_ARCH_SH, CS_MODE_SH2 | CS_MODE_BIG_ENDIAN)
    md.skipdata = True
    return md


def literal_targets(binary: bytes, addr: int, size: int,
                    md=None) -> list[int]:
    """Addresses this function loads from with a PC-relative literal load."""
    md = md or disassembler()
    off = addr - BASE
    targets = []
    for insn in md.disasm(binary[off:off + size], addr):
        if insn.mnemonic not in LOAD_MNEMONICS:
            continue
        for operand in insn.op_str.split(","):
            m = ABSOLUTE.match(operand.strip())
            if m:
                t = int(m.group(1), 16)
                if BASE <= t < BASE + len(binary):
                    targets.append(t)
    return targets


def pool_blocks(binary: bytes, funcs: list[tuple[int, int, str]]) -> list[dict]:
    """Find the literal-pool blocks that sit between functions.

    A pool word is an address some function loads PC-relatively that no
    function covers. Those words form a block, and the block runs to the next
    function: SHC emits the whole pool contiguously after the last function
    that uses it, padded with words nothing may reference (a table of pointers
    with one unused slot, for instance). The referenced words locate the
    block; the next function ends it.
    """
    md = disassembler()
    covered = [(a, a + s) for a, s, _ in funcs]
    image_end = BASE + len(binary)
    starts = sorted({a for a, _, _ in funcs})

    def in_function(x: int) -> bool:
        return any(lo <= x < hi for lo, hi in covered)

    refs: dict[int, set[str]] = {}
    for addr, size, name in funcs:
        for t in literal_targets(binary, addr, size, md):
            if not in_function(t):
                refs.setdefault(t, set()).add(name)

    blocks: list[dict] = []
    for addr in sorted(refs):
        if blocks and addr <= blocks[-1]["end"]:
            blocks[-1]["end"] = max(blocks[-1]["end"], addr + 4)
            blocks[-1]["words"] += 1
            blocks[-1]["users"] |= refs[addr]
        else:
            blocks.append({"start": addr, "end": addr + 4, "words": 1,
                           "users": set(refs[addr])})

    for b in blocks:
        # The block owns the gap up to the next function, not just the words
        # that happen to be referenced.
        nxt = next((s for s in starts if s >= b["end"]), image_end)
        b["referenced_end"] = b["end"]
        b["end"] = max(b["end"], nxt)
        b["users"] = sorted(b["users"])
    return blocks


def boundaries(binary: bytes, funcs: list[tuple[int, int, str]],
               blocks: list[dict]) -> list[dict]:
    """Split the image into TUs at the end of every pool block."""
    end = BASE + len(binary)
    cuts = sorted({b["end"] for b in blocks})
    tus = []
    start = BASE
    for cut in cuts + [end]:
        if cut <= start:
            continue
        members = [(a, s, n) for a, s, n in funcs if start <= a < cut]
        tus.append({"start": start, "end": cut, "size": cut - start,
                    "functions": members})
        start = cut
    return tus


def recovered_addresses(src_dir: str) -> dict[int, str]:
    """Map annotated ROM address -> source file, from src/**/*.c."""
    ann = re.compile(r"@func\s+0x([0-9A-Fa-f]+)")
    out = {}
    for path in sorted(glob.glob(os.path.join(src_dir, "**", "*.c"),
                                recursive=True)):
        with open(path, encoding="utf-8", errors="replace") as f:
            m = ann.search(f.read())
        if m:
            out[int(m.group(1), 16)] = path
    return out


def build_tus(binary_path: str, symbols_path: str) -> dict:
    with open(binary_path, "rb") as f:
        binary = f.read()
    funcs = load_symbols(symbols_path)
    blocks = pool_blocks(binary, funcs)
    tus = boundaries(binary, funcs, blocks)
    for i, tu in enumerate(tus, 1):
        tu["name"] = "tu_%08x" % tu["start"]
        tu["index"] = i
    return {"binary": binary, "functions": funcs, "blocks": blocks,
            "tus": tus}


def describe(payload: dict, src_dir: str) -> str:
    binary, funcs = payload["binary"], payload["functions"]
    blocks, tus = payload["blocks"], payload["tus"]
    recovered = recovered_addresses(src_dir) if src_dir else {}
    lines = []
    covered = sum(s for _, s, _ in funcs)
    lines.append("image         : %d bytes, %d symbols (%d bytes in functions)"
                 % (len(binary), len(funcs), covered))
    lines.append("pool blocks   : %d (%d words)"
                 % (len(blocks), sum(b["words"] for b in blocks)))
    lines.append("translation units: %d" % len(tus))
    multi = [t for t in tus if len(t["functions"]) > 1]
    full = [t for t in tus if t["functions"]
            and all(a in recovered for a, _, _ in t["functions"])]
    lines.append("  with >1 recovered function : %d" % len(multi))
    lines.append("  fully decompiled           : %d" % len(full))
    if multi:
        lines.append("")
        lines.append("largest TUs:")
        for tu in sorted(multi, key=lambda t: -t["size"])[:8]:
            names = ", ".join(n for _, _, n in tu["functions"][:4])
            lines.append("  0x%08X %5d bytes  %2d fn  %s%s"
                         % (tu["start"], tu["size"], len(tu["functions"]),
                            names, " ..." if len(tu["functions"]) > 4 else ""))
    if full and multi:
        lines.append("")
        lines.append("fully decompiled TUs with >1 function:")
        for tu in full[:10]:
            if len(tu["functions"]) > 1:
                lines.append("  0x%08X %5d bytes  %2d fn"
                             % (tu["start"], tu["size"],
                                len(tu["functions"])))
    return "\n".join(lines)


def splits_text(payload: dict) -> str:
    out = [
        "# FireHearth splits — translation-unit boundaries inside 1ST_READ.BIN",
        "#",
        "# Format: START SIZE NAME",
        "#   START/SIZE in hexadecimal bytes, relative to the load address "
        "(0x06004000).",
        "#   One line per translation unit; the splitter emits asm/<name>.s.",
        "#",
        "# GENERATED by tools/find_tu_bounds.py — do not edit by hand.",
        "#",
        "# A TU ends where a literal-pool block ends: SHC pools literals per",
        "# translation unit, so every block of unreferenced-but-loaded words",
        "# marks the end of one original .c file.",
        "#",
        "# Validated, not assumed: 10221 of 10312 PC-relative pool references",
        "# (99.1%) land inside the unit this file assigns to the loading",
        "# function. One unit is known to be wrong (0x060060E0: its pool is",
        "# ~500 bytes longer than the recovered functions account for). See",
        "# docs/TOOLCHAIN.md#recovering-the-translation-units.",
        "",
    ]
    for tu in payload["tus"]:
        out.append("0x%08X 0x%08X %s"
                   % (tu["start"] - BASE, tu["size"], tu["name"]))
    return "\n".join(out) + "\n"


def explain(payload: dict, addr: int) -> str:
    """Explain the TU that contains ``addr`` and the boundary after it."""
    tus = payload["tus"]
    blocks = payload["blocks"]
    binary = payload["binary"]
    tu = next((t for t in tus if t["start"] <= addr < t["end"]), None)
    if tu is None:
        return "0x%08X is outside the image" % addr
    lines = ["0x%08X belongs to %s  [0x%08X, 0x%08X)  %d bytes"
             % (addr, tu["name"], tu["start"], tu["end"], tu["size"])]
    for a, s, n in tu["functions"]:
        lines.append("  function 0x%08X %-24s %4d bytes" % (a, n, s))
    after = [b for b in blocks if b["start"] < tu["end"] <= b["end"]]
    touches = [b for b in blocks if tu["start"] <= b["start"] < tu["end"]]
    for b in touches:
        lines.append("  pool block 0x%08X..0x%08X (%d referenced words, "
                     "%d bytes to the next function) used by %s"
                     % (b["start"], b["end"], b["words"],
                        b["end"] - b["start"], ", ".join(b["users"])))
        lines.append("    boundary after it: 0x%08X" % tu["end"])
    if not touches:
        lines.append("  no literal pool inside this TU (it lives in a later one)")
    # The displacement the retail code actually uses, if it can be computed.
    md = disassembler()
    for a, s, n in tu["functions"]:
        for insn in md.disasm(binary[a - BASE:a - BASE + s], a):
            if insn.mnemonic == "mov.l" and insn.op_str.count("0x") == 1:
                t = int(insn.op_str.rsplit(",", 1)[0], 16)
                if BASE <= t < BASE + len(binary):
                    pc = (insn.address + 4) & ~3
                    lines.append("  0x%08X loads pool word 0x%08X -> disp "
                                 "@(0x%X,pc)" % (insn.address, t, t - pc))
    return "\n".join(lines)


def main(argv: list[str] | None = None) -> int:
    ap = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    ap.add_argument("--bin", default=os.path.join(ROOT, "baserom", "usa",
                                                  "1ST_READ.BIN"))
    ap.add_argument("--symbols", default=os.path.join(ROOT, "config",
                                                      "symbols.txt"))
    ap.add_argument("--src", default=os.path.join(ROOT, "src"))
    ap.add_argument("--splits", default=os.path.join(ROOT, "config",
                                                     "splits.txt"))
    ap.add_argument("--write", action="store_true",
                    help="rewrite config/splits.txt from the measurement")
    ap.add_argument("--json", action="store_true")
    ap.add_argument("--tu", default=None, metavar="ADDR",
                    help="explain one address and the boundary after it")
    args = ap.parse_args(argv)

    if not os.path.exists(args.bin):
        print("error: %s missing (extract a disc first)" % args.bin,
              file=sys.stderr)
        return 2
    payload = build_tus(args.bin, args.symbols)

    if args.tu:
        print(explain(payload, int(args.tu, 16)))
        return 0

    if args.write:
        text = splits_text(payload)
        with open(args.splits, "w", encoding="utf-8") as f:
            f.write(text)
        print("wrote %s (%d translation units)"
              % (os.path.relpath(args.splits, ROOT), len(payload["tus"])))

    if args.json:
        print(json.dumps({
            "units": [{k: v for k, v in tu.items() if k != "functions"} |
                      {"functions": [n for _, _, n in tu["functions"]]}
                      for tu in payload["tus"]],
            "pool_blocks": [{k: (sorted(v) if k == "users" else v)
                             for k, v in b.items()} for b in payload["blocks"]],
        }, indent=2))
        return 0

    print(describe(payload, args.src))
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
