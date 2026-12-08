/* ROM 0x060BD8F4 */
// @func 0x060BD8F4 DECOMPILED
#include "sh2.h"

extern u16 FUN_060b780e(void);
extern void FUN_060b7814(u32 a);

/* Poll limit (mov.w pool word 0x5F34 at 0x060BD93A) and the waited-for bit
 * (word 0x0400 at 0x060BD93C). */
#define G_060BD93A (*(u16 *)0x060BD93A)
#define G_060BD93C (*(u16 *)0x060BD93C)

/* Waits for the status read through FUN_060b780e() to report bit 0x0400.
 * The read is zero-extended (`extu.w`) before the `and`; up to 0x5F34
 * polls are made (r14 counts up, `cmp/ge` against the limit).  On success the
 * mask 0xFBFF (mov.l literal at 0x060BD94C) is written through
 * FUN_060b7814() and 0 is returned (`bra` + `mov #0,r0`); a timeout returns
 * 1. */
s32 FUN_060bd8f4(void)
{
    s32 i;

    for (i = 0; i < (s16)G_060BD93A; i++) {
        if ((FUN_060b780e() & G_060BD93C) != 0) {
            FUN_060b7814(0xFBFF);
            return 0;
        }
    }
    return 1;
}
