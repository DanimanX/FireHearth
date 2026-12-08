/* ROM 0x060B89A8 */
// @func 0x060B89A8 DECOMPILED
#include "sh2.h"

extern u32 FUN_060bf4f6(u32, u32, u32);

/* Records arg 2 in the +0x2C word of the object header, then re-enters
 * FUN_060bf4f6 with its arguments (-1, -1) when the state word at +0x38 is 4
 * (`jmp @r3` with the pr reload in the delay slot; r4 is still the object). */
void FUN_060b89a8(u32 obj, u32 v)
{
    u32 hdr = *(volatile u32 *)obj;

    *(volatile u32 *)(hdr + 44) = v;
    if (*(volatile u32 *)(hdr + 0x38) == 4)
        FUN_060bf4f6(obj, (u32)-1, (u32)-1);
}
