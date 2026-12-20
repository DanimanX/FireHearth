#!/usr/bin/env python3
"""FireHearth tooling self-test — needs no game data.

Builds synthetic Saturn images in a temp directory and exercises:
  * tools/saturn_disc.py     geometry sniffing, ISO9660, IP header, boot
                             executable discovery, region detection
  * tools/extract_disc.py    extraction, version auto-detect, hash check
  * tools/check_baserom.py   validation output
  * tools/split_binary.py    bootstrap and symbol-driven listings
  * tools/coverage.py        coverage math and README block update

Run: make test   (or python3 tests/run_tests.py -v)
"""

from __future__ import annotations

import hashlib
import json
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


def write_versions(tmp: str, boot: bytes = fixture.SH2_PROGRAM) -> str:
    """Write a small versions.json matching the synthetic fixture."""
    sha = hashlib.sha256(boot).hexdigest()
    path = os.path.join(tmp, "versions.json")
    with open(path, "w") as f:
        json.dump({"versions": {
            "usa": {"label": "USA", "product": "T-12706H", "area_codes": "U",
                    "iso_name": "0", "exec_sha256": sha},
            "japan": {"label": "Japan", "product": "GS-9018", "area_codes": "JT",
                      "iso_name": "0", "exec_sha256": sha},
            "undub": {"label": "Undub", "product": "T-12706H",
                      "area_codes": "JTUBKAEL", "iso_name": "0",
                      "exec_sha256": sha, "same_exec_as": "usa"},
        }}, f)
    return path


class TestDiscGeometry(unittest.TestCase):
    def test_mode1_2352_cue(self):
        with tempfile.TemporaryDirectory() as tmp:
            fx = fixture.write_fixture(tmp, "mode1_2352")
            track, mode = saturn_disc.open_disc(fx["disc"])
            try:
                self.assertEqual(mode, "MODE1/2352")
                self.assertIsNotNone(saturn_disc.Iso9660(track))
            finally:
                track.close()

    def test_mode2_2352_cue(self):
        with tempfile.TemporaryDirectory() as tmp:
            fx = fixture.write_fixture(tmp, "mode2_2352")
            track, mode = saturn_disc.open_disc(fx["disc"])
            try:
                self.assertEqual(mode, "MODE2/2352")
                iso = saturn_disc.Iso9660(track)
                self.assertIsNotNone(iso.find_file("2NDWIN.BIN"))
            finally:
                track.close()

    def test_bare_bin_sniffing(self):
        with tempfile.TemporaryDirectory() as tmp:
            fx = fixture.write_fixture(tmp, "mode1_2352", with_cue=False)
            track, mode = saturn_disc.open_disc(fx["disc"])
            try:
                self.assertEqual(mode, "MODE1/2352")
                self.assertIsNotNone(saturn_disc.Iso9660(track))
            finally:
                track.close()

    def test_iso_2048(self):
        with tempfile.TemporaryDirectory() as tmp:
            fx = fixture.write_fixture(tmp, "mode1_2048")
            track, mode = saturn_disc.open_disc(fx["disc"])
            try:
                self.assertEqual(mode, "MODE1/2048")
                self.assertIsNotNone(saturn_disc.Iso9660(track))
            finally:
                track.close()

    def test_wrong_alignment_is_rejected(self):
        with tempfile.TemporaryDirectory() as tmp:
            fx = fixture.write_fixture(tmp, "mode1_2352", with_cue=False)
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
    def test_parse_fields(self):
        info = saturn_disc.parse_ipbin(fixture.IP_BIN[:4096])
        self.assertTrue(info["magic_ok"])
        self.assertEqual(info["product_number"], "T-12706H")
        self.assertEqual(info["area_codes"], "U")
        self.assertEqual(info["release_date"], "19981103")
        # The real discs put the title at 0x60, not 0x50.
        self.assertEqual(info["title"], "MAGIC KNIGHT RAYEARTH")
        self.assertEqual(info["id_field"], "J")

    def test_bad_magic(self):
        data = bytearray(fixture.IP_BIN[:4096])
        data[0:16] = b"\x00" * 16
        self.assertFalse(saturn_disc.parse_ipbin(bytes(data))["magic_ok"])

    def test_system_area_is_sectors_0_to_15(self):
        with tempfile.TemporaryDirectory() as tmp:
            fx = fixture.write_fixture(tmp)
            track, _ = saturn_disc.open_disc(fx["disc"])
            try:
                area = saturn_disc.read_system_area(track)
            finally:
                track.close()
            self.assertEqual(len(area), 16 * 2048)
            self.assertEqual(area, fx["system_area"])
            self.assertTrue(area.startswith(b"SEGA SEGASATURN"))


class TestBootDiscovery(unittest.TestCase):
    def test_first_root_file_is_the_boot_executable(self):
        with tempfile.TemporaryDirectory() as tmp:
            fx = fixture.write_fixture(tmp)
            track, _ = saturn_disc.open_disc(fx["disc"])
            try:
                iso = saturn_disc.Iso9660(track)
                name, rec = saturn_disc.find_boot_executable(iso)
                self.assertEqual(name, "0")
                self.assertEqual(rec["size"], len(fixture.SH2_PROGRAM))
            finally:
                track.close()

    def test_hint_selects_a_different_file(self):
        with tempfile.TemporaryDirectory() as tmp:
            fx = fixture.write_fixture(tmp)
            track, _ = saturn_disc.open_disc(fx["disc"])
            try:
                iso = saturn_disc.Iso9660(track)
                name, _ = saturn_disc.find_boot_executable(iso, "2NDWIN.BIN")
                self.assertEqual(name, "2NDWIN.BIN")
            finally:
                track.close()

    def test_missing_hint_is_an_error(self):
        with tempfile.TemporaryDirectory() as tmp:
            fx = fixture.write_fixture(tmp)
            track, _ = saturn_disc.open_disc(fx["disc"])
            try:
                iso = saturn_disc.Iso9660(track)
                with self.assertRaises(saturn_disc.DiscError):
                    saturn_disc.find_boot_executable(iso, "1ST_READ.BIN")
            finally:
                track.close()


