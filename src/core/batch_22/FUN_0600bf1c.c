/* ROM 0x0600BF1C */
// @func 0x0600BF1C DECOMPILED
#include "sh2.h"

/* Forwards two caller-supplied words plus three words derived from the 12-byte
 * record `src` to FUN_0600BFD6.
 *
 * Evidence:
 *   r4/r5 are never written here, so they are this function's first two
 *   arguments and are passed straight through.
 *   pool 0x0600C008 = 0x060A1458 (HIGH_WORK_RAM) is the 8-byte base pair
 *   (`mov.l @r7` / `@(4,r7)`); pool 0x0600C00C = 0xFFFF0000 masks both with
 *   `and`, so only their high halves are subtracted.
 *   `mov.l @r14` / `sub r3,r2` -> src[0] - (base[0] & 0xFFFF0000)
 *   `mov.l @(4,r14)` / `and r3,r6` / `sub r6,r2`
 *                              -> src[1] - (base[1] & 0xFFFF0000)
 *   `mov.l @(8,r14)` is pushed (`mov.l r3,@-r15`), so it is the fifth
 *   argument, landing in r6/r7 -> `mov.l @(8,r15),r7` / `@(4,r15),r6` after
 *   the push, i.e. callee args are (a, b, d0, d1, src[2]).
 *   The callee's r0 is returned untouched (no store to r0 after the bsr). */
extern u32 FUN_0600bfd6(u32 a, u32 b, u32 d0, u32 d1, u32 e);

#define HIGH_WORK_RAM 0x060A1458u

u32 FUN_0600bf1c(u32 a, u32 b, const u32 *src)
{
    u32 d0 = src[0] - (sh2_rd32(HIGH_WORK_RAM) & 0xFFFF0000u);
    u32 d1 = src[1] - (sh2_rd32(HIGH_WORK_RAM + 4) & 0xFFFF0000u);

    return FUN_0600bfd6(a, b, d0, d1, src[2]);
}
