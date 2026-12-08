/* ROM 0x0601B2F2 */
// @func 0x0601B2F2 DECOMPILED
#include "sh2.h"

extern void FUN_0600ac00(u8 *);
extern s32 FUN_0601b368(u8 *);
extern s32 FUN_0601b5fc(u8 *);

/* Guards the FUN_0600ac00 call behind two flag bytes at 0x060BFBB8 and
 * 0x060BFBB9 (both must be non-zero, `bt/s` on the first test skips the
 * second load), runs the two probes, and reports 1 if either returned
 * non-zero. Only when both return zero does it clear obj[0x92] -- the
 * `mov.w 0x601b346` literal is 0x0092 -- and return 0. */
s32 FUN_0601b2f2(u8 *obj)
{
    s32 a;
    s32 b;

    if (*(volatile u8 *)0x060BFBB8 != 0) {
        if (*(volatile u8 *)0x060BFBB9 != 0)
            FUN_0600ac00(obj);
    }

    a = FUN_0601b368(obj);
    b = FUN_0601b5fc(obj);

    if (a == 0 && b == 0) {
        obj[0x92] = 0;
        return 0;
    }
    return 1;
}