class TestVersionDetection(unittest.TestCase):
    def setUp(self):
        self.versions = saturn_disc.load_versions()

    def test_real_versions_table_loads(self):
        for key in ("usa", "japan", "undub"):
            self.assertIn(key, self.versions)
        self.assertEqual(self.versions["undub"]["same_exec_as"], "usa")
        self.assertEqual(self.versions["undub"]["exec_sha256"],
                         self.versions["usa"]["exec_sha256"])

    def test_detects_each_region(self):
        for preset in ("usa", "japan", "undub"):
            ip = saturn_disc.parse_ipbin(fixture.make_ipbin(**fixture.PRESETS[preset]))
            self.assertEqual(saturn_disc.detect_version(ip, self.versions), preset)

    def test_unknown_disc_is_not_guessed(self):
        ip = saturn_disc.parse_ipbin(
            fixture.make_ipbin(product="T-9999X", area="E"))
        self.assertIsNone(saturn_disc.detect_version(ip, self.versions))

    def test_resolve_version_rejects_unknown_key(self):
        ip = saturn_disc.parse_ipbin(fixture.IP_BIN)
        with self.assertRaises(saturn_disc.DiscError):
            saturn_disc.resolve_version("dreamcast", ip, self.versions)


class TestExtract(unittest.TestCase):
    def test_extract_mode1_with_autodetect(self):
        with tempfile.TemporaryDirectory() as tmp:
            fx = fixture.write_fixture(os.path.join(tmp, "img"), "mode1_2352",
                                       preset="usa")
            versions = write_versions(tmp)
            out = os.path.join(tmp, "out")
            res = run_tool("extract_disc.py", "--disc", fx["disc"],
                           "--out", out, "--versions", versions)
            self.assertEqual(res.returncode, 0, res.stderr)
            with open(os.path.join(out, "1ST_READ.BIN"), "rb") as f:
                self.assertEqual(f.read(), fixture.SH2_PROGRAM)
            with open(os.path.join(out, "IP.BIN"), "rb") as f:
                self.assertEqual(f.read(), fx["system_area"])
            self.assertIn("version   : usa", res.stdout)
            self.assertIn("matches the published hash", res.stdout)
            with open(os.path.join(out, "extract.json")) as f:
                man = json.load(f)
            self.assertEqual(man["iso_boot_name"], "0")
            self.assertTrue(man["boot_hash_ok"])

    def test_extract_mode2(self):
        with tempfile.TemporaryDirectory() as tmp:
            fx = fixture.write_fixture(os.path.join(tmp, "img"), "mode2_2352",
                                       preset="japan")
            versions = write_versions(tmp)
            out = os.path.join(tmp, "out")
            res = run_tool("extract_disc.py", "--disc", fx["disc"],
                           "--out", out, "--versions", versions)
            self.assertEqual(res.returncode, 0, res.stderr)
            self.assertIn("version   : japan", res.stdout)

    def test_undub_is_recognised_as_sharing_the_usa_executable(self):
        with tempfile.TemporaryDirectory() as tmp:
            fx = fixture.write_fixture(os.path.join(tmp, "img"), "mode1_2352",
                                       preset="undub")
            versions = write_versions(tmp)
            out = os.path.join(tmp, "out")
            res = run_tool("extract_disc.py", "--disc", fx["disc"],
                           "--out", out, "--versions", versions)
            self.assertEqual(res.returncode, 0, res.stderr)
            self.assertIn("version   : undub", res.stdout)
            self.assertIn("shares its executable with 'usa'", res.stdout)

    def test_hash_mismatch_is_a_hard_failure(self):
        with tempfile.TemporaryDirectory() as tmp:
            fx = fixture.write_fixture(os.path.join(tmp, "img"),
                                       files=fixture.default_files(
                                           boot=b"\x00\x09" * 32))
            versions = write_versions(tmp)   # expects the normal program
            out = os.path.join(tmp, "out")
            res = run_tool("extract_disc.py", "--disc", fx["disc"],
                           "--out", out, "--versions", versions)
            self.assertEqual(res.returncode, 1)
            self.assertIn("does NOT match", res.stderr)

    def test_refuses_to_overwrite_without_force(self):
        with tempfile.TemporaryDirectory() as tmp:
            fx = fixture.write_fixture(os.path.join(tmp, "img"))
            versions = write_versions(tmp)
            out = os.path.join(tmp, "out")
            first = run_tool("extract_disc.py", "--disc", fx["disc"],
                             "--out", out, "--versions", versions)
            self.assertEqual(first.returncode, 0, first.stderr)
            second = run_tool("extract_disc.py", "--disc", fx["disc"],
                              "--out", out, "--versions", versions)
            self.assertEqual(second.returncode, 2)
            self.assertIn("--force", second.stderr)

    def test_non_saturn_image_is_rejected(self):
        with tempfile.TemporaryDirectory() as tmp:
            iso = fixture.build_iso({"0": fixture.SH2_PROGRAM},
                                    system_area=bytes(0x8000))
            path = os.path.join(tmp, "notsaturn.iso")
            with open(path, "wb") as f:
                f.write(iso)
            versions = write_versions(tmp)
            res = run_tool("extract_disc.py", "--disc", path,
                           "--out", os.path.join(tmp, "out"), "--versions", versions)
            self.assertEqual(res.returncode, 2)
            self.assertIn("SEGA SEGASATURN", res.stderr)


