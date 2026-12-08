/* ROM 0x060AF43C */
// @func 0x060AF43C DECOMPILED
#include "sh2.h"

/* Busy-wait on bit 1 of a 16-bit register. 0x25D00010 is the cache-through
 * mirror (address & 0x1FFFFFFF, plus 0x20000000) of 0x05D00010, i.e. the word
 * at offset 0x10 of the VDP1 register block. It sits past the eight registers
 * that include/saturn_hw.h currently lists (0x00..0x0E), so it is kept as a
 * literal instead of a named VDP1 macro: the register's identity is not
 * established here. The loop only reads, so it spins until the hardware sets
 * the bit; `extu.w` guarantees the test sees the unsigned bit. */
#define G_25D00010 (*(volatile u16 *)0x25D00010)

void FUN_060af43c(void)
{
    while ((G_25D00010 & 2u) == 0) {
        /* wait for the hardware bit */
    }
}
