#!/usr/bin/env python3
"""Static SH-2 -> C recompiler for the FireHearth recomp (phase 3).

Reads the boot program (disc file `0`) from the user's own disc image, finds code by
recursive descent from seed addresses, splits it into basic blocks and writes C: one
function per block, each instruction a call with constant opcode and PC into the shared
instruction semantics (src/machine/sh2_ops.h). The output is generated into the build
directory and never committed: it is derived from the game.

Seeds:
  * function entries from the decomp's config/symbols.txt ("0xADDR f NAME 0xSIZE")
  * block entries observed while running the interpreter (fhrun --profile), one hex
    address per line (recomp/data/native_seeds_usa.txt)

Usage:
  sh2recomp.py --disc game.cue --symbols ../config/symbols.txt --seeds seeds.txt \
               --out build/gen --files 32
"""
import argparse
import os
import struct
import sys
import zlib

# ------------------------------------------------------------------ disc


def open_disc(path):
    """Return a function reading 2048-byte user data of a sector (LBA)."""
    if path.lower().endswith('.cue'):
        base = os.path.dirname(path)
        binfile, mode = None, 2352
        with open(path, 'r', errors='replace') as f:
            for line in f:
                t = line.strip()
                if t.upper().startswith('FILE') and binfile is None:
                    q = t.split('"')
                    binfile = os.path.join(base, q[1] if len(q) > 2 else t.split()[1])
                elif t.upper().startswith('TRACK') and 'MODE1/2048' in t.upper():
                    mode = 2048
                if binfile and t.upper().startswith('TRACK'):
                    break
        fh = open(binfile, 'rb')
    else:
        fh, mode = open(path, 'rb'), 2048
    hdr = 16 if mode == 2352 else 0

    def read(lba, n=1):
        out = bytearray()
        for i in range(n):
            fh.seek((lba + i) * mode + hdr)
            out += fh.read(2048)
        return bytes(out)
    return read


