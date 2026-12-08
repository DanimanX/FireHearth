/* ROM 0x06009A0E */
// @func 0x06009A0E DECOMPILED
#include "sh2.h"

extern s32 FUN_06009a1c(void);

/* Negated predicate: `tst r0,r0` + `movt r0` turns the callee's result into
 * "zero" (1) / "non-zero" (0) after pr is restored. */
s32 FUN_06009a0e(void)
{
    return FUN_06009a1c() == 0;
}
