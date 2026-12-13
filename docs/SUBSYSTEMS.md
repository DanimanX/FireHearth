# FireHearth Subsystem Map (`1ST_READ.BIN`, USA)

This document catalogs the major software subsystems of **Magic Knight Rayearth**
(Sega Saturn USA `1ST_READ.BIN`, loaded at `0x06004000`, `835 584` bytes),
derived from hardware MMIO register references (`docs/SATURN_HW_MAP.md`),
Ghidra symbol ranges (`config/symbols.txt`), and recovered translation units
(`config/splits.txt`, `src/core/tu/`).

---

## 1. High-Level Binary Layout

| Address Range | Size | Functions | Role |
|---|---:|---:|---|
| `0x06004000`–`0x060054F4` | ~5 KB | ~30 | Boot entry (`_start`), SH-2 cache/VBR/interrupt setup, early HW init, core utility TUs |
| `0x060054F4`–`0x060265FF` | ~132 KB | ~460 | Game engine: main loop, entities, 2D Euler physics, collision, camera, map/event logic |
| `0x06026600`–`0x0602BBFF` | ~22 KB | ~80 | VDP2 background layers, tilemaps, scroll registers, CRAM palettes |
| `0x0602BC00`–`0x0602E500` | ~10 KB | ~45 | SCSP audio driver interface & sound command queue |
| `0x0602E500`–`0x060567D6` | ~161 KB | ~241 | VDP1 sprite/command list builders, SMPC input/UI, menus, battle/stage logic |
| `0x06056800`–`0x060A9B00` | ~341 KB | 2 | Read-only game data, lookup tables, scripts, and static assets |
| `0x060A9B10`–`0x060BFBAA` | ~90 KB | 427 | Linked Sega Saturn SDK libraries (SCU/DMA, SMPC, CDC/GFS CD Block, SCSP, SH-2 runtime) |

---

## 2. Hardware Subsystems (Verified by MMIO References)

### Boot & SH-2 On-Chip Peripherals (`0xFFFFFE00`–`0xFFFFFFFF`, 47 files)
- **Entry point:** `0x06004000` (`_start`, `src/core/batch_16/FUN_06004000.c`)
- **Assembly control-register helpers:** `src/boot/sh2_ctrl.s` (`get_sr`, `set_sr`, `get_vbr`, `get_imask`, `set_imask` + aliases)
- **Key routines:** `FUN_06004000`, `FUN_0600406c`, `FUN_060044a8`, `FUN_06004708`, `FUN_060048b0`, `FUN_06004f08`, and SH-2 divider/DMA/SCI helpers at `0x060B1BA8` and `0x060BDA8C`–`0x060BDACE`.

### VDP1 Sprite / Polygon Processor (`0x25C00000`–`0x25D00016`, 15 files)
- **Game rendering:** `FUN_06008958`, `FUN_0600956c`, `FUN_0600e740`, `FUN_0602dec0`, `FUN_0602e14c`, `FUN_060304d0`, `FUN_0603ed24`, `FUN_0603f2d4`, `FUN_06041408`.
- **SDK/library layer:** `FUN_060aec94`, `FUN_060af224`, `FUN_060b79f6`.

### VDP2 Background & Palette Processor (`0x25E00000`–`0x25F8011E`, 24 files)
- **Early init:** `FUN_06004af6`, `FUN_06004b74`, `FUN_06007bbc`.
- **Tilemap / scroll / CRAM management:** `tu_06026614.c`, `FUN_06026688`, `FUN_06026d16`, `FUN_06026d64`, `FUN_06027354`, `FUN_06027754`, `FUN_06027a4e`, `FUN_06036a86`, `FUN_06036aae`.

### SCSP Sound Processor (`0x25A00000`–`0x25B00FFF`, 16 files)
- **Game sound interface:** `FUN_0602bc70`, `FUN_0602bf8e`, `FUN_0602c346`, `tu_0602c818.c`, `FUN_0602c920`, `FUN_0602ce70`, `FUN_0602d316`, `FUN_0603c72c`.
- **Library layer:** `FUN_060a9b60`, `FUN_060bf410`, `FUN_060bf426`, `FUN_060bf7d8`.

