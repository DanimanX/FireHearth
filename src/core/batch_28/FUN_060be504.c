/* ROM 0x060BE504 */
// @func 0x060BE504 DECOMPILED
#include "sh2.h"

/* Clears and initialises two register tables.
 *
 * First 32 halfword slots at 0x060C4804: slot i = 0, slot 32+i = i, slot
 * 64+i = 31 (the last one is the zext.w of the `mov #31,r12` constant).
 * Then 0x0100 words at 0x060C48C4 (the count is the word literal at
 * 0x060BE5AE): word i = 0, word 256+i = i, word 512+i = 255 (literal at
 * 0x060BE5AA).  The loop counters are compared with cmp/hs (unsigned), r13
 * holds the 512 offset and the third store sits in the bf/s delay slot, so it
 * also runs on the final pass. */
#define G_060C4804 (*(volatile u16 *)0x060C4804)
#define G_060C48C4 (*(volatile u32 *)0x060C48C4)

void FUN_060be504(void)
{
    u32 i;

    for (i = 0; i < 32; i++) {
        *(volatile u16 *)(0x060C4804 + 2 * i) = 0;
        *(volatile u16 *)(0x060C4804 + 2 * (i + 32)) = (u16)i;
        *(volatile u16 *)(0x060C4804 + 2 * (i + 64)) = 31;
    }

    for (i = 0; i < 256; i++) {
        *(volatile u32 *)(0x060C48C4 + 4 * i) = 0;
        *(volatile u32 *)(0x060C48C4 + 4 * (i + 256)) = i;
        *(volatile u32 *)(0x060C48C4 + 4 * (i + 512)) = 255;
    }
}
