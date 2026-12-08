/* ROM 0x06006CF6 */
// @func 0x06006CF6 DECOMPILED
#include "sh2.h"

extern u32 FUN_060b285a(u32 *);
extern u32 FUN_06006d22(u32);

/* Probes with selector 3 kept in an 8-byte frame (mov #3,r2 / mov.l r2,@r3
 * with r3 = r15 / jsr FUN_060b285a with r4 = r15).  A non-zero answer means
 * "already installed" and the routine reports success without doing anything;
 * otherwise it runs the 1-argument initialiser and forwards its result. */
u32 FUN_06006cf6(void)
{
    u32 sel = 3;

    if (FUN_060b285a(&sel) != 0)
        return 0;
    return FUN_06006d22(1);
}
