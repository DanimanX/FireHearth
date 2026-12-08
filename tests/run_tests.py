#!/usr/bin/env python3
"""FireHearth tooling self-test — needs no game data.

Builds synthetic Saturn images in a temp directory and exercises:
  * tools/saturn_disc.py     geometry sniffing + ISO9660 + IP header
  * tools/extract_disc.py    extraction of IP.BIN / 1ST_READ.BIN
  * tools/check_baserom.py   validation output
  * tools/split_binary.py    bootstrap and symbol-driven listings
  * tools/coverage.py        coverage math and README block update

Run: make test   (or python3 tests/run_tests.py -v)
"""

from __future__ import annotations

import os
import subprocess
import sys
import tempfile
import unittest

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.dirname(HERE)
sys.path.insert(0, os.path.join(ROOT, "tools"))
sys.path.insert(0, HERE)

import fixture  # noqa: E402
import saturn_disc  # noqa: E402


def run_tool(script: str, *args: str) -> subprocess.CompletedProcess:
    return subprocess.run(
        [sys.executable, os.path.join(ROOT, "tools", script), *args],
        cwd=ROOT, capture_output=True, text=True,
    )


class TestDiscGeometry(unittest.TestCase):
    def test_mode1_2352_cue(self):
        with tempfile.TemporaryDirectory() as tmp:
            fx = fixture.write_fixture(tmp, "mode1_2352")
            track, mode = saturn_disc.open_disc(fx["disc"])
            try:
                self.assertEqual(mode, "MODE1/2352")
                self.assertTrue(saturn_disc.Iso9660(track) is not None)
            finally:
                track.close()

    def test_mode2_2352_cue(self):
        with tempfile.TemporaryDirectory() as tmp:
            fx = fixture.write_fixture(tmp, "mode2_2352")
            track, mode = saturn_disc.open_disc(fx["disc"])
            try:
                self.assertEqual(mode, "MODE2/2352")
                iso = saturn_disc.Iso9660(track)
                self.assertIsNotNone(iso.find_file("1ST_READ.BIN"))
            finally:
                track.close()

    def test_bare_bin_sniffing(self):
        with tempfile.TemporaryDirectory() as tmp:
            fx = fixture.write_fixture(tmp, "mode1_2352", with_cue=False)
            track, mode = saturn_disc.open_disc(fx["disc"])
            try:
                self.assertEqual(mode, "MODE1/2352")
                self.assertTrue(saturn_disc.Iso9660(track) is not None)
            finally:
                track.close()

    def test_iso_2048(self):
        with tempfile.TemporaryDirectory() as tmp:
            fx = fixture.write_fixture(tmp, "mode1_2048")
            track, mode = saturn_disc.open_disc(fx["disc"])
            try:
                self.assertEqual(mode, "MODE1/2048")
                self.assertTrue(saturn_disc.Iso9660(track) is not None)
            finally:
                track.close()

    def test_wrong_alignment_is_rejected(self):
        with tempfile.TemporaryDirectory() as tmp:
            fx = fixture.write_fixture(tmp, "mode1_2352", with_cue=False)
            # Shift the image by 16 bytes: every candidate geometry now lands
            # the PVD at the wrong place, so sniffing must fail loudly.
            fake = os.path.join(tmp, "bad.iso")
            with open(fx["disc"], "rb") as src:
                raw = src.read()
            with open(fake, "wb") as dst:
                dst.write(raw[16:])
            with self.assertRaises(saturn_disc.DiscError):
                saturn_disc.sniff_geometry(fake)

    def test_chd_is_reported_clearly(self):
        with self.assertRaises(saturn_disc.DiscError) as ctx:
            saturn_disc.open_disc("baserom/game.chd")
        self.assertIn("chdman", str(ctx.exception))


