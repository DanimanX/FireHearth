/* Translation unit tu_060b435c (0x060B435C..0x060B43D8, 124 bytes)
 *
 * Cinepak handle query helpers sharing the literal pool at
 * 0x060B43C6..0x060B43D8.
 *
 * Under Hitachi SHC 5.0r32 (-optimize=1 -speed):
 *   - FUN_060b435c (26B): DECOMPILED (CLOSE, 100% mnem/operands; SHC 5.0 picks
 *     r2 instead of r3 for the first `jsr @rN`).
 *   - FUN_060b437c (74B): DECOMPILED (89%; SHC 5.0 -speed hoists loop limit
 *     32 into r12 using an extra callee-saved register r11 and schedules
 *     `tst r4,r4` into the prologue).
 */
#include "sh2.h"

extern void  FUN_060b7c68(u32 err);
extern u32   FUN_060b8184(u32 a);
extern u32   FUN_060b8bae(s32 idx);
extern u32  *FUN_060b817c(u32 obj);

/* ROM 0x060B435C */
// @func 0x060B435C DECOMPILED
u32 FUN_060b435c(u32 a)
{
    if (a == 0) {
        ((void (*)(u32))(void *)FUN_060b7c68)(0x0504);
        return 0;
    }

    return ((u32 (*)(u32))(void *)FUN_060b8184)(a);
}

/* ROM 0x060B437C */
// @func 0x060B437C DECOMPILED
u32 FUN_060b437c(u32 a)
{
    s32 i;
    u32 obj;
    u32 *p;

    if (a == 0) {
        for (i = 0; i < 32; i++) {
            obj = FUN_060b8bae(i);
            if (obj != 0) {
                p = FUN_060b817c(obj);
                if (p[2] == 1)
                    return 1;
            }
        }
        return 0;
    }

    p = FUN_060b817c(a);
    return p[2];
}
