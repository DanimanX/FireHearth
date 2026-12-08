#!/usr/bin/env python3
"""Sega Saturn disc-image helpers.

Pure-Python ISO9660 reader for cue/bin and iso images, tuned for Saturn
discs (MODE1/2048, MODE1/2352, MODE2/2352). No external dependencies.

The tool only reads the user's own dump; it never downloads anything.
"""

from __future__ import annotations

import hashlib
import os
import re
import struct

SECTOR = 2048
SATURN_MAGIC = b"SEGA SEGASATURN"
MAX_DIR_DEPTH = 8
MAX_DIR_ENTRIES = 20000


class DiscError(Exception):
    """Raised when the image geometry or ISO9660 structures are invalid."""


# ---------------------------------------------------------------------------
# Hashing
# ---------------------------------------------------------------------------

def sha256_file(path: str, chunk: int = 1 << 20) -> str:
    h = hashlib.sha256()
    with open(path, "rb") as f:
        while True:
            block = f.read(chunk)
            if not block:
                break
            h.update(block)
    return h.hexdigest()


# ---------------------------------------------------------------------------
# Cue sheets and sector geometry
# ---------------------------------------------------------------------------

_CUE_FILE = re.compile(r'^\s*FILE\s+"?([^"]+)"?\s+(\S+)\s*$', re.I)
_CUE_TRACK = re.compile(r'^\s*TRACK\s+(\d+)\s+(\S+)\s*$', re.I)


def cue_data_track(cue_path: str) -> tuple[str, str]:
    """Return (bin_path, mode) for the first data track of a .cue sheet."""
    base = os.path.dirname(os.path.abspath(cue_path))
    current_file = None
    with open(cue_path, "r", encoding="utf-8", errors="replace") as f:
        for line in f:
            m = _CUE_FILE.match(line)
            if m:
                current_file = os.path.join(base, m.group(1))
                continue
            m = _CUE_TRACK.match(line)
            if m and current_file:
                mode = m.group(2).upper()
                if mode.startswith("AUDIO"):
                    continue
                return current_file, mode
    raise DiscError("no data track found in %s" % cue_path)


def geometry_for_mode(mode: str) -> tuple[int, int]:
    """Return (raw_sector_size, user_data_offset) for an ISO track mode."""
    mode = mode.upper()
    if mode in ("MODE1/2048", "MODE2/2048"):
        return 2048, 0
    if mode == "MODE1/2352":
        return 2352, 16
    if mode == "MODE2/2352":
        return 2352, 24
    if mode.startswith("AUDIO"):
        raise DiscError("audio track is not a data track")
    raise DiscError("unsupported track mode: %s" % mode)


class Track:
    """A single data track exposed as 2048-byte logical sectors."""

    def __init__(self, path: str, raw_size: int, data_offset: int):
        self.path = path
        self.raw_size = raw_size
        self.data_offset = data_offset
        self.file_size = os.path.getsize(path)
        if self.file_size % raw_size != 0:
            raise DiscError(
                "%s: size %d is not a multiple of %d-byte sectors"
                % (path, self.file_size, raw_size)
            )
        self.sector_count = self.file_size // raw_size
        self._fh = open(path, "rb")

    def read_sector(self, lba: int) -> bytes:
        if lba < 0 or lba >= self.sector_count:
            raise DiscError("sector %d out of range (0..%d)" % (lba, self.sector_count - 1))
        self._fh.seek(lba * self.raw_size + self.data_offset)
        data = self._fh.read(SECTOR)
        if len(data) != SECTOR:
            raise DiscError("short read at sector %d" % lba)
        return data

    def close(self) -> None:
        self._fh.close()

    def __enter__(self) -> "Track":
        return self

    def __exit__(self, *exc) -> None:
        self.close()


def _pvd_ok(track: Track) -> bool:
    try:
        sector = track.read_sector(16)
    except DiscError:
        return False
    return sector[1:6] == b"CD001" and sector[0] == 1


def sniff_geometry(path: str) -> tuple[int, int, str]:
    """Guess geometry for a bare .bin/.iso and validate it against the PVD."""
    candidates = [
        (2048, 0, "MODE1/2048"),
        (2352, 16, "MODE1/2352"),
        (2352, 24, "MODE2/2352"),
    ]
    size = os.path.getsize(path)
    valid = []
    for raw, off, name in candidates:
        if size % raw != 0:
            continue
        try:
            with Track(path, raw, off) as t:
                if _pvd_ok(t):
                    valid.append((raw, off, name))
        except DiscError:
            continue
    if not valid:
        raise DiscError("no ISO9660 PVD found in %s" % path)
    if len(valid) > 1:
        # Prefer the explicitly aligned 2048-byte image when several match.
        valid.sort(key=lambda v: v[0])
    return valid[0]


# ---------------------------------------------------------------------------
# ISO9660
# ---------------------------------------------------------------------------

def _both16(buf: bytes, off: int) -> int:
    le = struct.unpack_from("<H", buf, off)[0]
    be = struct.unpack_from(">H", buf, off + 2)[0]
    if le != be:
        raise DiscError("bad both-endian 16-bit field at 0x%x" % off)
    return le


def _both32(buf: bytes, off: int) -> int:
    le = struct.unpack_from("<I", buf, off)[0]
    be = struct.unpack_from(">I", buf, off + 4)[0]
    if le != be:
        raise DiscError("bad both-endian 32-bit field at 0x%x" % off)
    return le


