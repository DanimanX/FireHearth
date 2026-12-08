#!/usr/bin/env python3
"""Synthetic Saturn disc fixtures for the tooling tests.

Builds a minimal ISO9660 image (IP.BIN + 1ST_READ.BIN with a few real SH-2
instructions) and wraps it as MODE1/2352, MODE1/2048 or MODE2/2352, either
raw (.iso/.bin) or with a .cue sheet. No game data is involved.
"""

from __future__ import annotations

import os
import struct

SECTOR = 2048
SYNC = b"\x00" + b"\xff" * 10 + b"\x00"

# A tiny but genuine SH-2 routine (16-bit opcodes, big-endian):
#   nop ; mov #0,r0 ; mov.l @(6,pc),r0 ; sts.l pr,@-r15 ; rts ; nop (delay)
#   .word 0,0 ... ; .long 0x06004010 at offset 0x20
# The literal target is ((0x06004004 + 4) & ~3) + 6*4 = 0x06004020.
SH2_PROGRAM = bytes.fromhex(
    "0009"      # nop
    "e000"      # mov #0,r0
    "d006"      # mov.l @(6,pc),r0   -> 0x06004020
    "4f22"      # sts.l pr,@-r15
    "000b"      # rts
    "0009"      # nop (delay slot)
) + bytes(0x20 - 12) + bytes.fromhex("06004010")

IP_BIN = bytearray(0x8000)
IP_BIN[0:16] = b"SEGA SEGASATURN "
IP_BIN[0x10:0x20] = b"SEGA ENTERPRISES".ljust(16, b"\x00")[:16]
IP_BIN[0x20:0x2A] = b"T-9501G   "
IP_BIN[0x2A:0x30] = b"V1.000"
IP_BIN[0x30:0x38] = b"19950825"
IP_BIN[0x38:0x40] = b"J       "
IP_BIN[0x40:0x4A] = b"J       ".ljust(10, b" ")
title = b"MAGIC KNIGHT RAYEARTH"
IP_BIN[0x50:0x50 + len(title)] = title


def _both16(value: int) -> bytes:
    return struct.pack("<H", value) + struct.pack(">H", value)


def _both32(value: int) -> bytes:
    return struct.pack("<I", value) + struct.pack(">I", value)


def _dir_record(name: bytes, extent: int, size: int, flags: int) -> bytes:
    rec = bytearray()
    rec += b"\x22"                       # length, patched below
    rec += b"\x00"                       # extended attribute length
    rec += _both32(extent)
    rec += _both32(size)
    rec += bytes(7)                      # recording date
    rec += bytes([flags])
    rec += b"\x00\x00"                   # file unit size, interleave gap
    rec += _both16(1)                    # volume sequence number
    rec += bytes([len(name)]) + name
    if len(name) % 2 == 0:
        rec += b"\x00"                   # pad to even length
    rec[0] = len(rec)
    return bytes(rec)


def build_iso(files: dict[str, bytes], volume_id: str = "MKR_TEST") -> bytes:
    """Build a flat ISO9660 image. Files land after the directory sector."""
    root_lba = 18
    data_lba = 19
    placements = {}
    cursor = data_lba
    for name, data in files.items():
        placements[name] = (cursor, len(data))
        cursor += max(1, (len(data) + SECTOR - 1) // SECTOR)
    total_sectors = cursor + 1

    image = bytearray(total_sectors * SECTOR)
    image[0:len(IP_BIN)] = IP_BIN

    pvd = bytearray(SECTOR)
    pvd[0] = 1
    pvd[1:6] = b"CD001"
    pvd[6] = 1
    pvd[8:40] = b"FIREHEARTH TEST".ljust(32)
    pvd[40:72] = volume_id.encode("ascii").ljust(32)
    pvd[80:88] = _both32(total_sectors)
    pvd[120:124] = _both16(1)
    pvd[124:128] = _both16(1)
    pvd[128:132] = _both16(SECTOR)
    root = _dir_record(b"\x00", root_lba, SECTOR, 0x02)
    pvd[156:156 + len(root)] = root
    image[16 * SECTOR:17 * SECTOR] = pvd

    term = bytearray(SECTOR)
    term[0] = 0xFF
    term[1:6] = b"CD001"
    term[6] = 1
    image[17 * SECTOR:18 * SECTOR] = term

    dirdata = bytearray(SECTOR)
    pos = 0
    entries = [(b"\x00", root_lba, SECTOR, 0x02),
               (b"\x01", root_lba, SECTOR, 0x02)]
    for name, data in files.items():
        extent, size = placements[name]
        entries.append((name.upper().encode("ascii"), extent, size, 0x00))
    for name, extent, size, flags in entries:
        rec = _dir_record(name, extent, size, flags)
        if pos + len(rec) > SECTOR:
            raise ValueError("directory does not fit one sector")
        dirdata[pos:pos + len(rec)] = rec
        pos += len(rec)
    image[root_lba * SECTOR:(root_lba + 1) * SECTOR] = dirdata

    for name, data in files.items():
        extent, _ = placements[name]
        image[extent * SECTOR:extent * SECTOR + len(data)] = data

    return bytes(image)


def _bcd(value: int) -> int:
    return ((value // 10) << 4) | (value % 10)


def wrap_2352(iso: bytes, mode: int = 1) -> bytes:
    """Wrap 2048-byte sectors into 2352-byte raw sectors (mode 1 or 2)."""
    header = 16 if mode == 1 else 24
    out = bytearray()
    for lba in range(len(iso) // SECTOR):
        msf = lba + 150
        hdr = SYNC + bytes([_bcd(msf // 4500), _bcd((msf // 75) % 60), _bcd(msf % 75)])
        hdr += bytes([mode])
        if mode == 2:
            hdr += b"\x00\x00\x08\x00"     # subheader: form 1, data
        sector = bytearray(2352)
        sector[0:len(hdr)] = hdr
        chunk = iso[lba * SECTOR:(lba + 1) * SECTOR]
        sector[header:header + len(chunk)] = chunk
        out += sector
    return bytes(out)


def write_fixture(directory: str, kind: str = "mode1_2352",
                  with_cue: bool = True, volume_id: str = "MKR_TEST") -> dict:
    """Write a fixture image and return its paths.

    kind: 'mode1_2352' | 'mode1_2048' | 'mode2_2352'
    """
    os.makedirs(directory, exist_ok=True)
    iso = build_iso({"IP.BIN": bytes(IP_BIN), "1ST_READ.BIN": SH2_PROGRAM},
                    volume_id=volume_id)
    result = {"dir": directory, "kind": kind}
    if kind == "mode1_2048":
        path = os.path.join(directory, "game.iso")
        with open(path, "wb") as f:
            f.write(iso)
        result.update(disc=path, mode="MODE1/2048", bin=None)
        return result

    mode = 2 if kind == "mode2_2352" else 1
    path = os.path.join(directory, "game.bin")
    with open(path, "wb") as f:
        f.write(wrap_2352(iso, mode))
    result.update(bin=path, mode="MODE%d/2352" % mode)
    if with_cue:
        cue = os.path.join(directory, "game.cue")
        with open(cue, "w") as f:
            f.write('FILE "game.bin" BINARY\n')
            f.write('  TRACK 01 %s\n' % result["mode"])
            f.write("    INDEX 01 00:00:00\n")
        result["disc"] = cue
    else:
        result["disc"] = path
    return result
