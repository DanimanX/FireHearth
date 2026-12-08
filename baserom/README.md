# baserom/ — material del usuario (NO se versiona)

Coloca aquí tu propio volcado de **Magic Knight Rayearth** (Sega Saturn):

```
baserom/
├── mi_juego.cue        # opcional, si tu volcado es cue+bin
├── mi_juego.bin
└── usa/                # generado por `make extract`
    ├── IP.BIN
    ├── 1ST_READ.BIN
    └── extract.json
```

Pasos:

```bash
make versions                                    # usa | japan | undub
make extract DISC=baserom/mi_juego.cue VERSION=usa
make check   VERSION=usa
```

También acepta `.iso` y `.bin` sueltos; la geometría se detecta y se valida
contra el *Primary Volume Descriptor*.

Reglas:

- **Nunca** hagas `git add` de nada dentro de `baserom/`: `.gitignore`
  excluye todo menos este README.
- No se descargan ROMs desde este proyecto; el volcado debe ser tuyo.
- `make extract` verifica el SHA-256 del ejecutable contra
  `config/versions.json` y **falla** si el disco no es el build esperado.
  Así un volcado corrupto o de otra región no contamina el análisis.
- `1ST_READ.BIN` es el nombre canónico del proyecto; en el disco el fichero
  se llama `0`. El nombre real queda en `extract.json`.
- Qué build usar para jugar y cuál para decompilar:
  [`../docs/VERSIONS.md`](../docs/VERSIONS.md).
