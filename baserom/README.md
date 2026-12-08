# baserom/ — user-supplied material (NEVER committed)

Put your own dump of **Magic Knight Rayearth** (Sega Saturn) here:

```
baserom/
├── my_game.cue         # optional, if your dump is cue+bin
├── my_game.bin
└── usa/                # created by `make extract`
    ├── IP.BIN
    ├── 1ST_READ.BIN
    └── extract.json
```

Steps:

```bash
make versions                                   # usa | japan | undub
make extract DISC=baserom/my_game.cue VERSION=usa
make check   VERSION=usa
```

Bare `.iso` and `.bin` files also work; the geometry is detected and
validated against the *Primary Volume Descriptor*.

Rules:

- **Never** `git add` anything inside `baserom/`: `.gitignore` excludes
  everything except this README.
- This project does not download ROMs; the dump must be yours.
- `make extract` checks the executable's SHA-256 against
  `config/versions.json` and **fails** if the disc is not the expected
  build, so a corrupt or wrong-region dump cannot contaminate the analysis.
- `1ST_READ.BIN` is the project's canonical name; on the disc the file is
  called `0`. The real name is kept in `extract.json`.
- Which build to play and which to decompile:
  [`../docs/VERSIONS.md`](../docs/VERSIONS.md).
