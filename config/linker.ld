/* FireHearth — Sega Saturn link script for 1ST_READ.BIN
 *
 * The IP bootstrap loads 1ST_READ.BIN at 0x06004000 (High Work RAM).
 * Adjust ENTRY once the real entry point is confirmed (make check prints
 * the candidates: 0x06004000, or 0x06005000 when a 0x1000-byte header is
 * present).
 */
OUTPUT_FORMAT("elf32-sh", "elf32-sh", "elf32-sh")
OUTPUT_ARCH(sh)
/* SH-2 ELF prefixes C symbols with '_', so C `_start` is ELF `__start`. */
ENTRY(__start)

SECTIONS
{
    . = 0x06004000;

    .text : {
        *FUN_06004000.o(.text*)
        *(.text._start)
        *(.text*)
    }

    .rodata : ALIGN(4) {
        *(.rodata*)
    }

    .data : ALIGN(4) {
        *(.data*)
    }

    .bss : ALIGN(4) {
        *(.bss*)
        *(COMMON)
    }

    /DISCARD/ : {
        *(.comment)
        *(.note*)
        *(.eh_frame*)
    }
}

/* Fixed retail Work RAM / data symbols referenced via extern */
PROVIDE(_D_06083f54 = 0x06083F54);
PROVIDE(_D_06083f56 = 0x06083F56);
PROVIDE(_D_06083f58 = 0x06083F58);
PROVIDE(_D_06083f5a = 0x06083F5A);
PROVIDE(_D_06083f5c = 0x06083F5C);
PROVIDE(_D_06083f5e = 0x06083F5E);
PROVIDE(_D_06083f60 = 0x06083F60);
PROVIDE(_D_06083f62 = 0x06083F62);
PROVIDE(_D_06083f64 = 0x06083F64);
PROVIDE(_D_06083f65 = 0x06083F65);
PROVIDE(_D_06083f66 = 0x06083F66);
PROVIDE(_D_06083f67 = 0x06083F67);
PROVIDE(_D_060bfbbc = 0x060BFBBC);
PROVIDE(_D_060bfbbe = 0x060BFBBE);
PROVIDE(_D_060bfbc0 = 0x060BFBC0);
PROVIDE(_D_060bfbc2 = 0x060BFBC2);
PROVIDE(_D_060bfbc4 = 0x060BFBC4);
PROVIDE(_D_060bfbc6 = 0x060BFBC6);
PROVIDE(_D_060bfbc8 = 0x060BFBC8);
PROVIDE(_D_060bfbca = 0x060BFBCA);
PROVIDE(_D_060bfc31 = 0x060BFC31);
PROVIDE(_D_060bfc32 = 0x060BFC32);
PROVIDE(_D_060bfc33 = 0x060BFC33);
PROVIDE(_D_060bfc49 = 0x060BFC49);
