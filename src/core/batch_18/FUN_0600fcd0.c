/* ROM 0x0600FCD0 */
// @func 0x0600FCD0 DECOMPILED
#include "sh2.h"

extern u32 FUN_06007ba2(u32 i);
extern void FUN_06007bac(void);

/* Copies 16 halfwords (32 bytes) from the table at 0x0609ABDE into the
 * 32-byte window that FUN_06007ba2 selects for this index, then falls through
 * to FUN_06007bac through `jmp @r2` (pr is restored in the delay slot, so this
 * is a tail call).
 *
 *   `mov.b r4,@r15` / `mov.b @r15,r4` / `extu.b` / `shll2` / (jsr delay)
 *   `shll2` -- the index is narrowed to a byte and multiplied by 16, so the
 *   argument of FUN_06007ba2 is (u8)index * 16, i.e. element 16 * index of a
 *   u16 array (FUN_06007ba2 doubles its argument again).
 *   Loop 0x0600FCEC..0x0600FCFE: two `mov.w @r14+,r3` loads per iteration
 *   into two consecutive `mov.w r3,@r5` stores, r5 advancing by 2 both at
 *   0x0600FCF6 and in the `bf/s` delay slot at 0x0600FCFE, so 4 bytes move
 *   per iteration; the counter r4 grows by 2 and is sign-extended
 *   (`exts.b r4,r2`) before `cmp/ge r6,r2` against r6 = 16 -- 8 iterations,
 *   hence 16 halfwords.  The `(s8)` cast keeps the sign-extended compare.
 * After the loop r4 = 16 and r5 = destination + 32, but the tail call passes
 * neither: FUN_06007bac takes no arguments. */
void FUN_0600fcd0(u8 index)
{
    volatile u16 *dst;
    volatile u16 *src;
    s32 i;

    dst = (volatile u16 *)FUN_06007ba2((u32)index * 16u);
    src = (volatile u16 *)0x0609ABDEu;

    for (i = 0; (s8)i < 16; i += 2) {        /* exts.b r4,r2 / cmp/ge */
        dst[i] = src[i];                    /* mov.w @r14+ / mov.w r3,@r5 */
        dst[i + 1] = src[i + 1];
    }

    FUN_06007bac();                         /* jmp @r2, pr restored */
}