def boot_program(read):
    ip = read(0, 2)
    first_read = struct.unpack('>I', ip[0xF0:0xF4])[0]
    pvd = read(16)
    root_lba = struct.unpack('<I', pvd[156 + 2:156 + 6])[0]
    root_len = struct.unpack('<I', pvd[156 + 10:156 + 14])[0]
    data = read(root_lba, (root_len + 2047) // 2048)
    entries = []
    for s in range(0, len(data), 2048):
        i = s
        while i < s + 2048 and data[i]:
            ln = data[i]
            lba = struct.unpack('<I', data[i + 2:i + 6])[0]
            size = struct.unpack('<I', data[i + 10:i + 14])[0]
            flags = data[i + 25]
            name = data[i + 33:i + 33 + data[i + 32]]
            if name not in (b'\0', b'\1') and not flags & 2:
                entries.append((name.split(b';')[0].decode('ascii', 'replace'), lba, size))
            i += ln
    # the BIOS boots the first file of the root directory
    name, lba, size = entries[0]
    return name, first_read, read(lba, (size + 2047) // 2048)[:size]

# ------------------------------------------------------------------ decoder

NORMAL, INVALID, BRANCH, END_AFTER = range(4)


def classify(op):
    """(kind, has_delay_slot, static_target_or_None, falls_through)"""
    n = (op >> 8) & 0xF
    lo = op & 0xFF
    top = op >> 12
    if top == 0x0:
        low = op & 0xF
        m = (op >> 4) & 0xF
        if low == 0x2: return (NORMAL, 0, None, 1) if m <= 2 else (INVALID, 0, None, 0)
        if low == 0x3:
            if m == 0: return (BRANCH, 1, None, 1)     # bsrf: returns here
            if m == 2: return (BRANCH, 1, None, 0)     # braf
            return (INVALID, 0, None, 0)
        if low in (4, 5, 6, 7, 0xC, 0xD, 0xE, 0xF): return (NORMAL, 0, None, 1)
        if low == 0x8: return (NORMAL, 0, None, 1) if (op & 0xFF0F) == 0x0008 and m <= 2 and n == 0 else (INVALID, 0, None, 0)
        if low == 0x9:
            if op in (0x0009, 0x0019): return (NORMAL, 0, None, 1)
            if m == 2: return (NORMAL, 0, None, 1)    # movt
            return (INVALID, 0, None, 0)
        if low == 0xA: return (NORMAL, 0, None, 1) if m <= 2 else (INVALID, 0, None, 0)
        if low == 0xB:
            if op == 0x000B: return (BRANCH, 1, None, 0)   # rts
            if op == 0x001B: return (BRANCH, 0, None, 1)   # sleep: resumes after it
            if op == 0x002B: return (BRANCH, 1, None, 0)   # rte
            return (INVALID, 0, None, 0)
        return (INVALID, 0, None, 0)
    if top == 0x1: return (NORMAL, 0, None, 1)
    if top == 0x2: return (INVALID, 0, None, 0) if (op & 0xF) == 3 else (NORMAL, 0, None, 1)
    if top == 0x3: return (INVALID, 0, None, 0) if (op & 0xF) in (1, 9) else (NORMAL, 0, None, 1)
    if top == 0x4:
        if (op & 0xF) == 0xF: return (NORMAL, 0, None, 1)    # mac.w
        valid = {0x00, 0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x08, 0x09, 0x0A,
                 0x10, 0x11, 0x12, 0x13, 0x15, 0x16, 0x18, 0x19, 0x1A, 0x1B,
                 0x20, 0x21, 0x22, 0x23, 0x24, 0x25, 0x26, 0x28, 0x29, 0x2A,
                 0x17, 0x27, 0x1E, 0x2E}
        if lo == 0x0B: return (BRANCH, 1, None, 1)      # jsr
        if lo == 0x2B: return (BRANCH, 1, None, 0)      # jmp
        if lo in (0x07, 0x0E): return (END_AFTER, 0, None, 1)  # ldc(.l) to SR: unmask point
        return (NORMAL, 0, None, 1) if lo in valid else (INVALID, 0, None, 0)
    if top in (0x5, 0x6, 0x7, 0x9, 0xD, 0xE): return (NORMAL, 0, None, 1)
    if top == 0x8:
        if n in (0, 1, 4, 5, 8): return (NORMAL, 0, None, 1)
        if n in (9, 0xB, 0xD, 0xF):
            d = lo - 256 if lo & 0x80 else lo
            return (BRANCH, 1 if n in (0xD, 0xF) else 0, ('pc4', d * 2), 1)
        return (INVALID, 0, None, 0)
    if top in (0xA, 0xB):
        d = op & 0xFFF
        if d & 0x800: d -= 0x1000
        return (BRANCH, 1, ('pc4', d * 2), 1 if top == 0xB else 0)
    if top == 0xC:
        if n == 3: return (BRANCH, 0, None, 1)          # trapa: the handler returns after it
        return (NORMAL, 0, None, 1)
    return (INVALID, 0, None, 0)                        # 0xF: undefined on SH-2 (HLE traps)


def is_branch_op(op):
    k = classify(op)[0]
    return k == BRANCH

# ------------------------------------------------------------------ analysis


def analyse(image, base, seeds):
    size = len(image)

    def op_at(a):
        o = a - base
        return struct.unpack('>H', image[o:o + 2])[0]

    def inside(a):
        return base <= a < base + size - 1 and not a & 1

    # mov.l @(disp,PC) literals that point into the program are likely call/jump targets
    # (jsr @Rn after loading the address). A wrong guess costs nothing: a block only runs
    # when execution actually arrives at its address.
    extra = set()
    for o in range(0, size - 1, 2):
        op = struct.unpack('>H', image[o:o + 2])[0]
        if op >> 12 == 0xD:
            lit = ((base + o + 4) & ~3) + (op & 0xFF) * 4 - base
            if 0 <= lit < size - 3:
                v = struct.unpack('>I', image[lit:lit + 4])[0]
                if inside(v):
                    extra.add(v)
    seeds = set(seeds) | extra

    leaders = set()
    insn = {}           # addr -> (op, kind, slot, target, falls)
    work = [a for a in seeds if inside(a)]
    leaders.update(work)
    seen = set()
    while work:
        a = work.pop()
        while inside(a) and a not in seen:
            seen.add(a)
            op = op_at(a)
            kind, slot, tgt, falls = classify(op)
            if kind == INVALID:
                break
            if kind == BRANCH and slot:
                if not inside(a + 2) or is_branch_op(op_at(a + 2)) or classify(op_at(a + 2))[0] == INVALID:
                    break                               # illegal slot: leave it to the interpreter
            insn[a] = (op, kind, slot, tgt, falls)
            if kind == BRANCH:
                if tgt:
                    t = a + 4 + tgt[1]
                    if inside(t):
                        leaders.add(t)
                        work.append(t)
                nxt = a + (4 if slot else 2)
                if falls and inside(nxt):
                    leaders.add(nxt)
                    work.append(nxt)
                break
            if kind == END_AFTER:
                if inside(a + 2):
                    leaders.add(a + 2)
                    work.append(a + 2)
                break
            a += 2

    blocks = []
    for start in sorted(leaders):
        if start not in insn:
            continue
        ops, a = [], start
        while a in insn:
            op, kind, slot, tgt, falls = insn[a]
            ops.append((a, op))
            if kind == BRANCH:
                end = a + (4 if slot else 2)
                break
            if kind == END_AFTER or len(ops) >= 256:
                end = a + 2
                break
            a += 2
            end = a
            if a in leaders:
                break
        blocks.append((start, end - start, ops))
    return blocks

# ------------------------------------------------------------------ output


def emit(blocks, out_dir, files, base, image):
    os.makedirs(out_dir, exist_ok=True)
    per = (len(blocks) + files - 1) // files
    head = ('/* Generated by tools/sh2recomp.py from the user\'s disc. Do not edit, do not commit. */\n'
            '#include "sh2_ops.h"\n#define X(op, pc) sh2_exec_body(c, (op), (pc), 0)\n\n')
    names = []
    for fi in range(files):
        chunk = blocks[fi * per:(fi + 1) * per]
        path = os.path.join(out_dir, 'native_%02d.c' % fi)
        lines = [head]
        for start, ln, ops in chunk:
            lines.append('void fhn_%08x(sh2_t *c)\n{\n' % start)
            for a, op in ops:
                lines.append('    X(0x%04x, 0x%08xu);\n' % (op, a))
            lines.append('}\n\n')
        new = ''.join(lines)
        if not os.path.exists(path) or open(path).read() != new:
            with open(path, 'w') as f:
                f.write(new)
        names.append(path)
    tab = ['/* Generated by tools/sh2recomp.py from the user\'s disc. Do not edit, do not commit. */\n',
           '#include "native.h"\n\n']
    for start, ln, ops in blocks:
        tab.append('void fhn_%08x(sh2_t *c);\n' % start)
    tab.append('\nconst fh_native_block_t fh_native_blocks[] = {\n')
    for start, ln, ops in blocks:
        tab.append('    {0x%08xu, %d, %d, fhn_%08x},\n' % (start, ln, len(ops), start))
    tab.append('};\n')
    tab.append('const int fh_native_block_count = %d;\n' % len(blocks))
    tab.append('const uint32_t fh_native_image_addr = 0x%08xu, fh_native_image_size = %du, '
               'fh_native_image_crc = 0x%08xu;\n' % (base, len(image), zlib.crc32(image) & 0xFFFFFFFF))
    path = os.path.join(out_dir, 'native_table.c')
    new = ''.join(tab)
    if not os.path.exists(path) or open(path).read() != new:
        with open(path, 'w') as f:
            f.write(new)
    return names + [path]


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument('--disc', required=True)
    ap.add_argument('--symbols', action='append', default=[])
    ap.add_argument('--seeds', action='append', default=[])
    ap.add_argument('--out', required=True)
    ap.add_argument('--files', type=int, default=32)
    a = ap.parse_args()

    name, base, image = boot_program(open_disc(a.disc))
    seeds = set()
    for p in a.symbols:
        if not os.path.exists(p):
            continue
        for line in open(p):
            t = line.split()
            if len(t) >= 2 and t[1] == 'f' and t[0].startswith('0x'):
                seeds.add(int(t[0], 16))
    for p in a.seeds:
        if not os.path.exists(p):
            continue
        for line in open(p):
            t = line.split('#')[0].strip()
            if t:
                seeds.add(int(t, 16))
    blocks = analyse(image, base, seeds)
    emit(blocks, a.out, a.files, base, image)
    n = sum(len(b[2]) for b in blocks)
    print('sh2recomp: %s at %08x, %d bytes: %d seeds, %d blocks, %d instructions'
          % (name, base, len(image), len(seeds), len(blocks), n))


if __name__ == '__main__':
    sys.exit(main())
