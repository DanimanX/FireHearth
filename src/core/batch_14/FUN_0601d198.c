/* ROM 0x0601D198 */
// @func 0x0601D198 DECOMPILED
#include "sh2.h"

/* Table of 10-byte records at 0x060BFC4A.  The index is multiplied by 10 with
 * shll2/add/shl and then truncated to a signed byte (exts.b), so the offset is
 * (s8)(n*10).  Bytes 1..4 of the record are written as 16-bit fields to
 * +4/+6/+8/+10 of the two blocks at 0x060A48D2 and 0x060A48C4, D2 first.
 *   mov.b @(1,r6),r0 / mov.w r0,@(4,r5) / mov.w r0,@(4,r7)
 * The byte load sign-extends, so the stored word is the sign-extended byte. */
#define G_060A48D2 ((volatile u8 *)0x060A48D2)
#define G_060A48C4 ((volatile u8 *)0x060A48C4)
#define T_060BFC4A ((const volatile u8 *)0x060BFC4A)

void FUN_0601d198(u32 n)
{
    const volatile u8 *rec = T_060BFC4A + (s8)(n * 10);
    s16 v;

    v = (s8)rec[1];
    *(volatile u16 *)(G_060A48D2 + 4) = v;
    *(volatile u16 *)(G_060A48C4 + 4) = v;
    v = (s8)rec[2];
    *(volatile u16 *)(G_060A48D2 + 6) = v;
    *(volatile u16 *)(G_060A48C4 + 6) = v;
    v = (s8)rec[3];
    *(volatile u16 *)(G_060A48D2 + 8) = v;
    *(volatile u16 *)(G_060A48C4 + 8) = v;
    v = (s8)rec[4];
    *(volatile u16 *)(G_060A48D2 + 0x0a) = v;
    *(volatile u16 *)(G_060A48C4 + 0x0a) = v;
}
