/* ROM 0x06016724 */
// @func 0x06016724 DECOMPILED
#include "sh2.h"

extern void FUN_0600b006(u8 *, u32);

/* Selects the record for this object from its slot byte at +0xFB, then hands
 * it to FUN_0600b006 together with the object field block at +20.
 *
 * Indexing (all of it truncated to a byte and sign-extended, exactly as the
 * `exts.b` in the listing does):
 *   b   = (s8)obj[0xFB]
 *   a   = (s8)(b * 12)            ; shll, add, shll2 -> b*12
 *   c   = (s8)(b * 10)            ; shll2, add, shll  -> b*10
 *   idx = (s8)byte[0x060BFC51 + c]
 *   rec = *(u32 *)(0x0605A684 + a + 4*idx)
 * Then obj[12] = 9 and obj[14] = 0. */
void FUN_06016724(u8 *obj)
{
    s32 b = *(volatile s8 *)(obj + 0xFB);
    s32 a = (s8)(b * 12);
    s32 c = (s8)(b * 10);
    s32 idx = *(volatile s8 *)(0x060BFC51 + c);
    u32 rec = *(vu32 *)(0x0605A684 + a + 4 * idx);

    FUN_0600b006(obj + 20, rec);
    obj[12] = 9;
    obj[14] = 0;
}
