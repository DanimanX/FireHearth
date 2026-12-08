# Toolchain y reglas de *matching*

## 1. Compiladores objetivo

Un build es *matching* solo si reproduce el binario original byte a byte.
Para ello hace falta el compilador con el que se construyó el juego:

1. **Cygnus `2.7-96Q3`** — `sh-elf-gcc` / `cc1-native`, el SDK oficial de
   Sega para Saturn. Es el candidato más probable para un título Sega de
   1995.
2. **Hitachi SHC `v5.0` / `v5.1`** — habitual en third parties japoneses
   (Capcom, Psikyo, Sega AM). Particularidades:
   - comparte *literal pools* entre funciones contiguas del mismo TU;
   - bajo `-O0` asigna registros temporales (`r0`–`r3`) de forma secuencial
     a través de las funciones del TU, así que el orden de las funciones en
     el fichero importa;
   - genera prólogos/epílogos distintos de GCC.

Este repositorio **no** incluye ninguno de los dos (son propietarios y no
redistribuibles). El build se configura por variable de entorno:

```bash
make build SH_CC=/ruta/a/sh-elf-gcc
make verify SH_CC=/ruta/a/sh-elf-gcc
```

Si no hay compilador objetivo, se puede usar un `sh-elf-gcc` moderno para
obtener código legible; el resultado se marca `NON_MATCHING`.

## 2. Flags de compilación

Punto de partida (ajustar por TU hasta que el prólogo coincida):

```
-m2 -mb -O2 -fomit-frame-pointer -fno-builtin -nostdlib
```

Notas:

- `-m2` selecciona SH-2; `-mb` big-endian.
- El SDK usa a menudo `-O2`/`-O3`; las funciones pequeñas pueden necesitar
  `-O1`.
- Evitar `-mrelax`/`-fPIC` salvo que el binario las use.
- El orden de las secciones y de las funciones dentro del TU debe replicar
  el original (los pools se comparten).

## 3. Reglas de verificación

1. **Delay slots:** la instrucción que sigue a `bra`, `bsr`, `bt/s`,
   `bf/s`, `jmp`, `jsr`, `rts` pertenece a la función. Si el compilador
   emite un `nop` donde el original ejecuta trabajo útil (o viceversa), la
   función no está matcheada aunque el resto coincida.
2. **Pools de literales:** `.align 4`, orden de constantes y offsets
   `mov.l @(disp,pc)` deben coincidir. Un literal reordenado desplaza todo
   el pool y rompe el match.
3. **Punteros de función y jump tables:** se emiten como `.long` y deben
   apuntar a las mismas direcciones.
4. **Cada función se compara por separado** (objdiff / asm-differ), no por
   fichero completo, para aislar la primera divergencia.
5. **Marcadores en `src/`:**
   ```c
   // @func 0x06004000 MATCHING
   ```
   `make coverage` cuenta solo los `MATCHING` como verificados.

## 4. Herramientas de diff

- **objdiff** (Rust) — recomendado; `config/objdiff.json` ya apunta a
  `baserom/1ST_READ.BIN` y `build/1ST_READ.elf`. Instalación típica:
  `cargo install objdiff-cli` (requiere red).
- **asm-differ** (Python) — alternativa; comparar el `.s` generado por
  `objdump` del objeto recompilado contra `asm/`.
- `make verify` detecta si `objdiff` está en `PATH` y, si no, explica cómo
  instalarlo en vez de fingir una verificación.

## 5. Estrategia recomendada para empezar

1. Compilar una función hoja trivial (p. ej. un *getter*) con ambos
   compiladores candidatos y comparar el prólogo y los pools contra el
   binario. Eso decide Cygnus vs SHC sin decompilar nada.
2. Fijar el TU de arranque (`_start`, init de VDP/SCU) y validar la
   convención de llamada observada.
3. Seguir con hojas → utilidades → subsistemas, manteniendo cada función
   en un `.c` pequeño y con su marcador `@func`.