class TestCheck(unittest.TestCase):
    def test_check_reports_region_and_entry(self):
        with tempfile.TemporaryDirectory() as tmp:
            fx = fixture.write_fixture(os.path.join(tmp, "img"), preset="usa")
            versions = write_versions(tmp)
            out = os.path.join(tmp, "out")
            self.assertEqual(run_tool("extract_disc.py", "--disc", fx["disc"],
                                      "--out", out, "--versions", versions).returncode, 0)
            res = run_tool("check_baserom.py",
                           "--bin", os.path.join(out, "1ST_READ.BIN"),
                           "--versions", versions, "--version", "usa")
            self.assertEqual(res.returncode, 0, res.stdout + res.stderr)
            self.assertIn("exec hash : MATCH", res.stdout)
            self.assertIn("entry candidate", res.stdout)
            self.assertIn("SH-2 stats", res.stdout)
            self.assertIn("verdict: OK", res.stdout)

    def test_wrong_version_is_flagged(self):
        with tempfile.TemporaryDirectory() as tmp:
            fx = fixture.write_fixture(os.path.join(tmp, "img"), preset="usa")
            versions = write_versions(tmp)
            out = os.path.join(tmp, "out")
            run_tool("extract_disc.py", "--disc", fx["disc"], "--out", out,
                     "--versions", versions)
            # Ask for japan while the file is the USA build: hash differs.
            vpath = os.path.join(tmp, "v2.json")
            with open(versions) as f:
                data = json.load(f)
            data["versions"]["japan"]["exec_sha256"] = "00" * 32
            with open(vpath, "w") as f:
                json.dump(data, f)
            res = run_tool("check_baserom.py",
                           "--bin", os.path.join(out, "1ST_READ.BIN"),
                           "--versions", vpath, "--version", "japan")
            self.assertEqual(res.returncode, 1)
            self.assertIn("exec hash : MISMATCH", res.stdout)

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
                           "--readme", readme, "--update-readme",
                           "--report", os.path.join(tmp, "no-report.json"))
            self.assertEqual(res.returncode, 0, res.stderr)
            self.assertIn("decompiled to C : 1/3 functions", res.stdout)
            self.assertIn("verified MATCHING: 1 functions", res.stdout)
            with open(readme) as fh:
                text = fh.read()
            self.assertIn("25.0% decompiled to C", text)   # 16 of 64 bytes
            self.assertIn("1 functions verified byte-exact", text)
            self.assertNotIn("old", text)
            self.assertIn("intro", text)
            self.assertIn("NON_MATCHING: 1", text)
            # NON_MATCHING does not count as decompiled
            self.assertIn("byte-exact (MATCHING) | 1", text)

    def test_decompiled_state_counts_but_is_not_verified(self):
        with tempfile.TemporaryDirectory() as tmp:
            symbols = os.path.join(tmp, "symbols.txt")
            with open(symbols, "w") as f:
                f.write("0x06004000 f a 0x10\n")
                f.write("0x06004010 f b 0x30\n")
            src = os.path.join(tmp, "src")
            os.makedirs(src)
            with open(os.path.join(src, "a.c"), "w") as f:
                f.write("// @func 0x06004000 DECOMPILED\nvoid a(void) {}\n")
            res = run_tool("coverage.py", "--symbols", symbols, "--src", src,
                           "--readme", os.path.join(tmp, "nope.md"), "--json",
                           "--report", os.path.join(tmp, "no-report.json"))
            self.assertEqual(res.returncode, 0, res.stderr)
            data = json.loads(res.stdout)
            self.assertEqual(data["functions_decompiled"], 1)
            self.assertEqual(data["functions_matched"], 0)
            self.assertEqual(data["bytes_decompiled"], 0x10)
            self.assertEqual(data["bytes_matched"], 0)

    def test_unmeasured_matching_claim_is_downgraded(self):
        """A MATCHING annotation the verifier contradicts must not count."""
        with tempfile.TemporaryDirectory() as tmp:
            symbols = os.path.join(tmp, "symbols.txt")
            with open(symbols, "w") as f:
                f.write("0x06004000 f a 0x10\n")
                f.write("0x06004010 f b 0x10\n")
            src = os.path.join(tmp, "src")
            os.makedirs(src)
            with open(os.path.join(src, "a.c"), "w") as f:
                f.write("// @func 0x06004000 MATCHING\nvoid a(void) {}\n")
            with open(os.path.join(src, "b.c"), "w") as f:
                f.write("// @func 0x06004010 MATCHING\nvoid b(void) {}\n")
            report = os.path.join(tmp, "verify.json")
            with open(report, "w") as f:
                json.dump({"verdicts": {"0x06004000": "MATCHING",
                                        "0x06004010": "DIFFERS"}}, f)
            res = run_tool("coverage.py", "--symbols", symbols, "--src", src,
                           "--report", report, "--json",
                           "--readme", os.path.join(tmp, "nope.md"))
            self.assertEqual(res.returncode, 0, res.stderr)
            data = json.loads(res.stdout)
            self.assertEqual(data["functions_matched"], 1)
            self.assertEqual(len(data["unproven_matching"]), 1)
            self.assertTrue(data["report_used"])

    def test_unusable_report_degrades_instead_of_crashing(self):
        with tempfile.TemporaryDirectory() as tmp:
            symbols = os.path.join(tmp, "symbols.txt")
            with open(symbols, "w") as f:
                f.write("0x06004000 f a 0x10\n")
            src = os.path.join(tmp, "src")
            os.makedirs(src)
            with open(os.path.join(src, "a.c"), "w") as f:
                f.write("// @func 0x06004000 MATCHING\nvoid a(void) {}\n")
            bad = os.path.join(tmp, "truncated.json")
            with open(bad, "w") as f:
                f.write('{"verdicts": {"0x0600')
            res = run_tool("coverage.py", "--symbols", symbols, "--src", src,
                           "--report", bad, "--readme",
                           os.path.join(tmp, "nope.md"))
            self.assertEqual(res.returncode, 0, res.stderr)
            self.assertIn("ignoring unusable report", res.stderr)
            self.assertIn("decompiled to C", res.stdout)

    def test_empty_project_is_zero_not_broken(self):
        with tempfile.TemporaryDirectory() as tmp:
            symbols = os.path.join(tmp, "symbols.txt")
            open(symbols, "w").close()
            src = os.path.join(tmp, "src")
            os.makedirs(src)
            res = run_tool("coverage.py", "--symbols", symbols, "--src", src,
                           "--readme", os.path.join(tmp, "nope.md"),
                           "--report", os.path.join(tmp, "no-report.json"))
            self.assertEqual(res.returncode, 0, res.stderr)
            self.assertIn("0/0", res.stdout)


