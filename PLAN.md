# Plan Maestro — FireHearth (Magic Knight Rayearth, Sega Saturn)

Plan de decompilación *matching* del ejecutable `1ST_READ.BIN` de **Magic
Knight Rayearth** (Sega Saturn, Hitachi SH-2 ×2), siguiendo el mismo modelo
que `Taitof3Decomp`: análisis estático en Ghidra 12.1.4 + verificación
diferencial contra el binario original, con oráculo dinámico cuando aporte.

> Referencias: [`docs/SATURN_HW_MAP.md`](docs/SATURN_HW_MAP.md) ·
> [`docs/DISC_FORMAT.md`](docs/DISC_FORMAT.md) ·
> [`docs/TOOLCHAIN.md`](docs/TOOLCHAIN.md) ·
> [`baserom/README.md`](baserom/README.md)

---

## 0. Inventario verificado del entorno (2026-12-08)

| Componente | Estado | Evidencia |
|---|---|---|
| Ghidra 12.1.4 PUBLIC | Disponible y probado | `/home/danimanx/opt/ghidra_12.1.4_PUBLIC`; lenguaje **`SuperH:BE:32:SH-2`** (import verificado con un binario sintético) |
| JDK 21 | Disponible | `/home/danimanx/opt/jdk-21` (Temurin 21.0.13.1) |
| Python | Disponible | 3.13.5 + `capstone` 5.0.7 (`CS_ARCH_SH`/`CS_MODE_SH2` verificados) |
| MAME | Disponible | 0.276, driver `saturn` (`sega/saturn.cpp`) + BIOS requeridas |
| PyGhidra | Disponible | venv propio en `tools/.venv` (pyghidra 3.2.0, capstone 5.0.9, py7zr) |
| Volcados del juego (USA, Japan, Undub) | **Presentes y verificados** | `baserom/*.7z` → extraídos a `baserom/<version>/`; los tres verifican hash (Gate 1) |
| Toolchain SH (`sh-elf-gcc`, `SHC`) | **Ausente** | Decisión pendiente (§6) |
| `objdiff` / `asm-differ` | **Ausente** | `make verify` lo detecta y explica |

**Gate 0:** `make test` en verde sin datos del juego. ✅ (29 tests, 2026-12-08)
y `make test-ghidra` (import SH-2 + mapa Saturn + export de símbolos). ✅

---

## 1. Adquisición y extracción (`baserom/`)

1. El usuario coloca su propio volcado en `baserom/` (`.cue`+`.bin`, `.iso`
   o `.chd` convertido a bin/cue). *No se descarga ni distribuye material
   con copyright.*
2. `make extract DISC=baserom/<juego>.cue VERSION=usa|japan|undub` →
   `tools/extract_disc.py`:
   - resuelve la geometría de sector desde el `.cue`
     (`MODE1/2048`, `MODE1/2352`, `MODE2/2352`) o por sniffing + validación
     del PVD `CD001`;
   - lee `IP.BIN` del **área de sistema** (sectores 0..15), no del ISO9660;
   - identifica la versión por códigos de área / número de producto y elige
     el ejecutable de arranque (primer fichero del raíz; aquí se llama `0`);
   - escribe `baserom/<version>/{IP.BIN,1ST_READ.BIN,extract.json}`;
   - verifica el SHA-256 del ejecutable contra `config/versions.json` y
     **termina con error** si no coincide.
3. `make check VERSION=<v>` → valida tamaño, hash, versión, ubicación del
   magic dentro del ejecutable y estadísticas SH-2 básicas.

**Gate 1:** ✅ (2026-12-08) Los tres volcados se extraen, se identifican y
verifican hash:

| Versión | Producto | Ejecutable | Estado |
|---|---|---|---|
| `usa` | `T-12706H` | `a3965f13…` | MATCH |
| `japan` | `GS-9018` | `f470ea85…` | MATCH |
| `undub` | `T-12706H` (region-free) | `a3965f13…` | MATCH — idéntico a `usa` |

Detalle y evidencia en [`docs/VERSIONS.md`](docs/VERSIONS.md).

---

## 2. Bootstrap estático en Ghidra

1. `make ghidra` → `tools/ghidra/bootstrap.sh`:
   - importa `baserom/1ST_READ.BIN` con `-loader-baseAddr 0x06004000`
     y `-processor SuperH:BE:32:SH-2`;
   - `setup_saturn.py` crea los bloques del mapa Saturn desde
     `config/saturn_map.json` (BIOS, Work RAM, CD Block, SCSP, VDP1/VDP2,
     SCU), etiqueta las bases de registros y crea funciones desde
     `config/symbols.txt`;
   - análisis automático, y `export_symbols.py` vuelca el listado de
     funciones a `config/symbols.txt` (`0xADDR f nombre tamaño`).
2. Revisión manual de la fase:
   - confirmar entry real (¿`0x06004000` directo o cabecera de `0x1000`
     bytes con código en `0x06005000`? `make check` reporta ambos casos);
   - resolver tablas de salto y llamadas indirectas (`jmp @rN`, `jsr @rN`,
     `mov.l @(disp,pc),rN` + `jmp @rN`) con referencias desde Ghidra;
   - anotar VBR / vector table si el juego instala la suya.

**Limitación conocida (verificada en el smoke test):** el análisis
estático solo descubre funciones alcanzables desde el entry por
`jsr`/`bsr` o por punteros en pools de literales. Las rutinas invocadas por
puntero — tablas de estado, callbacks, handlers instalados en `VBR` — no
aparecen. Hay que sembrarlas explícitamente:

