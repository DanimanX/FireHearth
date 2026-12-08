/* ROM 0x060B242E */
// @func 0x060B242E DECOMPILED
#include "sh2.h"

extern s32 FUN_060b2486(u32 *);
extern void FUN_060b7b24(u32 *, u32);

/* Looks the argument up and classifies its first byte.
 *   r4 (the argument) is spilled to the frame before `mov r15,r4` / `bsr`
 *   with `add #4,r4` in the delay slot, so FUN_060b2486 is handed the frame
 *   slot at +4 and the argument stays in the slot at +0; a non-zero result is
 *   returned as-is (`mov r0,r14` / `tst` / `bt`).
 *   pool[0x060B250C] = 0x060B7B24  called with (frame + 4, argument)
 *   `mov.l @r15,r4` / `mov.b @r4,r4` / `extu.b` loads the argument's byte
 *   mov.w 0x060B2508 (16-bit) = 0x00FF  compared with `cmp/eq`
 *   `mov #32,r3; and r4,r3; tst` selects the last arm
 * Result: -8 when the byte is 0x00FF or when bit 5 is clear, 0 otherwise, and
 * r14 (loaded with #0 before the branches) is the single exit value. */
s32 FUN_060b242e(u32 arg)
{
    u32 slot[3];
    s32 r;
    u8 b;

    slot[0] = arg;
    r = FUN_060b2486(&slot[1]);
    if (r != 0)
        return r;

    FUN_060b7b24(&slot[1], slot[0]);

    b = sh2_rd8(slot[0]);
    if (b == sh2_rd16(0x060B2508))
        return -8;
    if ((b & 32) == 0)
        return -8;
    return 0;
}