class TestShcDriver(unittest.TestCase):
    """The SHC adapter: source rewrites, path mapping, and one real compile."""

    @classmethod
    def setUpClass(cls):
        sys.path.insert(0, os.path.join(ROOT, "tools", "shc"))
        import cc
        cls.cc = cc

    def test_sanitize_strips_inline_and_long_long(self):
        text, found = self.cc.sanitize(
            "static inline int f(void) { return 0; }\n"
            "typedef unsigned long long u64;\n")
        self.assertIn("static int f(void)", text)
        self.assertIn("typedef unsigned long u64;", text)
        self.assertNotIn("inline", text)
        self.assertNotIn("long long", text)
        self.assertEqual(len(found), 2)

    def test_sanitize_leaves_plain_c_alone(self):
        src = "typedef unsigned long u32;\nint f(u32 a) { return a; }\n"
        text, found = self.cc.sanitize(src)
        self.assertEqual(text, src)
        self.assertEqual(found, [])

    def test_winepath_maps_to_z_drive(self):
        self.assertEqual(self.cc.winepath("/tmp/x.c"), "Z:\\tmp\\x.c")

    @unittest.skipUnless(
        os.path.exists(os.path.join(ROOT, "tools", "shc", "bin", "shc.exe")),
        "SHC not fetched (tools/shc/setup.sh)")
    def test_shc_reproduces_retail_bytes(self):
        """SHC's own bytes for 0x06005410 must equal the retail encoding.

        `mov #0,r3` / `rts` / `mov.l r3,@r4` -- the store sits in the delay
        slot, which is the shape no GNU compiler in this repo produces.
        """
        import shutil
        if not (shutil.which("wine") or shutil.which("wine32")):
            self.skipTest("no wine on this host")
        with tempfile.TemporaryDirectory() as tmp:
            src = os.path.join(tmp, "f.c")
            with open(src, "w") as f:
                f.write("void f(unsigned long *p) { *p = 0; }\n")
            obj = os.path.join(tmp, "f.o")
            try:
                self.cc.build(src, obj, ["-optimize=1", "-speed"])
            except self.cc.ShcError as exc:
                self.skipTest("SHC cannot run here: %s" % exc)
            objcopy = os.path.join(ROOT, "tools", "sh-elf", "bin",
                                   "sh-elf-objcopy")
            if not os.path.exists(objcopy):
                self.skipTest("sh-elf-objcopy missing")
            raw = os.path.join(tmp, "f.bin")
            subprocess.run([objcopy, "-O", "binary", "--only-section=.text",
                            obj, raw], check=True, capture_output=True)
            with open(raw, "rb") as fh:
                self.assertEqual(fh.read(), bytes.fromhex("e300000b2432"))


class TestShcAsmTranslate(unittest.TestCase):
    """SHC assembly -> GNU as syntax, checked on the project's own tree."""

    @classmethod
    def setUpClass(cls):
        sys.path.insert(0, os.path.join(ROOT, "tools", "shc"))
        import shc_asm
        cls.t = shc_asm

    def test_directives_are_translated(self):
        src = "\n".join([
            "          .IMPORT     _g",
            "          .EXPORT     _f",
            "          .SECTION    P,CODE,ALIGN=4",
            "_f:",
            "          MOV.L       L1+2,R3 ; pool",
            "          RTS",
            "L1:",
            "          .RES.W      1",
            "          .DATA.L     H'06083F69",
            "          .END",
        ])
        out = self.t.translate(src)
        self.assertIn(".extern     _g", out)
        self.assertIn(".global     _f", out)
        self.assertIn(".section .text", out)
        self.assertIn(".space 2", out)      # .RES.W 1 is one 16-bit slot
        self.assertIn(".long     0x06083F69", out)
        self.assertIn("MOV.L       L1+2,R3", out)      # instructions untouched
        self.assertNotIn("; pool", out)                 # SHC comments dropped
        self.assertIn(".end", out)

    def test_continuation_lines_are_joined(self):
        src = "\n".join([
            "          .DATA.L     H'00000000,H'00394A3A",
            "        + ,H'00000477,H'0039414B",
        ])
        out = self.t.translate(src)
        self.assertIn(".long     0x00000000,0x00394A3A ,0x00000477,0x0039414B", out)
        self.assertNotIn("\n+", out)

    def test_res_directive_widths(self):
        out = self.t.translate(".RES.L 2\n.RES.W 3\n.RES.B 5\n")
        self.assertIn(".space 8", out)
        self.assertIn(".space 6", out)
        self.assertIn(".space 5", out)

    def test_data_sections_and_alignment(self):
        out = self.t.translate(".SECTION D,DATA,ALIGN=4\n.SECTION B,BSS\n")
        self.assertIn(".section .data", out)
        self.assertIn(".align 2", out)
        self.assertIn(".section .bss", out)

    def test_crlf_input_is_normalised(self):
        out = self.t.translate(".SECTION P,CODE\r\n_f:\r\n RTS\r\n")
        self.assertNotIn("\r", out)


