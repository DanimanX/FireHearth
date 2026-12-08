/* ROM 0x060405EC */
// @func 0x060405EC DECOMPILED
#include "sh2.h"

/* Pulls one character out of the byte stream whose cursor lives in *pp,
 * advancing the stored pointer (mov.l @r4,r5 / add #1,r5 / mov.l r5,@r4 /
 * add #-1,r5 -> post-increment through memory).
 * A lead byte >= 0x80 is a two-byte code: (lead - 0x80) * 0x100 + trail, with
 * the trail byte fetched through the same post-incremented cursor
 * (add #-128,r5 / shll8 r5 / add trail,r5).
 * The 0x80 threshold comes from the pool word at 0x06040618 (0x80 does not
 * fit the signed 8-bit `mov #imm`, and the extu.w form makes the compare
 * insensitive to sign). */
u32 FUN_060405ec(u8 **pp)
{
    u32 c = *(*pp)++;

    if (c >= 0x80) {
        u32 trail = *(*pp)++;

        c = (c - 0x80) * 0x100 + trail;
    }
    return c;
}