### CD Block / CDC / GFS (`0x25890000`–`0x2589002C`, 9 files)
- **Cluster:** `0x060B7808`–`0x060BD810` (`tu_060b7808.c`, `FUN_060b783c`, `FUN_060b7878`, `FUN_060b791c`, `FUN_060b79c4`, `FUN_060b79f6`, `FUN_060b7a24`, `FUN_060bb144`, `FUN_060bd810`).

### SCU (DMA / Interrupt Controller, `0x25FE0000`–`0x25FE00CC`, 2 files)
- **Library layer:** `FUN_060a9b60`, `FUN_060b5bc4`.

### SMPC (System Manager & Peripheral Control, `0x20100000`–`0x2010007F`, 16 files)
- **Game input & control:** `FUN_06031064`, `FUN_06031220`, `FUN_060313be`, `FUN_06031462`, `FUN_06036864`, `FUN_06043650`, `FUN_06044888`, `FUN_060542c4`, `FUN_06055620`, `FUN_06055fd4`.
- **SDK peripheral library:** `FUN_060aa700`, `FUN_060aa840`, `0x060AA700`–`0x060B28D0`.

---

## 3. Physics, Math & Verified Pure Helpers

- `0x0600406C` / `0x060044A8` / `0x06004708` / `0x060048B0` / `0x06004C60` (`mkr_main` / `mkr_soft_reset` / `sys_push_vblank_handlers` / `sys_pop_vblank_handlers` / `sys_init_hardware`): main boot init & top-level state loop, soft-reset/BIOS exec, V-blank-IN/OUT handler stack, and hardware/heap/interrupt initialization.
- `0x06004AF6` / `0x06004B74` (`vdp2_enable_display` / `vdp2_disable_display`): sets/clears VDP2 `TVMD` (`0x25F80000`) DISP bit 15 and mirrors to `0x060C262C`.
- `0x0600D19E` (`mkr_opposite_dir`, `src/core/tu/tu_0600d01c.c`, `MATCHING`): 8-way opposite direction lookup (`0<->1`, `2<->3`, `4<->7`, `5<->6`).
- `0x0600F81C` / `0x0600F82E` (`mkr_phys_apply_vel` / `mkr_phys_euler_step`, `src/core/tu/tu_0600f802.c`, `MATCHING`): 2D position/velocity/acceleration Euler physics step.
- `0x06006664` / `0x060066BA` / `0x06006706` (`mkr_malloc` / `mkr_realloc` / `mkr_free`, `src/core/tu/tu_06006648.c`): K&R heap allocator.
- `0x0602C6F4` / `0x0602C7CE` (`scsp_cmd_dispatch` / `scsp_cmd_flush`, `src/core/tu/tu_0602c6f4.c`, 100% `MATCHING` TU): SCSP sound command dispatch & flush.
- `0x06031064` (`smpc_bup_init`, `src/core/tu/tu_06031064.c`): SMPC / Backup RAM initialization.
- `0x06056334` / `0x0605638C` / `0x060564AC` (`mkr_strcat` `MATCHING` / `mkr_strncmp` / `mkr_strcpy`): standard C string routines.
- `0x060B0C30` (`vdp1_vram_alloc`, `src/core/tu/tu_060b0c30.c`): SBL best-fit VDP1 VRAM allocator.
- `0x060B21E0` / `0x060B21E6` (`mkr_rand_seed` / `mkr_rand_next`, `src/core/tu/tu_060b21e0.c`, 100% `MATCHING` TU): 32-bit LCG PRNG (`seed = seed * 5 + 0x3573`).
- `0x060B4814` / `0x060B48C4` / `0x060B4954` / `0x060B4B4C` / `0x060B4BB6` (`gfs_name_to_id` / `gfs_open` / `gfs_close` / `gfs_get_file_info` / `gfs_load`): Sega Saturn `libgfs` CD filesystem API.
- `0x060B783C` / `0x060B784E` (`cdc_wait_hirq` / `cdc_clr_hirq`, `src/core/tu/tu_060b783c.c`): Sega CDC CD-Block HIRQ wait/clear helpers.
- Golden-vector behavioral tests for pure `MATCHING` helpers live in `tests/run_tests.py` (`TestGoldenVectors`).