class TestTuBounds(unittest.TestCase):
    """The translation-unit boundary rule, on a synthetic SH-2 image."""

    @classmethod
    def setUpClass(cls):
        sys.path.insert(0, os.path.join(ROOT, "tools"))
        import find_tu_bounds as F
        cls.F = F

    def test_pool_block_ends_at_next_function(self):
        """A referenced word outside every function marks the previous TU."""
        import struct
        base = 0x06004000
        # f1 at +0: mov.l @(pool,pc),r2 ; rts ; nop   (pool 4 bytes ahead)
        # pool at +8: word 0x06083F69
        # f2 at +12: rts ; nop
        code = bytearray()
        code += bytes.fromhex("d201")          # mov.l @(0x4,pc),r2
        code += bytes.fromhex("000b")          # rts
        code += bytes.fromhex("0009")          # nop
        code += struct.pack(">I", 0x06083F69)  # the literal
        code += bytes.fromhex("000b0009")      # f2
        binary = bytes(code)
        funcs = [(base, 4, "f1"), (base + 12, 4, "f2")]
        blocks = self.F.pool_blocks(binary, funcs)
        self.assertEqual(len(blocks), 1)
        self.assertEqual(blocks[0]["start"], base + 8)
        self.assertEqual(blocks[0]["end"], base + 12)
        self.assertEqual(blocks[0]["users"], ["f1"])
        tus = self.F.boundaries(binary, funcs, blocks)
        self.assertEqual(len(tus), 2)
        self.assertEqual([t["start"] for t in tus], [base, base + 12])

    def test_no_pool_means_one_unit(self):
        binary = bytes.fromhex("000b0009")
        funcs = [(0x06004000, 4, "f")]
        blocks = self.F.pool_blocks(binary, funcs)
        self.assertEqual(blocks, [])
        tus = self.F.boundaries(binary, funcs, blocks)
        self.assertEqual(len(tus), 1)
        self.assertEqual(tus[0]["size"], 4)

    def test_pool_word_after_rts_is_not_a_load(self):
        """A word that only *decodes* as a pc-relative load is not one.

        This is the bug that produced 67 of the 91 phantom cross-TU loads:
        scanning a symbol's declared extent linearly turns pool data into
        `mov.l @(disp,pc)` instructions.
        """
        import struct
        # rts / nop / <word that decodes as mov.l @(4,pc),r2> / nop
        binary = bytes.fromhex("000b0009") + bytes.fromhex("d2010009")
        funcs = [(0x06004000, 8, "f")]
        info = self.F.analyse(binary, funcs)
        self.assertEqual(info[0x06004000]["loads"], [])
        self.assertEqual(self.F.pool_blocks(binary, funcs, info), [])

    def test_pool_reports_references_separately_from_boundary(self):
        """`referenced_end` is the pool; `end` is where the next TU starts."""
        import struct
        code = bytes.fromhex("d201") + bytes.fromhex("0009")   # load + delay
        code += bytes.fromhex("0009")                          # padding
        code += bytes.fromhex("0009")                          # padding
        code += struct.pack(">I", 0x06083F69)                  # the literal
        code += bytes.fromhex("0009")                          # padding
        code += bytes.fromhex("000b0009")                      # next function
        binary = code.ljust(0x14, b"\0")
        funcs = [(0x06004000, 8, "f1"), (0x06004010, 4, "f2")]
        info = self.F.analyse(binary, funcs)
        blocks = self.F.pool_blocks(binary, funcs, info)
        self.assertEqual(len(blocks), 1)
        self.assertEqual(blocks[0]["start"], 0x06004008)
        self.assertEqual(blocks[0]["referenced_end"], 0x0600400C)
        self.assertEqual(blocks[0]["end"], 0x06004010)

    def test_intermediate_flush_is_not_a_boundary(self):
        """`bra` over a pool to code after it = one function, not two TUs."""
        code = bytearray()
        code += bytes.fromhex("d201")      # 0x00 mov.l @(4,pc),r2 -> 0x08
        code += bytes.fromhex("a003")      # 0x02 bra 0x0C
        code += bytes.fromhex("0009")      # 0x04 delay slot
        code += bytes.fromhex("0009")      # 0x06 padding
        code += bytes.fromhex("06083f69")  # 0x08 the literal
        code += bytes.fromhex("0009")      # 0x0A padding
        code += bytes.fromhex("000b")      # 0x0C rts
        code += bytes.fromhex("0009")      # 0x0E delay slot
        code += bytes.fromhex("000b0009")  # 0x10 next function
        funcs = [(0x06004000, 0x10, "f1"), (0x06004010, 4, "f2")]
        payload = self.F.recover_bytes(bytes(code), funcs)
        # code after the pool (0x0C) is reachable from f1, so no cut at 0x10
        self.assertEqual(len(payload["tus"]), 1)

    def test_delay_slot_ends_the_path(self):
        """`bra` + delay slot must not let the walk run into following data.

        This was the bug that made 5 194 literals look like they sat inside
        code: after the branch the walk kept decoding linearly.
        """
        code = bytearray()
        code += bytes.fromhex("a003")      # 0x00 bra 0x0C
        code += bytes.fromhex("0009")      # 0x02 delay slot
        code += bytes.fromhex("d201")      # 0x04 data that decodes as a load
        code += bytes.fromhex("0009")      # 0x06
        code += bytes.fromhex("0009")      # 0x08
        code += bytes.fromhex("0009")      # 0x0A
        code += bytes.fromhex("000b")      # 0x0C rts
        code += bytes.fromhex("0009")      # 0x0E delay slot
        binary = bytes(code)
        funcs = [(0x06004000, 0x10, "f")]
        info = self.F.analyse(binary, funcs)[0x06004000]
        self.assertIn(0x0600400C, info["reached"])
        self.assertNotIn(0x06004004, info["reached"])
        self.assertEqual(info["loads"], [])

    def test_call_delay_slot_continues_after_the_call(self):
        """`bsr` + slot resumes at +4; only tail transfers end the path."""
        code = bytearray()
        code += bytes.fromhex("b000")      # 0x00 bsr 0x02
        code += bytes.fromhex("0009")      # 0x02 delay slot
        code += bytes.fromhex("e001")      # 0x04 mov #1,r0  (resumes here)
        code += bytes.fromhex("000b")      # 0x06 rts
        code += bytes.fromhex("0009")      # 0x08 delay slot
        funcs = [(0x06004000, 10, "f")]
        info = self.F.analyse(bytes(code), funcs)[0x06004000]
        self.assertIn(0x06004006, info["reached"])

    def test_shared_pool_cluster_merges_tus(self):
        analysis = {
            0x06004000: {"name": "a", "loads": [(0x06004000, 0x06005000)],
                         "reached": set()},
            0x06004100: {"name": "b", "loads": [(0x06004100, 0x06005004)],
                         "reached": set()},
        }
        self.assertEqual(self.F._merge_shared_pools([0x06004100], analysis),
                         [])

    def test_distant_pools_keep_the_cut(self):
        analysis = {
            0x06004000: {"name": "a", "loads": [(0x06004000, 0x06005000)],
                         "reached": set()},
            0x06004100: {"name": "b", "loads": [(0x06004100, 0x06007000)],
                         "reached": set()},
        }
        self.assertEqual(self.F._merge_shared_pools([0x06004100], analysis),
                         [0x06004100])

    def test_recovered_addresses_reads_annotations(self):
        with tempfile.TemporaryDirectory() as tmp:
            os.makedirs(os.path.join(tmp, "a"))
            with open(os.path.join(tmp, "a", "x.c"), "w") as f:
                f.write("// @func 0x06005410 MATCHING\n")
            found = self.F.recovered_addresses(tmp)
            self.assertEqual(found, {0x06005410:
                                     os.path.join(tmp, "a", "x.c")})


