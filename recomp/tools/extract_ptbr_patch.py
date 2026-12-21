#!/usr/bin/env python3
"""Extract a compact span-delta Portuguese (PT-BR) translation patch (.fhp)
from a USA disc and the Time Sakura Brasil PT-BR translated disc.

Only the differing byte spans of text/script/font files (boot binary '0',
all .MSG dialogue/event files, and UI text .BIN files) are stored — no
original Sega/Working Designs audio, video, or graphics are included.

Binary format ("FHLP" v1, little-endian):
  Header:
    4s  magic       = b"FHLP"
    u32 version     = 1
    u32 file_count
  Repeated file_count times:
    u16 path_len
    u8[path_len]    uppercase ISO path (e.g. "0", "WINMSG.BIN", "STAGE01/ST010.MSG")
    u32 new_size    patched file size in bytes
    u32 span_count
    Repeated span_count times:
      u32 offset    byte offset in file
      u32 length    byte length of replacement data
      u8[length]    patched bytes
"""
import argparse
import os
import struct
import sys

SCRIPT_DIR = os.path.dirname(os.path.abspath(__file__))
REPO_ROOT = os.path.abspath(os.path.join(SCRIPT_DIR, "..", ".."))
sys.path.insert(0, os.path.join(REPO_ROOT, "tools"))
import saturn_disc  # noqa: E402

TEXT_BIN_FILES = {
    "0",
    "WINMSG.BIN",
    "HINTMES.BIN",
    "ITEMMES.BIN",
    "CLEFMES.BIN",
    "2NDWIN.BIN",
    "TOPWIN.BIN",
}


def compute_spans(b_orig: bytes, b_new: bytes, merge_gap: int = 8):
    spans = []
    n = min(len(b_orig), len(b_new))
    i = 0
    while i < n:
        if b_orig[i] != b_new[i]:
            s = i
            while i < n and b_orig[i] != b_new[i]:
                i += 1
            if spans and s - spans[-1][1] <= merge_gap:
                spans[-1] = (spans[-1][0], i)
            else:
                spans.append((s, i))
        else:
            i += 1
    if len(b_new) > n:
        if spans and n - spans[-1][1] <= merge_gap:
            spans[-1] = (spans[-1][0], len(b_new))
        else:
            spans.append((n, len(b_new)))
    return spans


def main():
    ap = argparse.ArgumentParser(description=__doc__)
    ap.add_argument("usa_cue", help="Path to Magic Knight Rayearth (USA).cue")
    ap.add_argument("ptbr_cue", help="Path to Brazilian Portuguese translated .cue")
    ap.add_argument("out_fhp", help="Output .fhp language patch path")
    args = ap.parse_args()

    t_usa, _ = saturn_disc.open_disc(args.usa_cue)
    t_pt, _ = saturn_disc.open_disc(args.ptbr_cue)
    iso_usa = saturn_disc.Iso9660(t_usa)
    iso_pt = saturn_disc.Iso9660(t_pt)

    fu = {p.upper(): e for p, e in iso_usa.list_files()}
    fp = {p.upper(): e for p, e in iso_pt.list_files()}

    entries = []
    total_spans = 0
    total_payload = 0

    for path in sorted(set(fu) & set(fp)):
        if not (path.endswith(".MSG") or path in TEXT_BIN_FILES):
            continue
        b1 = iso_usa.read_extent(fu[path]["extent"], fu[path]["size"])
        b2 = iso_pt.read_extent(fp[path]["extent"], fp[path]["size"])
        if b1 == b2:
            continue
        spans = compute_spans(b1, b2, merge_gap=8)
        entries.append((path, len(b2), [(s, b2[s:e]) for s, e in spans]))
        total_spans += len(spans)
        total_payload += sum(e - s for s, e in spans)

    os.makedirs(os.path.dirname(os.path.abspath(args.out_fhp)), exist_ok=True)
    with open(args.out_fhp, "wb") as f:
        f.write(struct.pack("<4sII", b"FHLP", 1, len(entries)))
        for path, new_size, spans in entries:
            pb = path.encode("ascii")
            f.write(struct.pack("<H", len(pb)))
            f.write(pb)
            f.write(struct.pack("<II", new_size, len(spans)))
            for off, data in spans:
                f.write(struct.pack("<II", off, len(data)))
                f.write(data)

    out_size = os.path.getsize(args.out_fhp)
    print(
        f"Wrote {args.out_fhp}: {len(entries)} files, {total_spans} spans, "
        f"{total_payload / 1024:.1f} KB payload, {out_size / 1024:.1f} KB total"
    )


if __name__ == "__main__":
    main()
