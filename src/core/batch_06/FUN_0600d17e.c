/* ROM 0x0600D17E */
// @func 0x0600D17E DECOMPILED
#include "sh2.h"

/* Signed-byte index into a u16 table at 0x06058168; negative indices are
 * rejected. The load is a `mov.w`, i.e. zero-extended. */
#define TBL_06058168_AT(i) (*(volatile u16 *)(0x06058168u + (u32)(i)))

u32 FUN_0600d17e(s32 a0)
{
    s8 idx = (s8)a0;

    if (idx < 0)
        return 0;
    return TBL_06058168_AT((s32)idx * 2);
}
