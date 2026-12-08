/* ROM 0x0600F980 */
// @func 0x0600F980 DECOMPILED
#include "sh2.h"

extern u32 FUN_06007ba2(u32 i);
extern void FUN_06007bac(void);

/* Marks a 32-byte block of the table returned by FUN_06007BA2.
 *   The byte argument is truncated and re-read from the frame (`mov.b r4,@r15`
 *   / `mov.b @r15,r4` / `extu.b`), then scaled by 16 (`shll2` twice, the
 *   second one in the `jsr` delay slot) and used as FUN_06007BA2's index,
 *   which multiplies it by two bytes per element -- i.e. a 32-byte stride.
 *   The returned pointer is kept in r6.  The loop counter r5 runs
 *   2, 4, ... 14 (`add #2,r5` at the loop head, `exts.w` + `cmp/ge #16` at
 *   the tail) and each iteration ORs 0x8000 (pool 0x0600FA58, not a `mov`
 *   immediate) into two consecutive words, advancing r6 by four: fourteen
 *   words in total.
 *   The epilogue is a tail call: `jmp @FUN_06007BAC` with `lds.l @r15+,pr` in
 *   the delay slot, so FUN_06007BAC sets the halfword 1 at 0x0608F0A6. */
void FUN_0600f980(u32 index)
{
    u16 *p = (u16 *)FUN_06007ba2((u32)(u8)index << 4);
    s32 i;

    for (i = 2; i < 16; i += 2) {
        *(volatile u16 *)p |= 0x8000;
        *(volatile u16 *)(p + 1) |= 0x8000;
        p += 2;
    }

    FUN_06007bac();
}
