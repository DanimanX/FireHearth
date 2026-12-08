/* ROM 0x060BA324 */
// @func 0x060BA324 DECOMPILED
#include "sh2.h"

/* Poll loop around the mode-23 request path: raises the pending mask, retries
 * while the driver reports "busy", and maps the driver status codes onto the
 * negative error values used by its callers.
 *
 * Evidence:
 *   `mov.l 0x60ba394,r4` = 0x00030000 is the argument of pool 0x060BA398 =
 *   0x060BCE22, called before the loop.
 *   Loop at 0x60BA33A: r6 = sp (a 4-byte status local), r5 = 23, r4 = the
 *   saved argument (`mov.l @(4,r15)`), callee pool 0x060BA38C = 0x060BC9E0,
 *   i.e. FUN_060bc9e0(arg, 23, &status).  `cmp/eq #-5,r0` returns -7
 *   (`bra 0x60BA382` with `mov #-7,r0` in the delay slot).
 *   pool 0x060BA390 = 0x060BCC5C is called with no arguments;
 *   `cmp/eq #-12,r0` returns -22 and `cmp/eq #-16,r0` returns -25; a non-zero
 *   result (`tst r4,r4` / `bf 0x60BA33a`) repeats the loop.
 *   On zero, pool 0x060BA39C = 0x060BCE2A is called: -16 returns -25, a
 *   non-zero result returns -1 (`mov #-1,r0` in the `bra` delay slot), and
 *   otherwise `mov.l @r15,r0` returns the status word the driver filled in.
 *   The prologue reserves 8 bytes (`add #-8,r15`): status at sp, argument at
 *   sp+4. */
extern void FUN_060bce22(u32 mask);
extern s32 FUN_060bc9e0(u32 arg, u32 mode, u32 *status);
extern s32 FUN_060bcc5c(void);
extern s32 FUN_060bce2a(void);

s32 FUN_060ba324(u32 arg)
{
    u32 status;
    s32 r;

    FUN_060bce22(0x00030000u);

    for (;;) {
        r = FUN_060bc9e0(arg, 23, &status);
        if (r == -5)
            return -7;

        r = FUN_060bcc5c();
        if (r == -12)
            return -22;
        if (r == -16)
            return -25;
        if (r != 0)
            continue;

        r = FUN_060bce2a();
        if (r == -16)
            return -25;
        if (r != 0)
            return -1;
        return (s32)status;
    }
}