class TestIpHeader(unittest.TestCase):
    def test_parse(self):
        info = saturn_disc.parse_ipbin(bytes(fixture.IP_BIN[:4096]))
        self.assertTrue(info["magic_ok"])
        self.assertEqual(info["product_number"], "T-9501G")
        self.assertEqual(info["release_date"], "19950825")
        self.assertEqual(info["title"], "MAGIC KNIGHT RAYEARTH")

    def test_bad_magic(self):
        data = bytearray(fixture.IP_BIN[:4096])
        data[0:16] = b"\x00" * 16
        info = saturn_disc.parse_ipbin(bytes(data))
        self.assertFalse(info["magic_ok"])


class TestExtract(unittest.TestCase):
    def test_extract_mode1(self):
        with tempfile.TemporaryDirectory() as tmp:
            fx = fixture.write_fixture(os.path.join(tmp, "img"), "mode1_2352")
            out = os.path.join(tmp, "out")
            res = run_tool("extract_disc.py", "--disc", fx["disc"], "--out", out)
            self.assertEqual(res.returncode, 0, res.stderr)
            ip = os.path.join(out, "IP.BIN")
            binp = os.path.join(out, "1ST_READ.BIN")
            self.assertTrue(os.path.exists(ip))
            self.assertTrue(os.path.exists(binp))
            with open(binp, "rb") as f:
                self.assertEqual(f.read(), fixture.SH2_PROGRAM)
            self.assertIn("T-9501G", res.stdout)

    def test_extract_mode2(self):
        with tempfile.TemporaryDirectory() as tmp:
            fx = fixture.write_fixture(os.path.join(tmp, "img"), "mode2_2352")
            out = os.path.join(tmp, "out")
            res = run_tool("extract_disc.py", "--disc", fx["disc"], "--out", out)
            self.assertEqual(res.returncode, 0, res.stderr)
            with open(os.path.join(out, "1ST_READ.BIN"), "rb") as f:
                self.assertEqual(f.read(), fixture.SH2_PROGRAM)

    def test_reports_missing_file(self):
        with tempfile.TemporaryDirectory() as tmp:
            iso = fixture.build_iso({"IP.BIN": bytes(fixture.IP_BIN)})
            path = os.path.join(tmp, "noexec.iso")
            with open(path, "wb") as f:
                f.write(iso)
            out = os.path.join(tmp, "out")
            res = run_tool("extract_disc.py", "--disc", path, "--out", out)
            self.assertEqual(res.returncode, 2)
            self.assertIn("1ST_READ.BIN", res.stderr)


class TestCheck(unittest.TestCase):
    def test_check_on_extracted_binary(self):
        with tempfile.TemporaryDirectory() as tmp:
            fx = fixture.write_fixture(os.path.join(tmp, "img"), "mode1_2352")
            out = os.path.join(tmp, "out")
            self.assertEqual(run_tool("extract_disc.py", "--disc", fx["disc"],
                                      "--out", out).returncode, 0)
            res = run_tool("check_baserom.py",
                           "--bin", os.path.join(out, "1ST_READ.BIN"),
                           "--ip", os.path.join(out, "IP.BIN"))
            self.assertEqual(res.returncode, 0, res.stdout + res.stderr)
            self.assertIn("sha256", res.stdout)
            self.assertIn("entry candidate", res.stdout)
            self.assertIn("SH-2 stats", res.stdout)
            self.assertIn("verdict: OK", res.stdout)

    def test_missing_binary_is_actionable(self):
        res = run_tool("check_baserom.py", "--bin", "baserom/does-not-exist.bin")
        self.assertEqual(res.returncode, 2)
        self.assertIn("make extract", res.stderr)


