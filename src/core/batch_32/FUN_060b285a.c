/* ROM 0x060B285A */
// @func 0x060B285A DECOMPILED
#include "sh2.h"

extern void FUN_060b7a48(u8 *block);
extern void FUN_060b27da(u32 value, u8 *block);
extern void FUN_060b7a5e(u8 *block, u32 unused);

/* Builds a 12-byte parameter block on the stack and hands it, together
   with the incoming value, to three helper routines. */
void FUN_060b285a(u32 value)
{
    u8 block[12];

    /* [r15] = saved argument word */
    *(u32 *)(block + 0) = value;

    /* r4 = block */
    FUN_060b7a48(block + 0);

    /* block[4] = 17 */
    block[4] = 17;

    /* r4 = value, r5 = &block[5] */
    FUN_060b27da(value, block + 5);

    /* r4 = 0, r5 = &block[4] */
    FUN_060b7a5e(block + 4, 0);
}
