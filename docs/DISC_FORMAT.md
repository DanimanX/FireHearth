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

- Ocupa los primeros 16 sectores del disco (32 KB) — el **área de sistema**.
- **No** es una entrada del ISO9660: la BIOS lo lee directamente del inicio
  del disco, antes de interpretar el sistema de ficheros. Por eso
  `read_system_area()` lo lee de los sectores 0..15, y no aparece en el
  listado ISO.
- Cabecera (medida en los tres volcados; todos los campos coinciden con el
  layout documentado salvo el título, ver nota):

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
| `0x50` | Tag corto (`J`, `JE`) + relleno | 16 |
| `0x60` | Game title | 96 (hasta `0xC0`) |

> Nota medida: en estos discos el título empieza en `0x60`, no en `0x50`.
> Los 16 bytes de `0x50` contienen un tag corto (`J` en USA y Japan, `JE` en
> el undub) rellenado con espacios. El parser informa ambos campos.

El resto del bloque contiene el bootstrap que localiza y carga el ejecutable
de arranque. `make extract` imprime estos campos decodificados y el SHA-256.

## 3. Ejecutable de arranque

- En estos discos el fichero se llama literalmente **`0`** en el ISO9660
  (identificador `0;1`). No hay nombre fijo en Saturn: el cargador arranca
  lo que el disco le indique. La convención fiable es *el primer fichero del
  directorio raíz*, y `config/versions.json` puede fijar el nombre exacto
  por versión (`iso_name: "0"`).
- El proyecto lo guarda como `1ST_READ.BIN` (nombre canónico) y registra el
  nombre real en `extract.json`.
- Se carga en **`0x06004000`**, mide 835 584 bytes (`0xCC000`) en las tres
  versiones, y no tiene cabecera ELF: es código + pools + datos.
- Contiene código, pools de literales, tablas y datos; no tiene cabecera
  ELF. La estructura interna se reconstruye con Ghidra + símbolos.
- Medido: el magic `SEGA SEGASATURN` **no** aparece en los primeros `0x4000`
  bytes, así que no hay cabecera copiada y el entry es `0x06004000`. (En
  otros títulos Saturn sí hay una copia de cabecera de `0x1000` bytes y el
  entry es `0x06005000`; `make check` reporta ambos casos.)
- `make check` imprime los offsets del magic, el veredicto de versión y las
  estadísticas SH-2 de los primeros `0x2000` bytes.
- Si el juego usa overlays, el binario principal solo contiene el núcleo:
  los módulos adicionales se cargan desde el CD a RAM y deben capturarse en
  ejecución (ver PLAN.md §5).

## 4. Riesgos de integridad

- Un `.bin` con sectores de audio (`AUDIO`) o pistas mixtas: el extractor
  usa la primera pista de datos. Los ficheros que viven en la pista de audio
  (p. ej. `CDDA1`, cuyo extent cae más allá del final de la pista de datos)
  no son legibles desde ahí; es normal.
- El undub trae el audio y el `.cue` en un único `.bin` con dos `TRACK`;
  `cue_data_track()` toma la primera pista de datos, que es correcta.
- Volcados con *offset* incorrecto (p. ej. `MODE1/2352` tratado como
  `MODE1/2048`) producen basura; la validación del PVD lo detecta.
- Discos protegidos o con *subchannel*: no soportado; convertir a
  cue/bin estándar con `bchunk`/`cdrdao` externamente.
