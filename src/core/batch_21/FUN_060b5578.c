/* ROM 0x060B5578 */
// @func 0x060B5578 DECOMPILED
#include "sh2.h"

/* Linear search of the 32-bit array hung off the work-RAM pointer at
 * 0x060C46C8 (pool 0x060B55E0).
 *
 *   mov.l @r6,r6 / add #52,r6   -> base = *0x060C46C8 + 52
 *   bra 0x060B5596 / mov #0,r5  -> i = 0, test the count first
 *   body: r2 = base + i*4 (`shll2 r2 / add r3,r2`) and `mov.l @r2,r2`;
 *        `cmp/eq r2,r4 / bf` -> break on equality
 *   head: `mov #96,r0 / mov.l @(r0,r6),r2 / cmp/ge r2,r5 / bf body`
 *        -> loop while i < base[24] (count at +96)
 *   exit: `mov #96,r0 / mov.l @(r0,r6),r2 / cmp/eq r2,r5 / bf` :
 *        if i == count the index is replaced by -1 (`mov #-1,r5`)
 *   `rts` returns `mov r5,r0`.
 * The comparisons are signed and the table entries unsigned. */
s32 FUN_060b5578(u32 value)
{
    u32 base = *(vu32 *)0x060C46C8u + 52;
    s32 i;

    for (i = 0; ; i++) {
        if (i >= (s32)*(vu32 *)(base + 96))
            break;
        if (*(vu32 *)(base + (u32)i * 4) == value)
            break;
    }
    if (i == (s32)*(vu32 *)(base + 96))
        i = -1;
    return i;
}