- añadiéndolas a `config/symbols.txt` (`0xADDR f nombre`), que
  `setup_saturn.py` reimporta en el siguiente bootstrap; o
- capturando los PCs ejecutados en emulación (Fase 5) y generando el
  listado de entradas, como hace `seed_trace.py` en `Taitof3Decomp`.

Mientras no exista siembra dinámica, la cobertura de Ghidra será una cota
inferior del código real.

**Gate 2:** ≥ 95 % de los bytes del `.text` caen dentro de funciones
reconocidas por Ghidra; sin flujo huérfano evidente en el entry. ⬜

---

## 3. Extracción de la línea base (`asm/`)

1. `make split` → `tools/split_binary.py` desensambla cada función de
   `config/symbols.txt` con capstone (`SH2|BIG_ENDIAN`) a
   `asm/<addr>_<nombre>.s`, con:
   - directivas `.section/.global/.type/.size` listas para reensamblar;
   - `.word 0x....` para bytes no decodificables (pools de literales,
     datos embebidos) en vez de inventar instrucciones;
   - comentario `/* ROM 0xADDR */` en la entrada de cada rutina.
2. Las rutinas aún no *matching* se copian a `asm/nonmatchings/` como
   referencia congelada.

**Gate 3:** `asm/` cubre el 100 % de los símbolos exportados y el
desensamblado no contiene `invalid` dentro de `.text`. ⬜

---

## 4. Descompilación iterativa (`src/` → `asm/nonmatchings/` → `asm/`)

Ciclo por función, en orden de menor a mayor complejidad (hojas primero):

1. Leer pseudo-C de Ghidra + el `.s` de referencia.
2. Escribir C en `src/<subsistema>/<nombre>.c` con la firma deducida del ABI
   SH-2 (`r4`–`r7` args, `r0` retorno, `r8`–`r13` callee-saved).
3. Compilar con el toolchain objetivo (`SH_CC`, flags por TU) y comparar
   contra el original con `objdiff`/`asm-differ`:
   - **delay slots**: la instrucción tras `bra/bsr/bt.s/bf.s/jmp/jsr/rts`
     pertenece a la función; el compilador debe emitirla igual;
   - **literal pools**: `.align 4`, offsets `mov.l @(disp,pc)` y orden de
     constantes deben coincidir;
   - **SHC**: reutiliza pools entre funciones contiguas del mismo TU y
     asigna `r0`–`r3` de forma secuencial bajo `-O0`; agrupar las funciones
     en el mismo orden que el TU original.
4. Marcar el resultado en el propio fuente:
   ```c
   // @func 0x06004000 MATCHING
   ```
   o `NON_MATCHING` con la diferencia documentada.
5. Mover el `.s` de `asm/nonmatchings/` a `asm/` solo cuando sea
   byte-idéntico.

**Gate 4 (por tanda):** `make coverage` sube y `make verify` no reporta
diferencias en las funciones marcadas `MATCHING`. ⬜

---

## 5. Verificación y oráculo dinámico

- **Estático (estándar):** recompilar `src/` + enlazar con
  `config/linker.ld` a `build/1ST_READ.elf`, extraer `.text/.rodata/.data`
  y comparar byte a byte contra `baserom/1ST_READ.BIN` (objdiff).
- **Dinámico (cuando el matching estático no baste):** MAME 0.276 expone el
  driver `saturn`; su madurez para este título **no está verificada** y debe
  comprobarse (arranque, VDP, CD) antes de depender de él. Alternativas de
  oráculo conductual: Mednafen, Yabause/Kronos, SSF. Capturas útiles: PCs
  ejecutados, lecturas de registros VDP1/VDP2/SCU, estado de RAM en frames
  deterministas.
- Registrar en `tests/` los *golden vectors* que se usen (entrada/salida de
  funciones puras) para evitar regresiones.

**Gate 5:** build reproducible (mismo hash con el mismo toolchain) y
cobertura verificada reportada en README. ⬜

---

## 6. Decisiones pendientes del usuario

1. **Toolchain de matching** (bloquea la verificación byte-exacta):
   - (a) localizar/instalar Cygnus `2.7-96Q3` (`sh-elf-gcc`) — el más
     probable para un título Sega de 1995;
   - (b) Hitachi `SHC 5.0/5.1` — habitual en third parties japoneses;
   - (c) empezar con `sh-elf-gcc` moderno solo para decompilación legible
     y posponer el matching.
   La elección se confirma comparando el prólogo y los pools de una función
   conocida (p. ej. el entry) contra el binario.
2. **Región/versión objetivo** — resuelto el 2026-12-08: se decompila
   **`usa`**, que es el mismo ejecutable que el undub (voces JP, texto EN).
   `japan` queda como objetivo separado, solo si se quiere comparar la
   localización; requeriría su propio `config/symbols.txt`.
3. **Alcance**: ¿solo `1ST_READ.BIN` o también overlays/módulos cargados en
   RAM? Los overlays exigen capturarlos en ejecución (Fase 5).

---

## 7. Convenciones del repositorio

- `baserom/` y `build/` están en `.gitignore`; `ghidra_proj/` también
  (contiene bytes del juego).
- Un archivo `src/` por función o por TU pequeño; el nombre del fichero
  coincide con el símbolo.
- Nunca editar `baserom/`; toda transformación escribe en `build/` o
  `asm/`.
- Toda función nueva lleva su marcador `@func` para que `make coverage`
  pueda medirla.
