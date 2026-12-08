/* ROM 0x060BC840 */
// @func 0x060BC840 DECOMPILED
#include "sh2.h"

extern s32 FUN_060b242e(u8 *);
extern void FUN_060b23e4(u32);
extern u32 FUN_060b780e(void);
extern void FUN_060b285a(u32 *);
extern void FUN_060bd8f4(void);

/* Null-guarded teardown: when the argument survives FUN_060b242e it is
 * released with FUN_060b23e4. FUN_060b780e then yields a status word (r13)
 * that is both the return value and the source of the bit-32 test.
 *
 * The extra work happens only when the object's type nibble (byte 0 & 15) is
 * 10 and bit 5 of the status is clear: a zero word is pushed and handed to
 * FUN_060b285a, and FUN_060bd8f4 runs twice (two `jsr` at 0x060BC884 and
 * 0x060BC88A, both with nop delay slots). */
u32 FUN_060bc840(u8 *p)
{
    u32 st;

    if (p != 0) {
        if (FUN_060b242e(p) != 0)
            FUN_060b23e4((u32)p);
    }

    st = FUN_060b780e();

    if (((u8)*p & 15) == 10 && ((u16)st & 32) == 0) {
        u32 zero;

        zero = 0;
        FUN_060b285a(&zero);
        FUN_060bd8f4();
        FUN_060bd8f4();
    }

    return st;
}
