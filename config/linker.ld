/* FireHearth — Sega Saturn link script for 1ST_READ.BIN
 *
 * The IP bootstrap loads 1ST_READ.BIN at 0x06004000 (High Work RAM).
 * Adjust ENTRY once the real entry point is confirmed (make check prints
 * the candidates: 0x06004000, or 0x06005000 when a 0x1000-byte header is
 * present).
 */
OUTPUT_FORMAT("elf32-sh", "elf32-sh", "elf32-sh")
OUTPUT_ARCH(sh)
ENTRY(_start)

SECTIONS
{
    . = 0x06004000;

    .text : {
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
