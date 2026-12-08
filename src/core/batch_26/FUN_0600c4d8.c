/* ROM 0x0600C4D8 */
// @func 0x0600C4D8 DECOMPILED
#include "sh2.h"

/* Calls two sub-object routines around a saved/restored block of three words.
 *
 *   0x0600C4E0  mov.w r6,@r15          -- the halfword argument is spilled
 *   0x0600C4E4  mov.l @(40,r14),r2 ... -- obj[40..48] copied to the frame
 *   0x0600C4F2  mov.w @r15,r6 / shll16 -- callee gets the argument << 16
 *   0x0600C4F6  bsr FUN_0600c484 (r4 = obj, r5 = untouched second argument)
 *   0x0600C4FA  bsr FUN_0600c516 (r4 = obj)
 *   0x0600C4FE  obj[40..48] restored from the frame
 *
 * The frame is 16 bytes: the spilled halfword at +0, the three saved words at
 * +4, +8, +12.  The `shll16` in the `bsr` delay slot makes the third argument
 * of FUN_0600c484 `(u32)arg << 16`. */
extern void FUN_0600c484(u8 *obj, u32 a, u32 b);
extern void FUN_0600c516(u8 *obj);

void FUN_0600c4d8(u8 *obj, u32 a, u16 b)
{
    u32 w0, w1, w2;

    w0 = *(volatile u32 *)(obj + 40);
    w1 = *(volatile u32 *)(obj + 44);
    w2 = *(volatile u32 *)(obj + 48);
    FUN_0600c484(obj, a, (u32)b << 16);
    FUN_0600c516(obj);
    *(volatile u32 *)(obj + 40) = w0;
    *(volatile u32 *)(obj + 44) = w1;
    *(volatile u32 *)(obj + 48) = w2;
}
