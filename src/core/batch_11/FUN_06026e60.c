/* ROM 0x06026E60 */
// @func 0x06026e60 DECOMPILED
#include "sh2.h"

/* FUN_06026d64 returns only the low 16 bits in r0 (the caller emits
 * `exts.w r0,r0` itself), so it is declared as a 32-bit return and the
 * sign extension is spelled out here. */
extern u32 FUN_06026d64(u32 *);
extern s32 FUN_06006938(u32 *);

/* Reports the sign-extended 16-bit result of FUN_06026d64 when non-zero;
 * otherwise tail-calls FUN_06006938 with its own argument. */
s32 FUN_06026e60(u32 *a0)
{
    s32 r = (s16)FUN_06026d64(a0);

    if (r != 0) {
        return r;
    }
    return FUN_06006938(a0);
}
