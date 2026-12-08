#!/usr/bin/env python3
"""Decompilation coverage for FireHearth.

A function is *known* when it appears in config/symbols.txt (seeded from
Ghidra), and *decompiled* when a source file carries:

    // @func 0x06004000 MATCHING
    // @func 0x06004120 NON_MATCHING

`MATCHING` means the function was verified byte-identical against the
original binary. `--update-readme` rewrites the progress block between the
coverage markers in README.md.
"""

from __future__ import annotations

import argparse
import glob
import json
import os
import re
import sys

ANNOT = re.compile(r"@func\s+0x([0-9A-Fa-f]+)(?:\s+(NON_MATCHING|MATCHING))?")
BEGIN = "<!-- coverage:start -->"
END = "<!-- coverage:end -->"


def load_functions(path: str) -> dict[int, int | None]:
    """Parse config/symbols.txt -> {address: size or None} for functions."""
    funcs: dict[int, int | None] = {}
    order: list[int] = []
    if not os.path.exists(path):
        return funcs
    with open(path, "r", encoding="utf-8", errors="replace") as f:
        for line in f:
            line = line.split("#", 1)[0].strip()
            if not line:
                continue
            parts = line.replace(",", " ").split()
            if len(parts) < 3:
                continue
            if not parts[1].lower().startswith("f"):
                continue
            try:
                addr = int(parts[0], 16)
            except ValueError:
                continue
            size = None
            if len(parts) >= 4:
                try:
                    size = int(parts[3], 16)
                except ValueError:
                    size = None
            funcs[addr] = size
            order.append(addr)
    order.sort()
    for i, addr in enumerate(order):
        if funcs[addr] is None:
            nxt = order[i + 1] if i + 1 < len(order) else None
            funcs[addr] = (nxt - addr) if nxt is not None else 0
    return funcs


def scan_sources(src_dir: str) -> dict[int, str]:
    """Return {address: 'MATCHING'|'NON_MATCHING'|'DRAFT'} from @func markers."""
    found: dict[int, str] = {}
    for path in glob.glob(os.path.join(src_dir, "**", "*.[ch]"), recursive=True):
        try:
            text = open(path, "r", encoding="utf-8", errors="replace").read()
        except OSError:
            continue
        for addr, state in ANNOT.findall(text):
            key = int(addr, 16)
            state = state or "DRAFT"
            # A matching annotation wins over a draft; a later NON_MATCHING
            # does not downgrade an earlier MATCHING.
            prev = found.get(key)
            if state == "MATCHING" or prev is None or prev == "DRAFT":
                found[key] = state
    return found


def compute(symbols_path: str = "config/symbols.txt",
            src_dir: str = "src") -> dict:
    funcs = load_functions(symbols_path)
    annotations = scan_sources(src_dir)
    total_bytes = sum(s or 0 for s in funcs.values())
    matched = {a for a, s in annotations.items() if s == "MATCHING" and a in funcs}
    nonmatching = {a for a, s in annotations.items() if s == "NON_MATCHING" and a in funcs}
    drafted = {a for a, s in annotations.items() if s == "DRAFT" and a in funcs}
    matched_bytes = sum(funcs[a] or 0 for a in matched)
    unknown = set(annotations) - set(funcs)
    return {
        "functions_total": len(funcs),
        "functions_matched": len(matched),
        "functions_nonmatching": len(nonmatching),
        "functions_drafted": len(drafted),
        "bytes_total": total_bytes,
        "bytes_matched": matched_bytes,
        "pct_functions": (100.0 * len(matched) / len(funcs)) if funcs else 0.0,
        "pct_bytes": (100.0 * matched_bytes / total_bytes) if total_bytes else 0.0,
        "unknown_annotations": sorted(unknown),
        "missing": sorted(set(funcs) - matched - nonmatching - drafted),
    }


def bar(pct: float, width: int = 40) -> str:
    filled = int(round(width * max(0.0, min(100.0, pct)) / 100.0))
    return "#" * filled + "." * (width - filled)


def render(data: dict) -> str:
    pct = data["pct_bytes"]
    lines = [
        "### Decompilation progress — Magic Knight Rayearth",
        "",
        "**%.1f%% decompiled · %.1f%% remaining**" % (pct, 100.0 - pct),
        "",
        "`%s`" % bar(pct),
        "",
        "| | functions | code bytes | % of code in functions |",
        "|---|---:|---:|---:|",
        "| Decompiled to C | %d / %d | %d / %d | **%.1f%%** |"
        % (data["functions_matched"], data["functions_total"],
           data["bytes_matched"], data["bytes_total"], data["pct_bytes"]),
        "| …of which verified bit-exact | %d | %d | %.1f%% |"
        % (data["functions_matched"], data["bytes_matched"], data["pct_bytes"]),
        "| **Remaining** | %d | %d | **%.1f%%** |"
        % (data["functions_total"] - data["functions_matched"],
           data["bytes_total"] - data["bytes_matched"],
           100.0 - data["pct_bytes"]),
    ]
    if data["functions_total"] == 0:
        lines += [
            "",
            "No symbols yet: run `make ghidra` to import the binary and seed",
            "`config/symbols.txt`, then `make split`.",
        ]
    if data["functions_drafted"] or data["functions_nonmatching"]:
        lines += [
            "",
            "Drafted: %d · NON_MATCHING: %d."
            % (data["functions_drafted"], data["functions_nonmatching"]),
        ]
    if data["unknown_annotations"]:
        lines += [
            "",
            "Warning: %d addresses annotated in `src/` are not in "
            "`config/symbols.txt`." % len(data["unknown_annotations"]),
        ]
    return "\n".join(lines)


def update_readme(readme: str, block: str) -> bool:
    if not os.path.exists(readme):
        return False
    text = open(readme, "r", encoding="utf-8").read()
    if BEGIN not in text or END not in text:
        return False
    head, rest = text.split(BEGIN, 1)
    _, tail = rest.split(END, 1)
    new = head + BEGIN + "\n" + block + "\n" + END + tail
    if new == text:
        return True
    open(readme, "w", encoding="utf-8").write(new)
    return True


def main(argv: list[str] | None = None) -> int:
    ap = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    ap.add_argument("--symbols", default="config/symbols.txt")
    ap.add_argument("--src", default="src")
    ap.add_argument("--readme", default="README.md")
    ap.add_argument("--update-readme", action="store_true")
    ap.add_argument("--json", action="store_true")
    args = ap.parse_args(argv)

    data = compute(args.symbols, args.src)
    if args.json:
        print(json.dumps({k: v for k, v in data.items() if k != "missing"}, indent=2))
    else:
        print("functions : %d/%d (%.1f%%)"
              % (data["functions_matched"], data["functions_total"],
                 data["pct_functions"]))
        print("bytes     : %d/%d (%.1f%%)"
              % (data["bytes_matched"], data["bytes_total"], data["pct_bytes"]))
        print("drafted   : %d" % data["functions_drafted"])
        print("nonmatch  : %d" % data["functions_nonmatching"])
        if data["unknown_annotations"]:
            print("warning   : %d @func addresses not in symbols.txt"
                  % len(data["unknown_annotations"]))
        print()
        print(render(data))

    if args.update_readme:
        if update_readme(args.readme, render(data)):
            print("\nREADME.md updated." if not args.json else "", file=sys.stderr)
        else:
            print("warning: coverage markers not found in %s" % args.readme,
                  file=sys.stderr)
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
