/* ROM 0x060B4862 */
// @func 0x060B4862 DECOMPILED
#include "sh2.h"

extern void FUN_060b553a(s32 code);
extern s32  FUN_060ba2dc(s32 idx, u32 base);

#define G_060C46C8 (*(u32 *)0x060C46C8)

/* Validates one entry of the table rooted at 0x060C46C8 (offset by the word
 * literal 0x060B488A = 0x0098):
 *
 *   if (*(u32 *)(p + 8) == 0 || *(u32 *)p != 1) { FUN_060b553a(-8); return 0; }
 *   if (idx < 0 || *(s32 *)(p + 12) <= idx)     { FUN_060b553a(-9); return 0; }
 *   t = FUN_060ba2dc(idx, *(u32 *)(p + 8));      (r5 = the pointer, r4 = idx)
 *   FUN_060b553a(0);
 *   return t + 12;                               (pool 0x060B490C = 0x060BA2DC)
 *
 * The two failures return through `mov #0,r0` after the `bsr`; the success path
 * spills the callee's result to the frame because the second call clobbers r0.
 * FUN_060BA2DC computes 48 * idx + base, i.e. `p + 8` is the table base and
 * `p + 12` its entry count.  The recorded size 0x58 stops at the inline pool at
 * 0x060B488A; the epilogue ends at 0x060B48C2. */
u8 *FUN_060b4862(s32 idx)
{
    u8 *p = (u8 *)(G_060C46C8 + 152);
    u32 t;

    if (*(u32 *)(p + 8) == 0 || *(u32 *)p != 1) {
        FUN_060b553a(-8);
        return 0;
    }

    if (idx < 0 || *(s32 *)(p + 12) <= idx) {
        FUN_060b553a(-9);
        return 0;
    }

    t = (u32)FUN_060ba2dc(idx, *(u32 *)(p + 8));
    FUN_060b553a(0);

    return (u8 *)(t + 12);
}
