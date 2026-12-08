/* ROM 0x0601638A */
// @func 0x0601638A DECOMPILED
#include "sh2.h"

/* One-shot gate keyed on the byte at 0x0609AB01.  When it is set it is
 * cleared and the counter byte at 0x060BFC30 selects an entry from the byte
 * table at 0x060BFC51 (index = 10*counter, truncated to a byte by exts.b,
 * which is the shll2/add/shll chain in the listing).  The counter and its
 * table entry go to FUN_06017fdc; a non-negative result runs
 * FUN_06016724(argument) and returns 1, a negative one reports
 * FUN_0602c84c(3, 2, 5) and returns 0.  With the flag clear it returns 0.
 * Both the counter (mov.b) and the table entry (mov.b @(r0,r5)) are loaded
 * sign-extended, hence the s8 types. */
extern s32  FUN_06017fdc(s32 counter, s32 entry);
extern void FUN_06016724(u32 arg);
extern void FUN_0602c84c(s32 a, s32 b, s32 c);

#define G_0609AB01 (*(volatile u8 *)0x0609AB01)
#define G_060BFC30 (*(const volatile s8 *)0x060BFC30)
#define G_060BFC51 ((const volatile s8 *)0x060BFC51)

u32 FUN_0601638a(u32 arg)
{
    s32 counter;
    s32 entry;

    if (G_0609AB01 == 0)
        return 0;

    G_0609AB01 = 0;
    counter = G_060BFC30;
    entry = G_060BFC51[(s8)(counter * 10)];

    if (FUN_06017fdc(counter, entry) >= 0) {
        FUN_06016724(arg);
        return 1;
    }

    FUN_0602c84c(3, 2, 5);
    return 0;
}
