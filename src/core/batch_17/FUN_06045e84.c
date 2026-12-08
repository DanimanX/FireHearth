/* ROM 0x06045E84 */
// @func 0x06045E84 DECOMPILED
#include "sh2.h"

extern s32 FUN_0600c4d8(u32, u32, u32);

/* Asks FUN_0600c4d8 about the slot named by the byte argument: the mode word
 * comes from the 16-bit table at 0x06058150 indexed by that byte, and the
 * third argument is the object word at +0xEC (`mov.w 0x6045ee8` pool word).
 * A non-zero (sign-extended) byte result is reported as 1; otherwise the slot
 * byte is stored at obj+24 and 0 is returned. */
s32 FUN_06045e84(u32 obj, u32 slot)
{
    u8 s = (u8)slot;
    s32 r;

    r = FUN_0600c4d8(obj, (u32)(s32)(s16)*(volatile u16 *)(0x06058150 + 2 * s),
                     *(vu32 *)(obj + 0xEC));
    if ((s8)r != 0)
        return 1;

    *(vu8 *)(obj + 24) = s;
    return 0;
}
