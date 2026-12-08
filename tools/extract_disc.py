#!/usr/bin/env python3
"""Extract IP.BIN and 1ST_READ.BIN from a Sega Saturn disc image.

Usage:
    tools/extract_disc.py --disc baserom/mkr.cue --out baserom
    tools/extract_disc.py --disc baserom/mkr.iso --list

The image must be the user's own dump. Nothing is downloaded.
"""

from __future__ import annotations

import argparse
import os
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import saturn_disc  # noqa: E402

WANTED = ("IP.BIN", "1ST_READ.BIN")


def extract(disc: str, out_dir: str, force: bool = False) -> dict:
    track, mode = saturn_disc.open_disc(disc)
    try:
        iso = saturn_disc.Iso9660(track)
        result = {
            "disc": os.path.abspath(disc),
            "track": track.path,
            "mode": mode,
            "sector_count": track.sector_count,
            "volume_id": iso.volume_id,
            "files": {},
        }
        missing = []
        for wanted in WANTED:
            hit = iso.find_file(wanted)
            if hit is None:
                missing.append(wanted)
                continue
            path, rec = hit
            data = iso.read_extent(rec["extent"], rec["size"])
            os.makedirs(out_dir, exist_ok=True)
            dest = os.path.join(out_dir, wanted)
            if os.path.exists(dest) and not force:
                print("  %s already exists (use --force to overwrite)" % dest)
            else:
                with open(dest, "wb") as f:
                    f.write(data)
                print("  wrote %s (%d bytes)" % (dest, len(data)))
            result["files"][wanted] = {
                "iso_path": path,
                "dest": dest,
                "size": len(data),
                "sha256": saturn_disc.sha256_file(dest),
            }
        if missing:
            raise saturn_disc.DiscError(
                "missing on disc: %s (ISO9660 names are case-insensitive)"
                % ", ".join(missing)
            )
        return result
    finally:
        track.close()


def main(argv: list[str] | None = None) -> int:
    ap = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    ap.add_argument("--disc", required=True, help=".cue, .iso or .bin image")
    ap.add_argument("--out", default="baserom", help="output directory (default: baserom)")
    ap.add_argument("--list", action="store_true", help="list ISO9660 files and exit")
    ap.add_argument("--force", action="store_true", help="overwrite existing outputs")
    args = ap.parse_args(argv)

    try:
        track, mode = saturn_disc.open_disc(args.disc)
    except saturn_disc.DiscError as exc:
        print("error: %s" % exc, file=sys.stderr)
        return 2

    try:
        iso = saturn_disc.Iso9660(track)
        print("disc      : %s" % args.disc)
        print("track     : %s (%s)" % (track.path, mode))
        print("sectors   : %d x %d bytes" % (track.sector_count, track.raw_size))
        print("volume id : %r" % iso.volume_id)
        print()

        if args.list:
            for path, rec in iso.list_files():
                print("  %10d  %s" % (rec["size"], path))
            return 0

        files = iso.list_files()
        print("ISO9660 root listing (%d files):" % len(files))
        for path, rec in files[:40]:
            print("  %10d  %s" % (rec["size"], path))
        if len(files) > 40:
            print("  ... %d more" % (len(files) - 40))
        print()
    except saturn_disc.DiscError as exc:
        print("error: %s" % exc, file=sys.stderr)
        track.close()
        return 2
    finally:
        track.close()

    try:
        result = extract(args.disc, args.out, force=args.force)
    except saturn_disc.DiscError as exc:
        print("error: %s" % exc, file=sys.stderr)
        return 2

    print()
    ip = os.path.join(args.out, "IP.BIN")
    if os.path.exists(ip):
        with open(ip, "rb") as f:
            info = saturn_disc.parse_ipbin(f.read(4096))
        print(saturn_disc.format_ipbin(info))
        print()

    print("extracted:")
    for name, meta in result["files"].items():
        print("  %-13s %8d bytes  sha256=%s" % (name, meta["size"], meta["sha256"]))

    if "1ST_READ.BIN" in result["files"]:
        print()
        print("next: make check  (entry candidates + SH-2 sanity stats)")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