class TestVerifyPoolMatch(unittest.TestCase):
    """PC-relative literal-pool verification for multi-function TUs."""

    @classmethod
    def setUpClass(cls):
        sys.path.insert(0, os.path.join(ROOT, "tools"))
        import verify_func as V
        cls.V = V

    def test_matching_pool_literal_passes(self):
        # f at +0: mov.l @(4,pc),r3 ; rts ; nop ; .long 0x060C5548
        text = bytes.fromhex("d301000b00090000060c5548")
        self.assertTrue(
            self.V.pool_literals_match(text[:6], 0, text, 0x06004000,
                                       0x06004000, text))

    def test_differing_pool_literal_fails(self):
        orig = bytes.fromhex("d301000b00090000060c5548")
        ours = bytes.fromhex("d301000b00090000deadbeef")
        self.assertFalse(
            self.V.pool_literals_match(ours[:6], 0, ours, 0x06004000,
                                       0x06004000, orig))

    def test_misaligned_mov_l_parity_fails(self):
        # mov.l @(disp,pc) truncates PC to 4-byte boundary; parity mismatch
        # between object offset and ROM address must not pass.
        text = bytes.fromhex("0009d301000b0009060c5548")
        self.assertFalse(
            self.V.pool_literals_match(text[2:8], 2, text, 0x06004000,
                                       0x06004000, text[2:]))

    def test_relocated_pool_literal_passes_when_symbol_matches(self):
        # mov.l @(0, pc), r0 (0xD000) + rts (0x000B) -> pool at offset 4
        ours = bytes.fromhex("d000 000b 0000 0000")
        orig = bytes.fromhex("d000 000b 0600 406c")
        # Without relocation info it must fail
        self.assertFalse(
            self.V.pool_literals_match(ours[:4], 0, ours, 0x06004000,
                                       0x06004000, orig))
        # With matching relocation at offset 4 -> mkr_main (0x0600406C) it passes
        self.assertTrue(
            self.V.pool_literals_match(ours[:4], 0, ours, 0x06004000,
                                       0x06004000, orig,
                                       relocs={4: "mkr_main"},
                                       sym_addrs={"mkr_main": 0x0600406C}))
        # With mismatched symbol address it must fail
        self.assertFalse(
            self.V.pool_literals_match(ours[:4], 0, ours, 0x06004000,
                                       0x06004000, orig,
                                       relocs={4: "other_fn"},
                                       sym_addrs={"other_fn": 0x06004490}))


class TestGoldenVectors(unittest.TestCase):
    """Golden-vector behavioral tests for pure MATCHING decompiled functions.

    Compiles selected pure C functions from src/ natively with the host C
    compiler (using a 32-bit-width sh2.h shim) and verifies input/output
    vectors with zero game data required.
    """

    @classmethod
    def setUpClass(cls):
        import shutil
        cls.cc = shutil.which("cc") or shutil.which("gcc") or shutil.which("clang")

    def _run_harness(self, sources: list[str], driver_c: str) -> None:
        if not self.cc:
            self.skipTest("no host C compiler available")
        with tempfile.TemporaryDirectory() as tmp:
            # 32-bit-width sh2.h shim so u32/s32 match SH-2 ILP32 layout on LP64 hosts.
            with open(os.path.join(tmp, "sh2.h"), "w") as f:
                f.write(
                    "#ifndef FIREHEARTH_SH2_H\n"
                    "#define FIREHEARTH_SH2_H\n"
                    "#include <stdint.h>\n"
                    "typedef uint8_t  u8;\n"
                    "typedef uint16_t u16;\n"
                    "typedef uint32_t u32;\n"
                    "typedef int8_t   s8;\n"
                    "typedef int16_t  s16;\n"
                    "typedef int32_t  s32;\n"
                    "typedef uint64_t u64;\n"
                    "typedef int64_t  s64;\n"
                    "typedef u8  vu8;\n"
                    "typedef u16 vu16;\n"
                    "typedef u32 vu32;\n"
                    "#endif\n"
                )
            driver = os.path.join(tmp, "driver.c")
            with open(driver, "w") as f:
                f.write(driver_c)
            exe = os.path.join(tmp, "test_bin")
            cmd = [self.cc, "-std=c99", "-ffunction-sections", "-Wl,--gc-sections",
                   "-I", tmp, "-w", driver,
                   *[os.path.join(ROOT, s) for s in sources], "-o", exe]
            comp = subprocess.run(cmd, capture_output=True, text=True)
            self.assertEqual(comp.returncode, 0, comp.stderr)
            run = subprocess.run([exe], capture_output=True, text=True)
            self.assertEqual(run.returncode, 0, run.stdout + run.stderr)

    def test_opposite_direction_lookup_0600d19e(self):
        driver = """
        #include <assert.h>
        #include "sh2.h"
        s32 FUN_060b1ba8(s32 a, s32 b) { (void)a; (void)b; return 0; }
        extern s32 mkr_opposite_dir(s8 dir);
        int main(void) {
            const s32 expected[8] = { 1, 0, 3, 2, 7, 6, 5, 4 };
            for (s8 d = 0; d < 8; d++) {
                s32 opp = mkr_opposite_dir(d);
                assert(opp == expected[d]);
                assert(mkr_opposite_dir((s8)opp) == d);
            }
            return 0;
        }
        """
        self._run_harness(["src/core/tu/tu_0600d01c.c"], driver)

    def test_2d_euler_physics_step_0600f81c_and_0600f82e(self):
        driver = """
        #include <assert.h>
        #include "sh2.h"
        typedef struct {
            s32 f00, f04, x, y, f10, vx, vy, f1c, ax, ay;
        } Phys;
        extern void mkr_phys_apply_vel(u8 *p);
        extern void mkr_phys_euler_step(Phys *p);
        int main(void) {
            Phys p = { 0, 0, 100, -50, 0, 10, -5, 0, 2, -3 };
            mkr_phys_apply_vel((u8 *)&p);
            assert(p.x == 110 && p.y == -55);
            assert(p.vx == 10 && p.vy == -5);

            mkr_phys_euler_step(&p);
            assert(p.vx == 12 && p.vy == -8);
            assert(p.x == 122 && p.y == -63);

            mkr_phys_euler_step(&p);
            assert(p.vx == 14 && p.vy == -11);
            assert(p.x == 136 && p.y == -74);
            return 0;
        }
        """
        self._run_harness(["src/core/tu/tu_0600f802.c"], driver)

    def test_object_field_helpers_060bb394_060bab54_0600cb8a(self):
        driver = """
        #include <assert.h>
        #include <string.h>
        #include "sh2.h"
        typedef struct { u32 f00, f04, f08, f0c, f10, f14; } ObjSwap;
        typedef struct { u8 pad[93]; s8 f5d; } SubFlag;
        typedef struct { u8 pad[108]; SubFlag *f6c; } ObjFlag;
        extern void FUN_060bb394(u32 *p, u32 a, u32 b, u32 c);
        extern u32  FUN_060bab54(ObjSwap *o, u32 value);
        extern s32  FUN_0600cb8a(ObjFlag *o);
        int main(void) {
            u32 buf[16];
            memset(buf, 0xAA, sizeof(buf));
            FUN_060bb394(buf, 0x11111111u, 0x22222222u, 0x33333333u);
            assert(buf[0] == 0x11111111u);
            assert(buf[1] == 0x22222222u);
            assert(buf[2] == 0u);
            assert(buf[11] == 0x33333333u);
            assert(buf[3] == 0xAAAAAAAAu);

            ObjSwap sw = { 0, 0, 0, 0, 0, 0x12345678u };
            assert(FUN_060bab54(&sw, 0xCAFEBABEu) == 0x12345678u);
            assert(sw.f14 == 0xCAFEBABEu);

            ObjFlag fl;
            SubFlag sub;
            memset(&fl, 0, sizeof(fl));
            memset(&sub, 0, sizeof(sub));
            assert(FUN_0600cb8a(&fl) == 0);
            fl.f6c = &sub;
            sub.f5d = 0x00;
            assert(FUN_0600cb8a(&fl) == 0);
            sub.f5d = 0x55;
            assert(FUN_0600cb8a(&fl) == 1);
            sub.f5d = (s8)0xFE;
            assert(FUN_0600cb8a(&fl) == 0);
            return 0;
        }
        """
        self._run_harness([
            "src/core/tu/tu_060bb378.c",
            "src/core/tu/tu_060baaf4.c",
            "src/core/tu/tu_0600c560.c",
        ], driver)

    def test_string_and_range_matchers_06056334_06017a20_06017d86_060b1bc4(self):
        driver = """
        #include <assert.h>
        #include <string.h>
        #include "sh2.h"
        extern char *mkr_strcat(char *dst, const char *src);
        extern s32   FUN_06017a20(s32 v);
        extern u32   FUN_06017d86(u32 v);
        extern s32   FUN_060b1bc4(s32 x);
        int main(void) {
            char buf[32] = "Fire";
            assert(mkr_strcat(buf, "Hearth") == buf);
            assert(strcmp(buf, "FireHearth") == 0);

            assert(FUN_06017a20(8) == 1);
            assert(FUN_06017a20(16) == 1);
            assert(FUN_06017a20(23) == 1);
            assert(FUN_06017a20(15) == 0);
            assert(FUN_06017a20(24) == 0);

            assert(FUN_06017d86(0x0F000018u) == 1);
            assert(FUN_06017d86(0x0F00001Fu) == 1);
            assert(FUN_06017d86(0x0F000017u) == 0);
            assert(FUN_06017d86(0x0E000018u) == 0);

            assert(FUN_060b1bc4(0x00030000) == 3);
            assert(FUN_060b1bc4((s32)0xFFFE0000u) == -2);
            return 0;
        }
        """
        self._run_harness([
            "src/core/batch_09/FUN_06056334.c",
            "src/core/tu/tu_06017a20.c",
            "src/core/tu/tu_060b1b94.c",
        ], driver)

    def test_newly_matched_pure_helpers_0601bbe8_0601deec_060b38d4(self):
        driver = """
        #include <assert.h>
        #include <string.h>
        #include "sh2.h"
        typedef struct { s32 pad[10]; s32 f_28; s32 f_2c; } ObjClamp;
        typedef struct { u8 pad[16]; s8 f_10; s8 f_11; } ObjFlags;
        extern void FUN_0601bbe8(ObjClamp *a0);
        extern s32  FUN_0601deec(ObjFlags *o);
        extern u32  FUN_060b38d4(s8 value);
        int main(void) {
            ObjClamp c;
            memset(&c, 0, sizeof(c));
            c.f_28 = 5; c.f_2c = 12;
            FUN_0601bbe8(&c);
            assert(c.f_28 == 12 && c.f_2c == 12);

            c.f_28 = -7; c.f_2c = 0;
            FUN_0601bbe8(&c);
            assert(c.f_28 == -7 && c.f_2c == -7);

            c.f_28 = 3; c.f_2c = -2;
            FUN_0601bbe8(&c);
            assert(c.f_28 == 3 && c.f_2c == -2);

            ObjFlags fl;
            memset(&fl, 0, sizeof(fl));
            assert(FUN_0601deec(&fl) == 1);
            fl.f_10 = 1;
            assert(FUN_0601deec(&fl) == 0);
            fl.f_10 = 0; fl.f_11 = -1;
            assert(FUN_0601deec(&fl) == 0);

            assert(FUN_060b38d4(0) == 0);
            assert(FUN_060b38d4(15) == 15);
            assert(FUN_060b38d4(-1) == 17);
            assert(FUN_060b38d4(-5) == 21);
            return 0;
        }
        """
        self._run_harness([
            "src/core/tu/tu_0601bbe8.c",
            "src/core/tu/tu_0601deec.c",
            "src/core/tu/tu_060b38d4.c",
        ], driver)


