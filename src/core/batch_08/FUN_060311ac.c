/* ROM 0x060311AC */
// @func 0x060311AC DECOMPILED
#include "sh2.h"

#define G_060A49BC (*(volatile u32 *)0x060A49BC) /* selected-slot cell */

/* Selects slot `idx`: rejected with -1 when the word at 0x060A49B0 + idx*4 is
 * zero, otherwise the index is published to 0x060A49BC and returned.
 * The table entry is a halfword with a 4-byte stride (`shll2`), so the byte
 * arithmetic is index*4, not an array scale. */
s32 FUN_060311ac(u32 idx)
{
    if (*(volatile u16 *)(0x060A49B0 + (idx << 2)) == 0)
        return -1;

    G_060A49BC = idx;
    return (s32)idx;
}
