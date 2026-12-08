/* ROM 0x0600DAB0 */
// @func 0x0600DAB0 DECOMPILED
#include "sh2.h"

/* Initialiser for the 0x14-offset sub-object of the record in r4:
 *   FUN_0600affc(p + 0x14, 0x06058490);    (r5 = pool word 0x0600DB98)
 *   FUN_0600b006(p + 0x14, 0x060584B0);    (r5 = pool word 0x0600DBA0)
 *   FUN_0600b07c(p + 0x14, 8, 0, 0x060584D0, 0x060584E0);
 *        (r5 = 8, r6 = 0, r7 = pool 0x0600DBAC, 5th argument pushed on the
 *         stack: `mov.l r3,@-r15` with r3 = pool 0x0600DBA8, popped by the
 *         `add #4,r15` after the call)
 * The three constants are plain High Work RAM addresses, most likely data
 * tables handed to the sub-object (FUN_0600b07c stores them at +0x48..+0x54
 * of that sub-object). Nothing is returned. */
extern void FUN_0600affc(u8 *p, u32 v);
extern void FUN_0600b006(u8 *p, u32 v);
extern void FUN_0600b07c(u8 *p, u16 a, u16 b, u32 c, u32 d);

void FUN_0600dab0(u8 *p)
{
    FUN_0600affc(p + 0x14, 0x06058490);
    FUN_0600b006(p + 0x14, 0x060584b0);
    FUN_0600b07c(p + 0x14, 8, 0, 0x060584d0, 0x060584e0);
}