class TestTraceMame(unittest.TestCase):
    """MAME PC-trace seeding and static Gate 2 gap auditor (no BIOS/game data)."""

    @classmethod
    def setUpClass(cls):
        sys.path.insert(0, os.path.join(ROOT, "tools"))
        import trace_mame as TM
        cls.TM = TM

    def test_find_unseeded_pcs_clusters_adjacent_addresses(self):
        syms = [(0x06004000, "_start", 0x40), (0x06004200, "f2", 0x20)]
        pcs = [
            0x06004010,  # covered by _start
            0x06004080,  # unseeded cluster 1
            0x06004084,
            0x0600408A,
            0x06004120,  # unseeded cluster 2
            0x06004204,  # covered by f2
        ]
        entries = self.TM.find_unseeded_pcs(pcs, syms, cluster_gap=0x10)
        self.assertEqual(entries, [0x06004080, 0x06004120])

    def test_scan_prologues_detects_sh2_sts_pr_and_rts(self):
        # sts.l pr,@-r15 (4F22) + nop (0009) + lds.l @r15+,pr (4F26) + rts (000B) + nop (0009)
        code = bytes.fromhex("000900094f2200094f26000b0009")
        hits = self.TM.scan_prologues(code, 0x06010000)
        self.assertEqual(hits, [0x06010004])

    def test_seed_cli_dry_run_and_apply(self):
        with tempfile.TemporaryDirectory() as tmp:
            syms = os.path.join(tmp, "symbols.txt")
            with open(syms, "w") as f:
                f.write("0x06004000 f _start 0x20\n")
            trace = os.path.join(tmp, "pcs.txt")
            with open(trace, "w") as f:
                f.write("# comment\n0x06004004\n0x06004100\n0x06004104\n")
            res = run_tool("trace_mame.py", "seed", "--trace", trace,
                           "--symbols", syms, "--apply")
            self.assertEqual(res.returncode, 0, res.stderr)
            self.assertIn("unseeded  : 1", res.stdout)
            with open(syms) as f:
                text = f.read()
            self.assertIn("0x06004100 f FUN_06004100", text)

    def test_scan_pointer_candidates_finds_table_referenced_prologue(self):
        import struct
        base = 0x06004000
        # +0x00: covered func (8B)
        # +0x08: pointer table referencing 0x06004010
        # +0x10: unseeded func: sts.l pr,@-r15; lds.l @r15+,pr; rts; nop
        buf = bytearray(0x20)
        buf[0x00:0x04] = bytes.fromhex("000b0009")
        struct.pack_into(">I", buf, 0x08, base + 0x10)
        buf[0x10:0x18] = bytes.fromhex("4f224f26000b0009")
        syms = [(base, "_start", 0x08)]
        cands = self.TM.scan_pointer_candidates(bytes(buf), syms, base=base)
        self.assertEqual(cands, [base + 0x10])


