/* ROM 0x060BB34A */
// @func 0x060BB34A DECOMPILED
#include "sh2.h"

#define G_060C46C8 (*(volatile u32 *)0x060C46C8)

/* Allocates a 20-byte control block at *(u32 *)0x060C46C8 + 1100 (the
 * inline literal at 0x060BB372). Returns NULL when the block is already in
 * use. word[0] is the sum of the caller's words 0 and 2 -- an address plus a
 * length. */
u32 *FUN_060bb34a(u32 *src, u32 arg)
{
    volatile u32 *blk = (volatile u32 *)(G_060C46C8 + 1100);

    if (blk[4] != 0)
        return 0;
    blk[0] = src[0] + src[2];
    blk[1] = 1;
    blk[2] = arg;
    blk[4] = 1;
    return (u32 *)blk;
}
