/* ROM 0x060AA7E4 */
// @func 0x060AA7E4 DECOMPILED
#include "sh2.h"

#define G_060C0CE8 (*(volatile u8 **)0x060C0CE8)

/* Resets twelve state bytes and the two words of a small block to their
 * power-on values; all of the addresses are pool literals and every stored
 * value is either a `mov #` immediate (1) or zero.
 *
 * The last four stores go through the pointer at 0x060C0CE8, which is
 * re-read from the pool for every store: 0xF0, 0, 0xF0, 0 at +0..+3 (the
 * 0xF0 comes from `mov.w 0x60AA852,r6`, pool word 0x00F0, reused via r6 and
 * its `extu.b`). The final byte store is in the `rts` delay slot.
 *
 * No register is read as an argument (`mov #0,r4` is the only source of the
 * stored zero), so the routine takes none. */
void FUN_060aa7e4(void)
{
    *(volatile u8 *)0x060C0D0C = 1;
    *(volatile u8 *)0x060C0D0D = 0;
    *(volatile u8 *)0x060C0D0E = 0;
    *(volatile u8 *)0x060C0D0F = 0;
    *(volatile u8 *)0x060C0D10 = 0;
    *(volatile u8 *)0x060C0D11 = 0;
    *(volatile u8 *)0x060C0CC8 = 0;
    *(volatile u32 *)0x060C0CA4 = 0;
    *(volatile u32 *)0x060C0CF8 = 0;
    *(volatile u32 *)0x060C0CFC = 0;
    *(volatile u32 *)0x060C0D04 = 0;
    *(volatile u8 *)0x060C0C96 = 0;

    *(volatile u8 *)(G_060C0CE8 + 0) = 0xF0;
    *(volatile u8 *)(G_060C0CE8 + 1) = 0;
    *(volatile u8 *)(G_060C0CE8 + 2) = 0xF0;
    *(volatile u8 *)(G_060C0CE8 + 3) = 0;
}
