# Sega Saturn — hardware y mapa de memoria (referencia de decompilación)

> Fuente primaria: especificación del proyecto. Las direcciones marcadas
> *(verify)* son las documentadas habitualmente pero **no** se han
> contrastado aún contra el manual de hardware de Sega; no construir
> estructuras sobre ellas hasta confirmarlas con el binario.

## 1. CPU

| | |
|---|---|
| Núcleo | Hitachi **SH7604** (SH-2), 2 unidades (master/slave) |
| ISA | SH-2, RISC 32-bit, **big-endian**, opcodes de 16 bits |
| Registros | `r0`–`r15`, `pr`, `gbr`, `sr`, `mach/macl`, `vbr` |
| Memoria | 32-bit address space; elbus de Saturn decodifica 29 bits útiles |
| Cache | 4 KB por CPU; mirror *cache-through* en `0x20000000` |
| Particularidad | **delay slots** en `bra`, `bsr`, `bt/s`, `bf/s`, `jmp`, `jsr`, `rts` |

### Convención de llamada (Sega SDK)

- `r4`–`r7`: argumentos 1–4; el resto en pila.
- `r0`: valor de retorno; también índice implícito para `@(r0,rn)` y
  `gbr`-relativo.
- `r1`–`r3`: scratch volátil.
- `r8`–`r13`: *callee-saved*.
- `r14`: frame pointer (si no se compiló con `-fomit-frame-pointer`).
- `r15`: stack pointer.
- `pr`: dirección de retorno; prólogo típico
  `sts.l pr,@-r15` … epílogo `lds.l @r15+,pr` + `rts` + delay slot.

### Direccionamiento importante al leer el desensamblado

| Patrón | Significado |
|---|---|
| `mov.l @(disp,pc),rn` | carga de un literal del pool (offset = `disp*4 + 4` desde el PC de la instrucción) |
| `mov.l rn,@(disp,pc)` | escritura en un pool de literales (raro en código de juego) |
| `mov.l @(r0,rn),rm` | array/struct indexado con `r0` |
| `mov.l @(disp,gb),rm` | acceso `gbr`-relativo (globales) |
| `bra` / `bf` / `bt` | salto relativo de 12 bits (`disp*2 + 4`) |
| `braf` / `bsrf` | salto relativo a `rn` (28 bits) |

Los pools de literales están alineados a 4 bytes; el desensamblador debe
detenerse en el pool y emitirlo como `.long`, no como instrucciones.

## 2. Mapa de memoria físico

| Rango | Bloque | Notas |
|---|---|---|
| `0x00000000`–`0x0007FFFF` | BIOS ROM (512 KB) | vectores y bootstrap de Saturn |
| `0x00100000`–`0x0010007F` | SMPC | *(verify)* ventana de registros |
| `0x00200000`–`0x002FFFFF` | Low Work RAM (1 MB) | bus de 16 bits |
| `0x05800000`–`0x05800FFF` | CD Block | *(verify)* extensión de la ventana |
| `0x05A00000`–`0x05A7FFFF` | SCSP sound RAM (512 KB) | |
| `0x05B00000`–`0x05B00FFF` | SCSP registers | *(verify)* |
| `0x05C00000`–`0x05C7FFFF` | VDP1 VRAM (512 KB) | |
| `0x05C80000`–`0x05CBFFFF` | VDP1 frame buffer (256 KB) | |
| `0x05D00000`–`0x05D000FF` | VDP1 registers | 16-bit |
| `0x05E00000`–`0x05E7FFFF` | VDP2 VRAM (512 KB) | |
| `0x05F00000`–`0x05F7FFFF` | VDP2 color RAM | 4 KB reales, espejados |
| `0x05F80000`–`0x05F800FF` | VDP2 registers | 16-bit |
| `0x05FE0000`–`0x05FE0FFF` | SCU + SCU DSP | *(verify)* |
| `0x06000000`–`0x060FFFFF` | High Work RAM (1 MB) | bus de 32 bits |
| `0x20000000`+ | mirror *cache-through* | `addr & 0x1FFFFFFF` para resolver |

`1ST_READ.BIN` se carga en **`0x06004000`** por el bootstrap de `IP.BIN`.
El mirror cache-through de esa dirección es `0x26004000`; al normalizar
símbolos y referencias, aplicar siempre `addr & 0x1FFFFFFF`.

### Notas de uso

- VDP1/VDP2 son de 16 bits: los registros se leen/escriben con `u16`.
- El SCU y su DSP son de 32 bits.
- El área de Work RAM baja puede verse por ambas CPUs; el acceso desde la
  slave requiere sincronización por el SCU (semáforos/IRQ), no atómica por
  hardware más allá de 32 bits alineados.

## 3. Cadena de arranque (para localizar el entry)

1. BIOS lee el sector 0 del disco → cabecera `IP.BIN`
   (`SEGA SEGASATURN`, ver [`DISC_FORMAT.md`](DISC_FORMAT.md)).
2. El bootstrap de `IP.BIN` carga `1ST_READ.BIN` desde el ISO9660 a
   `0x06004000` y salta a la dirección de entrada.
3. Casos observados en títulos Saturn (a confirmar **en este disco** con
   `make check`):
   - código directo en `0x06004000`;
   - cabecera de `0x1000` bytes (a menudo copia de la cabecera IP) y código
     real en `0x06005000`.
4. El juego instala normalmente su propia tabla de vectores SH-2 en `VBR`
   (a menudo dentro de High Work RAM) y configura las interrupciones del
   SCU/VDP.

No asumir ninguno de los dos casos: `tools/check_baserom.py` reporta los
offsets donde aparece el magic y la densidad de instrucciones.

## 4. Interrupciones y periféricos relevantes al decompilar

- **V-Blank / H-Blank / V-Blank-IN**: temporización principal del juego;
  el handler suele actualizar contadores de frame y lógica de VDP.
- **SCU DSP**: rutinas de transformación/ordenación de sprites; si el
  juego lo usa, el DSP ejecuta microcódigo propio (documentar aparte).
- **SMPC**: reset, reloj, mandos; comandos por `COMREG`.
- **CD Block**: carga de overlays y streaming de audio; punto de entrada
  para localizar módulos cargados en RAM que no están en `1ST_READ.BIN`.

## 5. Verificación de que el mapa es correcto

Antes de dar por buenos los bloques de Ghidra, comprobar en el binario:

1. Referencias a `0x05C…`/`0x05E…`/`0x05F…` con desplazamientos pequeños
   (accesos a registros VDP).
2. `mov.l @(disp,pc)` con literales `0x0600xxxx` (punteros a RAM).
3. Escrituras a `0x05FE…` cerca del entry (inicialización del SCU).
4. Si aparece `0x2xxxxxxx`, normalizar con `SAT_PHYS` antes de etiquetar.
