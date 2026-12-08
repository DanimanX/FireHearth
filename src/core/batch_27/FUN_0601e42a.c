/* ROM 0x0601E42A */
// @func 0x0601e42a DECOMPILED
#include "sh2.h"

/* ORs 0x8000 into `count` consecutive halfwords of the array returned by
 * FUN_06007ba2((a << 4) + b):
 *   `mov r6,r0` picks the count, the two `shll2 r4` build arg1 << 4 and the
 *   `jsr` delay slot adds arg2.
 * The loop is a bottom test: the counter is staged in a 12-byte frame
 * ([r15+8] = a, [r15+4] = b, [r15] = count), decremented and re-incremented
 * at 0x0601E450 so the *old* value is what `tst r3,r3` sees, i.e. exactly
 * `count` iterations.  The mask 0x8000 is a pool literal (0x00008000).
 * The routine ends with `jmp @r2` to FUN_06007bac (pr restored in the delay
 * slot). */
extern u32 FUN_06007ba2(u32 i);
extern void FUN_06007bac(void);

void FUN_0601e42a(u32 a, u32 b, u32 count)
{
    u16 *p = (u16 *)FUN_06007ba2((a << 4) + b);
    u32 n = count;

    while (n != 0) {
        *p++ |= 0x8000;
        n--;
    }
    FUN_06007bac();
}
