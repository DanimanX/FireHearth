/* ROM 0x06026D8A */
// @func 0x06026d8a DECOMPILED
#include "sh2.h"

extern s32 FUN_06026d16(void);
extern s32 FUN_06006830(u32);

/* Tries FUN_06026d16 first; on 0 it forwards its own argument to
 * FUN_06006830 and returns that result. */
s32 FUN_06026d8a(u32 a0)
{
    s32 r = FUN_06026d16();

    if (r == 0) {
        r = FUN_06006830(a0);
    }
    return r;
}
