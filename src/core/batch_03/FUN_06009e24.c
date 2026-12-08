/* ROM 0x06009E24 */
// @func 0x06009E24 DECOMPILED
#include "sh2.h"

extern s32 FUN_0600a0b4(void);

/* Negated predicate; here the `tst` runs before pr is popped (scheduling
 * difference, same result). */
s32 FUN_06009e24(void)
{
    return FUN_0600a0b4() == 0;
}
