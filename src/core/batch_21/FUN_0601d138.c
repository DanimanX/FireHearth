/* ROM 0x0601D138 */
// @func 0x0601D138 DECOMPILED
#include "sh2.h"

/* Adds `delta` to the signed byte at +4 of the 10-byte record selected by
 * `id`, clamps the result and publishes it.
 *
 *   pool 0x0601D184 = 0x060BFC4A
 *   shll2 r5 / add r3,r5 / shll r5   -> id * 10 (record stride)
 *   exts.b r5,r5 / add r2,r5         -> rec = 0x060BFC4A + (s8)(id * 10)
 *   mov.b @(4,r5),r0 / add r4,r5 / exts.b r5,r4
 *       -> v = (s8)(rec[4] + delta)
 *   cmp/pl r4 / bt/s 0x0601D160 : only v > 0 reaches the upper clamp
 *   (v <= 0 -> `mov #0,r5`)
 *   mov.b @(3,r6),r0 / exts.b r6,r3 / cmp/ge r3,r4
 *       -> hi = (s8)rec[3]; if v >= hi, r5 = hi, else r5 keeps v
 *   mov.l @r15,r3 / mov.b r0,@(4,r3)  -> rec[4] = (u8)result
 *   pool 0x0601D194 = 0x060A48CE / mov.w r3,@r2  -> word work RAM = the
 *       sign-extended result
 *   rts delay `add #4,r15`; r0 was loaded with `exts.b r5,r0`, so the return
 *   value is the signed result as a full word. */
s32 FUN_0601d138(u32 delta, u32 id)
{
    u8 *rec = (u8 *)(0x060BFC4Au + (s32)(s8)(id * 10u));
    s32 v = (s8)((s32)(s8)rec[4] + (s32)delta);
    s32 hi = (s8)rec[3];
    s32 res;

    if (v > 0)
        res = (v >= hi) ? hi : v;
    else
        res = 0;
    rec[4] = (u8)res;
    *(vu16 *)0x060A48CE = (u16)res;
    return (s8)res;
}
