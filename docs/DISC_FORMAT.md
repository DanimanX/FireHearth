# Formato del disco y del ejecutable

## 1. Imágenes soportadas por `tools/extract_disc.py`

| Entrada | Geometría | Offset de datos de usuario |
|---|---|---|
| `.cue` + `.bin` `MODE1/2048` | 2048 B/sector | 0 |
| `.cue` + `.bin` `MODE1/2352` | 2352 B/sector | 16 |
| `.cue` + `.bin` `MODE2/2352` | 2352 B/sector | 24 (Form 1) |
| `.iso` | 2048 B/sector | 0 |

El extractor valida la geometría leyendo el *Primary Volume Descriptor*
(`CD001` en el sector 16) antes de recorrer el ISO9660. Si el `.bin` no
declara modo (`.iso`/`.bin` suelto), se prueban las geometrías y se elige la
que produce un PVD válido.

## 2. `IP.BIN`

- Ocupa los primeros 16 sectores del disco (32 KB).
- Cabecera estándar (offsets documentados; el único verificado por el
  tooling es el magic en `0x00`):

| Offset | Campo | Longitud |
|---|---|---|
| `0x00` | `SEGA SEGASATURN` | 16 |
| `0x10` | Maker ID | 16 |
| `0x20` | Product number | 10 |
| `0x2A` | Version | 6 |
| `0x30` | Release date (`YYYYMMDD`) | 8 |
| `0x38` | Device info | 8 |
| `0x40` | Area codes | 10 |
| `0x4A` | Peripherals | 6 |
| `0x50` | Game title | 112 |

El resto del bloque contiene el bootstrap que carga `1ST_READ.BIN` y salta
a su entry. `make extract` imprime estos campos decodificados y el SHA-256.

## 3. `1ST_READ.BIN`

- Ejecutable SH-2 cargado por `IP.BIN` en **`0x06004000`**.
- Contiene código, pools de literales, tablas y datos; no tiene cabecera
  ELF. La estructura interna se reconstruye con Ghidra + símbolos.
- Dos disposiciones observadas en Saturn (a verificar en este disco):
  1. código desde el byte 0 → entry `0x06004000`;
  2. cabecera de `0x1000` bytes (a veces copia de la cabecera IP) → entry
     `0x06005000`.
- `make check` lista los offsets del magic `SEGA SEGASATURN` dentro del
  fichero y las estadísticas de instrucciones para decidir cuál aplica.
- Si el juego usa overlays, el binario principal solo contiene el núcleo:
  los módulos adicionales se cargan desde el CD a RAM y deben capturarse en
  ejecución (ver PLAN.md §5).

## 4. Riesgos de integridad

- Un `.bin` con sectores de audio (`AUDIO`) o pistas mixtas: el extractor
  usa la primera pista de datos y avisa del resto.
- Volcados con *offset* incorrecto (p. ej. `MODE1/2352` tratado como
  `MODE1/2048`) producen basura; la validación del PVD lo detecta.
- Discos protegidos o con *subchannel*: no soportado; convertir a
  cue/bin estándar con `bchunk`/`cdrdao` externamente.
