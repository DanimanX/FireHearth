/* ROM 0x0600E700 */
// @func 0x0600E700 DECOMPILED
#include "sh2.h"

/* Walks the 4-byte record at index `idx` of a tagged pointer table and hands
 * its current position to FUN_0600e740 four times (that routine takes the
 * address of the cursor and advances it).
 *
 *   0x0600E704  r5 = *(u32 *)0x0605A6E0     (pool 0x0600E78C)
 *   0x0600E710  r5 += 4
 *   0x0600E712  r3 = *(u32 *)(r5 + idx*4)   -- record word
 *   0x0600E714  shlr2 / 0x0600E716 shll2    -- clears the low tag bits
 *   0x0600E718  r5 += r3                    -- cursor
 *   0x0600E71A  the cursor is a stack local; r4 = r15 is passed
 *   0x0600E71E.. mov r4,r5 / shll2 r5 -> i = idx*4, end = idx*4 + 4
 *
 * The loop counter starts at `idx * 4` and runs to `idx * 4 + 4`, so the body
 * runs four times.  Called as FUN_0600e700(*(s8 *)0x060BFC30) from
 * src/core/batch_12/FUN_0600e698.c (r4 = idx). */
extern void FUN_0600e740(u32 **cursor);

void FUN_0600e700(s32 idx)
{
    u32 base;
    u32 *p;
    u32 i;

    base = *(volatile u32 *)0x0605A6E0 + 4;
    p = (u32 *)(base + ((*(volatile u32 *)(base + idx * 4) >> 2) << 2));
    for (i = idx * 4; i < (u32)(idx * 4 + 4); i++)
        FUN_0600e740(&p);
}