---

## 4. Dynamic Tracing & Unseeded Code Gaps (Gate 2)

Static Ghidra analysis covers `1 285` functions (`200 766` B). Running
`make audit-gate2` (`tools/trace_mame.py audit-gate2`) classifies all gaps in
`1ST_READ.BIN` and identifies `947` candidate SH-2 `sts.l pr,@-r15` prologues
inside pointer-invoked state/callback tables (largest gaps:
`0x0604A6EC..0x0604CDFC` and `0x0602E506..0x0603049C`).

Running `python3 tools/trace_mame.py scan-ptrs --out config/unseeded_candidates.txt`
cross-references 32-bit big-endian pointers embedded in the binary against those
uncovered gaps, statically identifying **659 pointer-referenced unseeded SH-2
function prologues** (`config/unseeded_candidates.txt`) ready for Ghidra
re-seeding without needing a BIOS.

When a user-supplied Sega Saturn BIOS (`saturn.zip`) is present in MAME's
rompath (`make trace-check`), `tools/mame_trace.lua` and
`tools/trace_mame.py seed` capture executed SH-2 PCs and append newly
discovered function entry points to `config/symbols.txt`.

---

## 5. Disc Filesystem & Overlays (USA ISO9660)

Inspecting the USA disc (`T-12706H`, `4 023` files across `66` top-level
directories including `STAGE00`–`STAGE81`, `OBJECT`, `DIARY`, `SOUND`,
`CINEPAK`, `ADV`, `ENDING`) reveals the following executable / overlay layout:

- **`0` (`1ST_READ.BIN`, `835 584` B):** Main SH-2 boot executable (loaded at `0x06004000`, current FireHearth target).
- **`OL00.BIN`–`OL15.BIN` (`16` files, `98 304` B = `0x18000` B each):** Stage/subsystem overlays loaded dynamically at runtime.
- **`SDDRVS.BIN` (`20 482` B):** Sega Saturn SCSP MC68000 sound driver.
- **`SUNOB.OVL` (`27 452 888` B):** Cinepak video/overlay asset (identical size to `CINEPAK/GAME_00.CPK`).

---

## 6. Compiler & Library Forensics

- **SDK libraries linked at `0x060A9B10`–`0x060BFBAA`:** Sega Saturn Basic
  Library (SBL) modules including `SPR2` (19 `SP2*` symbols left in the binary,
  detected by `tools/version_signatures.py`), `CDC` (`CDC_GetHirqMsk`), and
  `GFS` (`libgfs`).
- **Hitachi SHC 5.0r32 vs retail SHC:** Under `-optimize=1 -speed`, SHC 5.0r32
  reproduces 67+ functions byte-for-byte (including multi-function shared pools
  such as `tu_060b21e0.c`), while occasionally differing from retail's exact
  SHC release on peephole coalescing (`mov.l @r4,r4; mov r4,r0` -> `mov.l @r4,r0`),
  `cmp/pl` folding, `jsr` delay-slot filling, and adjacent independent
  instruction scheduling.

## Party table (confirmed 2026-12-13)

