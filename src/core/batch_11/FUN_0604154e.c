/* ROM 0x0604154E */
// @func 0x0604154e DECOMPILED
#include "sh2.h"

/* Base of a 0x060A6C10 table of 24-byte records. */
#define G_060A6C10 ((volatile u8 *)0x060A6C10)

extern void FUN_06041572(u32);

/* Initialises 8 records, two per loop iteration; the pointer advance sits in
 * the call's delay slot, so the second call of each pair sees base+0x18. */
void FUN_0604154e(void)
{
    volatile u8 *p = G_060A6C10;
    s32 n = 8;

    do {
        FUN_06041572((u32)p);
        p += 24;
        FUN_06041572((u32)p);
        p += 24;
        n -= 2;
    } while (n != 0);
}
