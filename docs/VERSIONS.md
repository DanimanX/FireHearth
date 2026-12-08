# Versiones del disco

Magic Knight Rayearth salió dos veces y circula además un parche de fans. El
proyecto trabaja con las tres, pero **decompila un solo binario**.

| `VERSION` | Disco | Producto | Área | Ejecutable SHA-256 |
|---|---|---|---|---|
| `usa` | USA — Working Designs, 1998-11-03 | `T-12706H` | `U` | `a3965f13…4e6da` |
| `japan` | Japan — Sega, 1995-08-02 | `GS-9018` | `JT` | `f470ea85…fbe5442` |
| `undub` | Undub — JP voices, EN text, region-free | `T-12706H` | `JTUBKAEL` | `a3965f13…4e6da` |

Tabla completa y hashes íntegros en [`config/versions.json`](../config/versions.json).

## 1. El undub comparte el ejecutable con USA

Se compararon los tres volcados archivo por archivo. Resultado medido:

- `undub` y `usa` tienen el **mismo** fichero de arranque, byte a byte
  (`a3965f13…`, 835 584 bytes). El undub no cambia código.
- Solo difiere en:
  - `IP.BIN` (parche region-free: áreas `JTUBKAEL` en vez de `U`),
  - 267 `.ADP` (voces),
  - 35 `.CPK` (Cinepak con audio),
  - 14 `.SND`,
  - `CDDA1` (pista de audio),
  - `STAGE05/ST05.BIN` y `STAGE40/ST40.BIN`, con 482 y 11 bytes distintos
    respectivamente, todos después de `0x7C000`; los primeros `0x1000` bytes
    son idénticos, así que no es código.
- El resto de los 3 498 archivos comunes son idénticos.

Consecuencia práctica: **`usa` y `undub` son el mismo objetivo de
decompilación**. Un `MATCHING` verificado contra `usa` vale para el undub, y
las voces japonesas del undub no afectan al análisis estático.

`japan` es otro build (otro producto, otra fecha, otro `IP.BIN`, otro
ejecutable). Necesita su propio `config/symbols.txt`; no mezclar.

## 2. Qué versión usar para qué

| Uso | Versión |
|---|---|
| Jugar con voces japonesas y texto inglés | `undub` |
| Decompilar y verificar `MATCHING` | `usa` (idéntico al undub) |
| Comparar la localización (texto/cinemáticas) | `japan` vs `usa` |
| Ejecutar en hardware/emulador PAL o JP | `undub` (region-free) |

El usuario elige. El tooling no descarga nada: se le pide su propio volcado
en `baserom/` (`.cue`, `.iso` o `.bin`).

## 3. Uso

```bash
make versions                                   # ver las conocidas
make extract DISC=baserom/mi_juego.cue VERSION=usa
make check   VERSION=usa
make extract DISC=baserom/mi_juego.cue VERSION=undub
make check   VERSION=undub                      # informa "shares with usa"
```

`--version auto` (lo que hace `make extract` si no se indica otra cosa) lee
el `IP.BIN` y deduce la versión por sus códigos de área, con el número de
producto como respaldo. Si el disco no está en la tabla, el extractor
termina con error en vez de adivinar.

Cada extracción escribe:

```
baserom/<version>/
├── IP.BIN          área de sistema (sectores 0..15)
├── 1ST_READ.BIN    ejecutable de arranque
└── extract.json    procedencia: disco, versión, nombre ISO real, hashes
```

`1ST_READ.BIN` es el **nombre canónico del proyecto**: en estos discos el
fichero se llama `0` en el ISO9660 (ver [`DISC_FORMAT.md`](DISC_FORMAT.md)).
El nombre real queda registrado en `extract.json` y en la salida del
extractor.

## 4. Cómo añadir una versión nueva

1. Extrae el disco con `--version auto`; si falla, es que no está en la
   tabla.
2. Añade una entrada a `config/versions.json` con `product`, `area_codes`,
   `iso_name`, `exec_size`, `exec_sha256` y `ip_sha256`.
3. `make check VERSION=<nueva>` debe decir `exec hash : MATCH`.
4. Si el ejecutable coincide con otro ya conocido, pon `same_exec_as` y no
   dupliques símbolos.
