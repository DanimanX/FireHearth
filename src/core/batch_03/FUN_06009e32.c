/* ROM 0x06009E32 */
// @func 0x06009E32 DECOMPILED
#include "sh2.h"

extern s32 FUN_0600a1fe(void);

/* Negated predicate over FUN_0600a1fe's result. */
s32 FUN_06009e32(void)
{
    return FUN_0600a1fe() == 0;
}
