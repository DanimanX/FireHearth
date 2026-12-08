/* ROM 0x0600F9BA */
// @func 0x0600F9BA DECOMPILED
#include "sh2.h"

extern u32 FUN_06007ba2(u32);
extern u32 FUN_06007bac(void);

/* Clears the bits selected by pool[0x0600FA26] (= 0x7FFF) in 16 halfwords:
 *   r4 = (u8)r4 * 16        `mov.b r4,@r15` / `mov.b @r15,r4` / `extu.b` /
 *                           `shll2` / `shll2`; the jsr delay slot does the
 *                           second `shll2`
 *   r0 = FUN_06007ba2(r4)   index table lookup
 *   mask = mov.w 0x0600FA26
 *   The loop from 0x0600F9D4 clears two words per pass and passes
 *   `add #2,r5` against 16, i.e. 8 passes x 2 words = 16 halfwords, with the
 *   `add #2,r6` in the `bf/s` delay slot advancing the pointer.
 *   Then `jmp @r3` to FUN_06007bac with no arguments, so its result is this
 *   function's result. */
u32 FUN_0600f9ba(u32 index)
{
    u16 *p;
    u16 mask;
    u32 i;

    p = (u16 *)FUN_06007ba2((u32)(u8)index * 16);
    mask = sh2_rd16(0x0600FA26);
    for (i = 0; i < 16; i++)
        p[i] = p[i] & mask;
    return FUN_06007bac();
}
