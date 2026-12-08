#!/usr/bin/env python3
"""Calibrate the compiler fingerprint against compilers we can actually run.

Compiles a corpus of the project's own C files with each available SH-2
compiler and measures the same code-shape signals ``tools/fingerprint.py``
extracts from the retail binary. The result is an empirical baseline instead
of an anecdote: if the retail binary looks like the corpus built by compiler
X, it was probably built by X.

Usage
  tools/calibrate.py                    # all available compilers
  tools/calibrate.py --compilers gcc    # one of: gcc, cygnus
  tools/calibrate.py --json
"""

from __future__ import annotations

import argparse
import collections
import glob
import json
import os
import subprocess
import sys
import tempfile

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.dirname(HERE)
sys.path.insert(0, HERE)

import fingerprint  # noqa: E402
import verify_func as V  # noqa: E402

BASE = 0x06004000

# A corpus wide enough to show register allocation and scheduling habits:
# stores, loads, loops, calls and branches.
CORPUS = """
typedef unsigned char u8; typedef unsigned short u16; typedef unsigned long u32;
typedef signed char s8; typedef signed short s16; typedef signed long s32;

extern void callee(u32);
extern u32  getter(void);
extern u8   table[];

void c_store_zero(u32 *p) { *p = 0; }
void c_store_byte(u8 *p, u8 v) { p[3] = v; }
u32  c_load(u32 *p) { return *p; }
void c_clear_global(void) { *(u8 *)0x06083F69 = 0; }
u32  c_add(u32 a, u32 b) { return a + b; }
u32  c_mul(u32 a, u32 b) { return a * b; }
u32  c_shift(s32 a) { return a << 4; }
s32  c_sign(s8 v) { return v; }
void c_call(u32 a) { callee(a); }
u32  c_index(u32 i) { return table[i]; }
u32  c_index4(u32 i) { return ((u32 *)table)[i]; }
int  c_cmp(u32 a, u32 b) { return a == b; }
int  c_lt(u32 a, u32 b) { return a < b; }
u32  c_loop(u32 n) { u32 s = 0; while (n--) s += n; return s; }
void c_copy(u32 *d, u32 *s, u32 n) { while (n--) *d++ = *s++; }
u32  c_nested(u32 a, u32 b) { if (a) { if (b) return 1; return 2; } return 3; }
void c_two_calls(u32 a) { callee(a); callee(a + 1); }
u32  c_struct(u32 *p) { return *p + p[1]; }
void c_byte_loop(u8 *p, u32 n) { while (n--) *p++ = 0; }
u32  c_call_ret(void) { return getter() + 1; }
"""


def build(compiler: str, outdir: str) -> str:
    """Compile CORPUS with ``compiler`` and return the object path."""
    src = os.path.join(outdir, "corpus.c")
    with open(src, "w") as f:
        f.write(CORPUS)
    obj = os.path.join(outdir, "corpus.o")
    ok, obj, err = V.compile_file(src, outdir, compiler)
    if not ok:
        raise SystemExit("%s failed:\n%s" % (compiler, err))
    return obj


def analyse_object(obj: str) -> dict:
    """Run the fingerprint metrics over one object file."""
    text = V.section_bytes(obj)
    symbols = V.function_symbols(obj)
    funcs = []
    for name, (off, size) in symbols.items():
        if size == 0:
            # cygnus objects carry no .size; bound by the next symbol
            nxt = min((o for o in (s[0] for s in symbols.values()) if o > off),
                      default=len(text))
            size = nxt - off
        funcs.append((BASE + off, name, size))
    return fingerprint.analyse(text, funcs, len(funcs))


def main(argv: list[str] | None = None) -> int:
    ap = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    ap.add_argument("--compilers", default="gcc,cygnus")
    ap.add_argument("--json", action="store_true")
    args = ap.parse_args(argv)

    wanted = [c.strip() for c in args.compilers.split(",") if c.strip()]
    results = {}
    with tempfile.TemporaryDirectory() as tmp:
        for compiler in wanted:
            if compiler == "cygnus" and not V.cc1_available():
                print("skip cygnus: tools/cc1/setup.sh not run", file=sys.stderr)
                continue
            print("building corpus with %s ..." % compiler, flush=True)
            obj = build(compiler, tmp)
            stats = analyse_object(obj)
            kind, reasons = fingerprint.verdict(stats)
            stats["verdict"] = kind
            stats["reasons"] = reasons
            results[compiler] = stats

    if args.json:
        print(json.dumps(results, indent=2))
        return 0

    print()
    print("%-8s %-22s %-8s %-9s %-8s %s" % (
        "compiler", "first scratch", "rts fill", "shared", "framep", "verdict"))
    for name, s in results.items():
        fs = s["first_scratch"]
        tot = max(1, sum(fs.values()))
        top = ", ".join("%s %d%%" % (r, round(100 * n / tot))
                        for r, n in sorted(fs.items(), key=lambda kv: -kv[1])[:2])
        print("%-8s %-22s %-8.0f%% %-9.0f%% %-8d %s" % (
            name, top, s["delay_slot_fill_pct"], s["shared_pool_pct"],
            s["framepointer_prologues"], s["verdict"]))
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
