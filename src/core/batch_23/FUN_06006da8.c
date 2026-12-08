/* ROM 0x06006DA8 */
// @func 0x06006DA8 DECOMPILED
#include "sh2.h"

/* Reads three words out of the object behind p and folds them into a
 * position:
 *
 *   FUN_060b4ae8(*(u32 *)(p + 12), &v0, &v1, &v2);
 *       (r4 = p[3], r5 = sp+0, r6 = sp+4, r7 = sp+8; the two stack spills at
 *        sp+24/sp+16/sp+12/sp+20 just keep the four incoming words - the
 *        fourth argument is only read back for the NULL test)
 *   if (a) *a = v0;                       (`mov.l @(16,r15)` / `tst` / `bt`)
 *   if (b) *b = v1;                       (`mov.l @(12,r15)`)
 *   if (c) *c = v2;                       (`mov.l @(20,r15)`)
 *   return (v1 - 1) * v0 + v2;            (`add #-1`, `mul.l`, `sts macl`,
 *                                           `add`; 32x32 -> low 32)
 *
 * `mul.l` is the signed multiply into MACL, so the fields are s32. */
extern void FUN_060b4ae8(u32 handle, u32 *a, u32 *b, u32 *c);

s32 FUN_06006da8(u8 *p, s32 *a, s32 *b, s32 *c)
{
    s32 v0;
    s32 v1;
    s32 v2;

    FUN_060b4ae8(*(volatile u32 *)(p + 12),
                 (u32 *)&v0, (u32 *)&v1, (u32 *)&v2);

    if (a != 0)
        *a = v0;
    if (b != 0)
        *b = v1;
    if (c != 0)
        *c = v2;

    return (v1 - 1) * v0 + v2;
}
