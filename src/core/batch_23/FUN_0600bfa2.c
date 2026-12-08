/* ROM 0x0600BFA2 */
// @func 0x0600BFA2 DECOMPILED
#include "sh2.h"

/* Samples two words through FUN_0600bf82 and stores them converted:
 *   FUN_0600bf82(&v0, &v1, p);     (r4 = sp+0, r5 = sp+4, r6 = the third
 *                                   incoming word, never touched here)
 *   *a = (u16)FUN_060b1bc4(v0);    (`mov.w r0,@r8`)
 *   *b = (u16)FUN_060b1bc4(v1);
 * FUN_0600bf82 (batch_10) clears word +8 of `p` while it runs FUN_0600bf1c,
 * so `p` is the object/state that FUN_0600bf1c samples. The two 16-bit
 * stores are `mov.w r0,@r8`, hence the u16 outputs. */
extern void FUN_0600bf82(u32 a, u32 b, u32 p);
extern s32 FUN_060b1bc4(u32 x);

void FUN_0600bfa2(u16 *a, u16 *b, u32 p)
{
    u32 v0;
    u32 v1;

    FUN_0600bf82((u32)&v0, (u32)&v1, p);

    *a = (u16)FUN_060b1bc4(v0);
    *b = (u16)FUN_060b1bc4(v1);
}
