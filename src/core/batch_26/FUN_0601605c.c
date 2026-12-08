/* ROM 0x0601605C */
// @func 0x0601605C DECOMPILED
#include "sh2.h"

/* One-shot latch test.
 *
 *   if (*(u8 *)0x0609AB00 == 0) return 0;          -- `mov.b @r2,r1 / tst`
 *   c = obj[0xFB];                                 -- `mov.w 0x060160D4` = 0x00FB
 *   if (c != 2 || *(s8 *)0x060A48C0 <= *(s8 *)0x060BFC5E)
 *       FUN_06016678();
 *   *(u8 *)0x0609AB00 = 0;
 *   return 1;
 *
 * The two bytes at 0x060A48C0 and 0x060BFC5E are loaded with `mov.b` (so they
 * are sign-extended) and compared with `cmp/gt r2,r1`, i.e. the call is
 * skipped only when c == 2 and the first byte is greater than the second; the
 * signed comparison is kept.  `mov #1,r0` ends the routine (the `rts` delay
 * slot), `mov #0,r0` is the early exit. */
extern void FUN_06016678(void);

#define G_0609AB00 (*(volatile u8 *)0x0609AB00)

s32 FUN_0601605c(u32 obj)
{
    s8 c;

    if (G_0609AB00 == 0)
        return 0;
    c = *(volatile s8 *)(obj + 0xFB);
    if (c != 2 || *(volatile s8 *)0x060A48C0 <= *(volatile s8 *)0x060BFC5E)
        FUN_06016678();
    G_0609AB00 = 0;
    return 1;
}