class TestSplit(unittest.TestCase):
    def test_bootstrap_listing_without_symbols(self):
        with tempfile.TemporaryDirectory() as tmp:
            binp = os.path.join(tmp, "1ST_READ.BIN")
            with open(binp, "wb") as f:
                f.write(fixture.SH2_PROGRAM)
            symbols = os.path.join(tmp, "symbols.txt")
            open(symbols, "w").close()
            out = os.path.join(tmp, "asm")
            res = run_tool("split_binary.py", "--bin", binp,
                           "--symbols", symbols, "--out", out)
            self.assertEqual(res.returncode, 0, res.stderr)
            files = os.listdir(out)
            self.assertEqual(len(files), 1)
            self.assertIn("bootstrap", files[0])
            with open(os.path.join(out, files[0])) as fh:
                text = fh.read()
            self.assertIn("nop", text)
            self.assertIn("rts", text)
            self.assertIn("mov.l", text)
            self.assertIn("ROM 0x06004000", text)

    def test_symbol_driven_split(self):
        with tempfile.TemporaryDirectory() as tmp:
            binp = os.path.join(tmp, "1ST_READ.BIN")
            with open(binp, "wb") as f:
                f.write(fixture.SH2_PROGRAM)
            symbols = os.path.join(tmp, "symbols.txt")
            with open(symbols, "w") as f:
                f.write("0x06004000 f _start\n")
                f.write("0x06004006 f second 0x6\n")
            out = os.path.join(tmp, "asm")
            res = run_tool("split_binary.py", "--bin", binp,
                           "--symbols", symbols, "--out", out)
            self.assertEqual(res.returncode, 0, res.stderr)
            files = sorted(os.listdir(out))
            self.assertEqual(len(files), 2, files)
            self.assertTrue(any("_start" in f for f in files))
            self.assertTrue(any("second" in f for f in files))
            with open(os.path.join(out, files[0])) as fh:
                first = fh.read()
            self.assertIn(".global _start", first)
            self.assertIn(".size _start", first)


class TestCoverage(unittest.TestCase):
    def test_coverage_math_and_readme(self):
        with tempfile.TemporaryDirectory() as tmp:
            symbols = os.path.join(tmp, "symbols.txt")
            with open(symbols, "w") as f:
                f.write("0x06004000 f a 0x10\n")
                f.write("0x06004010 f b 0x20\n")
                f.write("0x06004030 f c 0x10\n")
            src = os.path.join(tmp, "src")
            os.makedirs(src)
            with open(os.path.join(src, "a.c"), "w") as f:
                f.write("// @func 0x06004000 MATCHING\nvoid a(void) {}\n")
            with open(os.path.join(src, "b.c"), "w") as f:
                f.write("// @func 0x06004010 NON_MATCHING\nvoid b(void) {}\n")
            readme = os.path.join(tmp, "README.md")
            with open(readme, "w") as f:
                f.write("intro\n<!-- coverage:start -->\nold\n<!-- coverage:end -->\nend\n")
            res = run_tool("coverage.py", "--symbols", symbols, "--src", src,
                           "--readme", readme, "--update-readme")
            self.assertEqual(res.returncode, 0, res.stderr)
            self.assertIn("functions : 1/3", res.stdout)
            with open(readme) as fh:
                text = fh.read()
            self.assertIn("25.0% decompiled", text)   # 16 of 64 bytes
            self.assertNotIn("old", text)
            self.assertIn("intro", text)
            self.assertIn("end", text)
            self.assertIn("NON_MATCHING: 1", text)

    def test_empty_project_is_zero_not_broken(self):
        with tempfile.TemporaryDirectory() as tmp:
            symbols = os.path.join(tmp, "symbols.txt")
            open(symbols, "w").close()
            src = os.path.join(tmp, "src")
            os.makedirs(src)
            res = run_tool("coverage.py", "--symbols", symbols, "--src", src,
                           "--readme", os.path.join(tmp, "nope.md"))
            self.assertEqual(res.returncode, 0, res.stderr)
            self.assertIn("0/0", res.stdout)
            self.assertIn("No symbols yet", res.stdout)


if __name__ == "__main__":
    unittest.main(verbosity=2)
