/* ROM 0x060400B2 */
// @func 0x060400B2 DECOMPILED
#include "sh2.h"

/* Steps an animation/game object up to |count| times, aborting early on any of
 * the three work flags.
 *
 * Evidence:
 *   r13 = arg1 (the object), r14 = arg2 (count) and r12 keeps the original
 *   count: `mov r5,r14` / `mov r5,r12`, `exts.w r14,r3` / `cmp/pz` / `bt/s`
 *   with `neg r14,r14` taken only when the low half of arg2 is negative.
 *   Loop test at 0x60400F6: `exts.w r14,r2` / `tst r2,r2` / `bf 0x60400d4`,
 *   preceded by the initial `bra 0x60400f6`.
 *   Body: pool 0x0604028C = 0x060A48F9 `mov.b @r11` / `tst` and `mov.b
 *   @(3,r13)` / `tst`, both `bf` to the epilogue; then pool 0x06040284 =
 *   0x06005B24 is called with no arguments, `bsr 0x603F634` receives r13 in
 *   its delay slot, then `exts.w r12,r3` / `cmp/pl` guards `mov.b @(2,r13)`;
 *   a non-zero byte also jumps to the epilogue. `add #-1,r14` is the step.
 *   The routine returns nothing. */
extern void FUN_06005b24(void);
extern void FUN_0603f634(u8 *obj);

#define G_060A48F9 (*(volatile u8 *)0x060A48F9)

void FUN_060400b2(u8 *obj, s32 count)
{
    s32 i = count;

    if ((s16)i < 0)
        i = -i;

    while ((s16)i != 0) {
        if (G_060A48F9 != 0)
            break;
        if (obj[3] != 0)
            break;
        FUN_06005b24();
        FUN_0603f634(obj);
        if ((s16)count > 0 && obj[2] != 0)
            break;
        i--;
    }
}