class TestSaturnOracle(unittest.TestCase):
    """Headless Saturn dynamic oracle config and checks (no game data)."""

    @classmethod
    def setUpClass(cls):
        sys.path.insert(0, os.path.join(ROOT, "tools"))
        import saturn_oracle as SO
        cls.SO = SO

    def test_headless_config_uses_null_drivers_and_uncompressed_state(self):
        cfg = self.SO.build_retroarch_config("/tmp/sys", "/tmp/states")
        self.assertIn('video_driver = "null"', cfg)
        self.assertIn('audio_driver = "null"', cfg)
        self.assertIn('savestate_auto_save = "true"', cfg)
        self.assertIn('savestate_file_compression = "false"', cfg)
        self.assertIn('system_directory = "/tmp/sys"', cfg)

    def test_patch_track_prefix_splices_boot_exec_without_touching_source(self):
        import test_rebuilt_boot as TRB
        with tempfile.TemporaryDirectory() as tmp:
            fx = fixture.write_fixture(os.path.join(tmp, "img"), "mode1_2352")
            new_exec = os.path.join(tmp, "rebuilt.bin")
            payload = b"\x00\x0b\x00\x09" * 8
            with open(new_exec, "wb") as f:
                f.write(payload)
            out_bin = os.path.join(tmp, "patched.bin")
            cue = TRB.patch_track_prefix(fx["disc"], new_exec, out_bin, prefix_sectors=64)
            self.assertTrue(os.path.exists(cue))
            track, _ = saturn_disc.open_disc(cue)
            try:
                iso = saturn_disc.Iso9660(track)
                _, rec = saturn_disc.find_boot_executable(iso)
                read_back = iso.read_extent(rec["extent"], len(payload))
                self.assertEqual(read_back, payload)
            finally:
                track.close()


class TestBootableRelocationAndDiscPatch(unittest.TestCase):
    """Unit tests for tools/relocate_bootable.py and tools/patch_disc.py."""

    @classmethod
    def setUpClass(cls):
        sys.path.insert(0, os.path.join(ROOT, "tools"))
        import relocate_bootable as RB
        import patch_disc as PD
        cls.RB = RB
        cls.PD = PD

    def test_build_relocation_map_includes_symbols_and_unlisted_fun_helpers(self):
        retail_syms = {0x0600406C: "mkr_main", 0x060BBCC4: "FUN_060bbcc4"}
        elf_syms = {
            "mkr_main": 0x06013800,
            "FUN_060bbcc4": 0x0603D000,
            "FUN_060bbef0": 0x0603D200,  # unlisted helper
            "unrelated_sym": 0x06040000,
        }
        reloc = self.RB.build_relocation_map(retail_syms, elf_syms)
        self.assertEqual(reloc[0x0600406C], 0x06013800)
        self.assertEqual(reloc[0x060BBCC4], 0x0603D000)
        self.assertEqual(reloc[0x060BBEF0], 0x0603D200)
        self.assertNotIn(0x06040000, reloc)

    def test_assemble_bootable_splices_and_relocates_rodata_and_data(self):
        import struct
        base = self.RB.BASE_ADDR
        ro_off = self.RB.RODATA_START - base
        data_off = self.RB.DATA_START - base
        retail = bytearray(data_off + 0x100)
        # Put a retail pointer in .rodata and one in .data
        struct.pack_into(">I", retail, ro_off + 0x10, 0x060189FE)
        struct.pack_into(">I", retail, data_off + 0x20, 0x060BBEF0)
        # Non-matching word must remain untouched
        struct.pack_into(">I", retail, ro_off + 0x14, 0xDEADBEEF)

        rebuilt = b"\x00\x09" * 32
        reloc_map = {0x060189FE: 0x06021110, 0x060BBEF0: 0x0603E444}
        out, ro_cnt, data_cnt = self.RB.assemble_bootable(rebuilt, bytes(retail), reloc_map)

        self.assertEqual(ro_cnt, 1)
        self.assertEqual(data_cnt, 1)
        self.assertEqual(bytes(out[: len(rebuilt)]), rebuilt)
        self.assertEqual(struct.unpack_from(">I", out, ro_off + 0x10)[0], 0x06021110)
        self.assertEqual(struct.unpack_from(">I", out, ro_off + 0x14)[0], 0xDEADBEEF)
        self.assertEqual(struct.unpack_from(">I", out, data_off + 0x20)[0], 0x0603E444)

    def test_patch_full_disc_replaces_boot_exec_on_synthetic_disc(self):
        from pathlib import Path
        with tempfile.TemporaryDirectory() as tmp:
            fx = fixture.write_fixture(os.path.join(tmp, "img"), "mode1_2352")
            boot_bin = Path(tmp) / "1ST_READ_BOOTABLE.BIN"
            payload = b"\x4f\x22\x00\x0b\x00\x09\x00\x09" * 4
            boot_bin.write_bytes(payload)
            out_dir = Path(tmp) / "patched"
            cue_out = self.PD.patch_full_disc(Path(fx["disc"]), boot_bin, out_dir)
            self.assertTrue(cue_out.is_file())
            track, _ = saturn_disc.open_disc(str(cue_out))
            try:
                iso = saturn_disc.Iso9660(track)
                _, rec = saturn_disc.find_boot_executable(iso)
                self.assertEqual(iso.read_extent(rec["extent"], len(payload)), payload)
            finally:
                track.close()


if __name__ == "__main__":
    unittest.main(verbosity=2)