def _record(buf: bytes, off: int) -> dict:
    length = buf[off]
    if length < 34 or off + length > len(buf):
        raise DiscError("corrupt directory record at 0x%x" % off)
    name_len = buf[off + 32]
    raw_name = buf[off + 33: off + 33 + name_len]
    if raw_name == b"\x00":
        name = "."
    elif raw_name == b"\x01":
        name = ".."
    else:
        name = raw_name.decode("latin-1")
    return {
        "length": length,
        "extent": _both32(buf, off + 2),
        "size": _both32(buf, off + 10),
        "flags": buf[off + 25],
        "name": name,
    }


def iso_name(name: str) -> str:
    """Normalise an ISO9660 identifier: drop ';1' and a trailing '.'."""
    if ";" in name:
        name = name.split(";", 1)[0]
    if name.endswith("."):
        name = name[:-1]
    return name.upper()


class Iso9660:
    def __init__(self, track: Track):
        self.track = track
        pvd = track.read_sector(16)
        if pvd[1:6] != b"CD001" or pvd[0] != 1:
            raise DiscError("sector 16 is not a primary volume descriptor")
        self.volume_id = pvd[40:72].decode("latin-1").strip()
        self.root = _record(pvd, 156)

    def read_extent(self, extent: int, size: int) -> bytes:
        if size == 0:
            return b""
        sectors = (size + SECTOR - 1) // SECTOR
        chunks = [self.track.read_sector(extent + i) for i in range(sectors)]
        return b"".join(chunks)[:size]

    def iter_entries(self, rec: dict | None = None, prefix: str = "", depth: int = 0,
                     seen: set | None = None):
        """Yield (path, record) for every file/dir under ``rec``."""
        if depth > MAX_DIR_DEPTH:
            return
        if rec is None:
            rec = self.root
        if seen is None:
            seen = set()
        key = (rec["extent"], rec["size"])
        if key in seen:
            return
        seen.add(key)

        data = self.read_extent(rec["extent"], rec["size"])
        pos = 0
        count = 0
        while pos < len(data):
            length = data[pos]
            if length == 0:
                # Records never straddle a sector boundary; skip the padding.
                pos = (pos // SECTOR + 1) * SECTOR
                continue
            if pos + length > len(data):
                break
            entry = _record(data, pos)
            pos += length
            count += 1
            if count > MAX_DIR_ENTRIES:
                raise DiscError("directory too large (possible loop)")
            name = entry["name"]
            if name in (".", ".."):
                continue
            path = prefix + iso_name(name)
            yield path, entry
            if entry["flags"] & 0x02:
                yield from self.iter_entries(entry, path + "/", depth + 1, seen)

    def list_files(self) -> list[tuple[str, dict]]:
        return [(p, r) for p, r in self.iter_entries() if not (r["flags"] & 0x02)]

    def find_file(self, wanted: str) -> tuple[str, dict] | None:
        wanted = wanted.upper()
        for path, rec in self.list_files():
            if iso_name(path.split("/")[-1]) == wanted:
                return path, rec
        return None


# ---------------------------------------------------------------------------
# IP.BIN header
# ---------------------------------------------------------------------------

IPBIN_FIELDS = [
    (0x10, 16, "maker_id"),
    (0x20, 10, "product_number"),
    (0x2A, 6, "version"),
    (0x30, 8, "release_date"),
    (0x38, 8, "device_info"),
    (0x40, 10, "area_codes"),
    (0x4A, 6, "peripherals"),
    (0x50, 112, "title"),
]


def parse_ipbin(data: bytes) -> dict:
    """Parse the standard Saturn IP header. Only the magic at 0x00 is
    treated as verified; the remaining offsets are the documented layout."""
    # The magic occupies 15 bytes and is space-padded to 16 in real dumps,
    # so compare the prefix and keep the padded field for display.
    info = {
        "size": len(data),
        "magic_ok": data[:len(SATURN_MAGIC)] == SATURN_MAGIC,
        "magic": data[:16].decode("latin-1", "replace"),
    }
    for off, length, key in IPBIN_FIELDS:
        raw = data[off:off + length]
        text = raw.split(b"\x00", 1)[0].decode("latin-1", "replace").strip()
        info[key] = text
        info[key + "_offset"] = off
    return info


def format_ipbin(info: dict) -> str:
    lines = [
        "IP.BIN header:",
        "  magic        : %r  (%s)" % (info["magic"], "OK" if info["magic_ok"] else "MISSING"),
        "  maker id     : %r" % info.get("maker_id", ""),
        "  product      : %r" % info.get("product_number", ""),
        "  version      : %r" % info.get("version", ""),
        "  release date : %r" % info.get("release_date", ""),
        "  device info  : %r" % info.get("device_info", ""),
        "  area codes   : %r" % info.get("area_codes", ""),
        "  peripherals  : %r" % info.get("peripherals", ""),
        "  title        : %r" % info.get("title", ""),
    ]
    return "\n".join(lines)


# ---------------------------------------------------------------------------
# High-level open
# ---------------------------------------------------------------------------

def open_disc(path: str) -> tuple[Track, str]:
    """Open a .cue/.iso/.bin image and return (track, mode_name)."""
    lowered = path.lower()
    if lowered.endswith(".chd"):
        raise DiscError(
            "CHD is not readable here; convert it to cue/bin with "
            "`chdman extractcd -i game.chd -o game.cue` and retry"
        )
    if lowered.endswith(".cue"):
        bin_path, mode = cue_data_track(path)
        if not os.path.exists(bin_path):
            raise DiscError("cue references missing file: %s" % bin_path)
        raw, off = geometry_for_mode(mode)
        return Track(bin_path, raw, off), mode
    if lowered.endswith(".iso") or lowered.endswith(".bin"):
        raw, off, mode = sniff_geometry(path)
        return Track(path, raw, off), mode
    raise DiscError("unsupported image type: %s (use .cue, .iso or .bin)" % path)