Three 10-byte records at `0x060BFC4A + 10 * k` (`k` = 0 Hikaru, 1 Umi, 2 Fuu), signed
bytes: `+1` HP max, `+2` HP, `+3` MP max, `+4` MP (`FUN_0601d0b8` / `FUN_0601d138` clamp
HP and MP to 0..max). `0x060BFC30` is the knight being played (`FUN_0601d198` copies her
record into the HUD mirrors at `0x060A48C8..0x060A48CE` and `0x060A48D6..0x060A48DC`);
Further record bytes: `+5` ability flags (bit 1 gates the magic charge in
`FUN_060163da`), `+6` spells learned (0..3: the menu cursor reaches Magic orb n only if
n <= this, `FUN_0603b2f6`; with 3 the orbs show the knight's spell icons), `+7` the spell
selected in the Magic row (0..2, set by `FUN_0603a9ae`, cast by `FUN_0601638a` /
`FUN_06016724`), `+7` is written by the game when a spell is picked in the Magic row with the pad (checked:
Flaming Shock picked → `+7` = 1, and the field HUD shows its icon), `+8` checked before the menu's restore items (`FUN_0603c754`). Spell MP
costs: `0x0605DA88 + 9 * k + 3 * s` (`FUN_06017fdc` checks, `FUN_06018014` takes them; USA
disc: Hikaru 2/3/10, Umi 2/3/3, Fuu 3/2/6). `0x060BFC68` is the gem count, clamped to 999 and mirrored at `0x060A48C6`
(`FUN_0601cf8c`). Checked on the USA disc by writing each byte in a save state and
watching the in-game HP/MP gauges and portrait change; all three start at 3/3 HP, 3/3 MP.
The community's USA Action Replay codes write the same bytes (Unlimited HP/MP: Hikaru
`0x060BFC4B..4E`, Umi `0x060BFC55..58`, Fuu `0x060BFC5F..62`; Unlimited Jewels `0x060BFC68`).

### Casting magic in the field (confirmed 2026-12-13)

- Game pad word `0x060A13D0` (held) / `0x060A13D2` (pressed); bits seen on the USA disc:
  Up `0x0001`, B `0x0010`, C `0x0020`, A `0x0040`, Z `0x0100`, Y `0x0200`, X `0x0400`,
  R `0x0800`, L `0x1000`. The default action masks (`FUN_06005e20`) are `0x060BFBBC` = A
  (attack), `0x060BFBBE` = C (cast the selected spell, `FUN_06016296` → `FUN_0601638a`),
  `0x060BFBC2` = X (held 10 frames: the magic charge in `FUN_060163da`).
- `FUN_06027f50(stage)` decides whether magic works in a stage: it returns 0 when event flag
  `0x3D7` is set, otherwise byte `+0x1F` of the stage's 52-byte entry at `0x06068B1C`
  (stages 0..9: 0 0 0 0 2 0 0 1 1 0). The C cast is also refused in stage 7
  (`G_060BFBCC == 7`). This is why nothing can be cast in Tokyo Tower (stage 1).
- Checked: after a warp to stage 8, a Cephiro forest (`0x060BFBCC` = 8, map substate
  `0x060A141C` = 4), with Hikaru given 1 spell (`+6` = 1), pressing C casts Fire Arrow on screen.
  The game drops her MP from 3 to 1 in one frame, which is spell 0's cost. The bezel's
  `TelemetryReader`, run over the per-frame RAM dumps, reports `casting = 0`, `cast_spell = 0`
  from that frame on. The learned count itself was still poked, because the warp skips
  the scene where the story teaches the spell.

### Spells learned per stage (confirmed 2026-12-13)

`FUN_0601cd1c` sets up the party when gameplay starts (`FUN_060054f4`, mode 2, sub-state 0).
On a new game it copies `0x0605E066 + 7 * k`. With the developers' debug flag
`0x060BFBB8` set, it instead copies a per-stage preset at `0x0605DD84 + 9 * stage`, 3 bytes per
knight, bit fields MSB first: `+0` level (2 bits) and HP (5), `+1` MP (4) and record `+5`
flags (3), `+2` record `+6` spells learned (2). `+7` is cleared. The same flag also turns on the
`Start`+`B` / `Start`+`A` debug toggles in `FUN_06005b24`. Spells learned by stage (Hikaru/Umi/Fuu): stages 1–4
0/0/0, 5 and 7 1/0/0, 8–10 1/1/1, 6 2/2/2, 11 2/3/2, 12 3/3/3.

Checked without poking the party: from a save state in the opening movie, write only
`0x060BFBB8` = 1 and stage `0x060BFBCC` = 8. The game starts in the Cephiro forest and writes
`+6` = 1 for all three knights (record bytes `00 03 03 03 03 00 01 00 00 00`). Pressing C
casts Fire Arrow. MP goes 3 → 1 in one frame, and the bezel's `TelemetryReader` reports
`spells = 1`, `casting = 0`, `cast_spell = 0`.
