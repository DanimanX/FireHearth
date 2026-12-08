# baserom/ — material del usuario (NO se versiona)

Coloca aquí tu propio volcado de **Magic Knight Rayearth** (Sega Saturn):

```
baserom/
├── mkr.cue          # opcional, si tu volcado es cue+bin
├── mkr.bin          # pista de datos (MODE1/2352, MODE1/2048 o MODE2/2352)
├── IP.BIN           # generado por `make extract`
└── 1ST_READ.BIN     # generado por `make extract`
```

Pasos:

```bash
make extract DISC=baserom/mkr.cue   # o DISC=baserom/mkr.iso
make check
```

Reglas:

- **Nunca** hagas `git add` de nada dentro de `baserom/`: `.gitignore`
  excluye todo menos este README y `.gitkeep`.
- No se descargan ROMs desde este proyecto; el volcado debe ser tuyo.
- `make check` imprime el SHA-256; guárdalo en tus notas para fijar la
  versión exacta (JP 1995 / US 1996) con la que trabajas.
