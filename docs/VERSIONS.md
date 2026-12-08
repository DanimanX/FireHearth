# Disc versions

Magic Knight Rayearth shipped twice, and a fan patch is also in circulation.
The project handles all three but **decompiles a single binary**.

| `VERSION` | Disc | Product | Area | Executable SHA-256 |
|---|---|---|---|---|
| `usa` | USA — Working Designs, 1998-11-03 | `T-12706H` | `U` | `a3965f13…4e6da` |
| `japan` | Japan — Sega, 1995-08-02 | `GS-9018` | `JT` | `f470ea85…fbe5442` |
| `undub` | Undub — JP voices, EN text, region-free | `T-12706H` | `JTUBKAEL` | `a3965f13…4e6da` |

Full table and complete hashes: [`config/versions.json`](../config/versions.json).

## 1. The undub shares its executable with USA

All three dumps were compared file by file. Measured result:

- `undub` and `usa` have the **same** boot file, byte for byte
  (`a3965f13…`, 835 584 bytes). The undub changes no code.
- They differ only in:
  - `IP.BIN` (region-free patch: areas `JTUBKAEL` instead of `U`),
  - 267 `.ADP` (voice),
  - 35 `.CPK` (Cinepak with audio),
  - 14 `.SND`,
  - `CDDA1` (audio track),
  - `STAGE05/ST05.BIN` and `STAGE40/ST40.BIN`, with 482 and 11 differing
    bytes respectively, all after `0x7C000`; the first `0x1000` bytes are
    identical, so it is not code.
- The remaining 3 498 common files are identical.

Practical consequence: **`usa` and `undub` are the same decompilation
target**. A `MATCHING` verified against `usa` holds for the undub, and the
undub's Japanese voices do not affect static analysis.

`japan` is a different build (different product, date, `IP.BIN` and
executable). It needs its own `config/symbols.txt`; do not mix them.

## 2. Which version to use for what

| Use | Version |
|---|---|
| Play with Japanese voices and English text | `undub` |
| Decompile and verify `MATCHING` | `usa` (identical to the undub) |
| Compare the localisation (text/cutscenes) | `japan` vs `usa` |
| Run on PAL or JP hardware/emulators | `undub` (region-free) |

The user decides. The tooling downloads nothing: it asks for your own dump in
`baserom/` (`.cue`, `.iso` or `.bin`).

## 3. Usage

```bash
make versions                                   # list known versions
make extract DISC=baserom/my_game.cue VERSION=usa
make check   VERSION=usa
make extract DISC=baserom/my_game.cue VERSION=undub
make check   VERSION=undub                      # reports "shares with usa"
```

`--version auto` (what `make extract` does by default) reads `IP.BIN` and
infers the version from its area codes, falling back to the product number.
If the disc is not in the table, the extractor fails instead of guessing.

Each extraction writes:

```
baserom/<version>/
├── IP.BIN          system area (sectors 0..15)
├── 1ST_READ.BIN    boot executable
└── extract.json    provenance: disc, version, real ISO name, hashes
```

`1ST_READ.BIN` is the **project's canonical name**: on these discs the file
is called `0` in ISO9660 (see [`DISC_FORMAT.md`](DISC_FORMAT.md)). The real
name is recorded in `extract.json` and in the extractor's output.

## 4. Adding a new version

1. Extract the disc with `--version auto`; if that fails, it is not in the
   table.
2. Add an entry to `config/versions.json` with `product`, `area_codes`,
   `iso_name`, `exec_size`, `exec_sha256` and `ip_sha256`.
3. `make check VERSION=<new>` must report `exec hash : MATCH`.
4. If the executable matches one already known, set `same_exec_as` and do
   not duplicate symbols.
