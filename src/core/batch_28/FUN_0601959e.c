/* ROM 0x0601959E */
// @func 0x0601959E DECOMPILED
#include "sh2.h"

/* Copies a 32-byte block into a slot computed from two per-index tables.
 *
 * The source is the pointer at 0x0609AAA4 + (s8)(36*index) (shll2, shll, add,
 * shll2, exts.b).  The destination comes from FUN_06007ba2 with
 * 16 * (s8)byte(0x0605A6E6 + (s8)(6*index)) as its argument (shll2, add,
 * shll2, exts.b, then shll2 twice); both table accesses use mov.b, so their
 * values are sign-extended, which is why the casts are to s8.  The copy loop
 * is the original's two-halfword unrolled body counted down from 16 by 2,
 * i.e. eight iterations of four bytes, with source and destination both
 * walking forward.  The routine leaves r0 = destination, but no caller in the
 * image reads it (the calls at 0x0601D606..0x0601D61A ignore r0), so the
 * return type is void. */
extern u32 FUN_06007ba2(u32 value);

void FUN_0601959e(u32 index)
{
    s32 slot = (s8)(6 * index);
    s32 size = 16 * (s8)*(const volatile u8 *)(0x0605A6E6 + slot);
    u16 *src = *(u16 **)(0x0609AAA4 + (s8)(36 * index));
    u16 *dst;
    s32 n;

    dst = (u16 *)FUN_06007ba2((u32)size);

    for (n = 16; (n -= 2) != 0; ) {
        *dst++ = *src++;
        *dst++ = *src++;
    }
}
