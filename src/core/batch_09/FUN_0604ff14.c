/* ROM 0x0604FF14 */
// @func 0x0604FF14 DECOMPILED
#include "sh2.h"

extern s32 FUN_0600cb32(void);

/* Compares the value returned by FUN_0600cb32() against 0x900 and yields 1
 * while it stays below that limit, 0 once it reaches it.  The compare is
 * signed: `mov.w` sign-extends the 0x0900 literal and the branch is `cmp/ge`. */
s32 FUN_0604ff14(void)
{
    if (FUN_0600cb32() < 0x900)
        return 1;
    return 0;
}
