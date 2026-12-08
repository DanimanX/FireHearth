/* ROM 0x0603FFA6 */
// @func 0x0603FFA6 DECOMPILED
#include "sh2.h"

extern void FUN_0602c84c(u32 a0, u32 a1, u32 a2);
extern void FUN_0603f664(u8 *p, s32 n, s32 step);
extern void FUN_06005b24(void);

/* Steps a phase byte and, while it stays below 2, plays ten records.
 *
 *   if (p[0] >= 4) p[0] -= 4;            (`mov.b @r13,r3` is sign-extended,
 *                                          `cmp/ge` against `mov #4,r2`,
 *                                          then `mov.b @r13,r1` - also
 *                                          sign-extended - minus 4, stored
 *                                          back as a byte)
 *   if (p[0] == 1) FUN_0602c84c(0, 0, 1);
 *   if (p[0] < 2) {                      (`cmp/ge` against 2)
 *       for (i = 1; i <= 10; i += 2) {
 *           FUN_0603f664(p + 4, i, 10);  (r4 = r13, `add #4,r4` in the bsr
 *                                         delay slot)
 *           FUN_06005b24();
 *           FUN_0603f664(p + 4, i + 1, 10);
 *           FUN_06005b24();
 *       }
 *   }
 *
 * The loop counter is r14 = 1, incremented after each of the two calls, and
 * the exit test is `cmp/gt r11,r2` with r11 = 10 on the `exts.w` of r14, so
 * the calls run for 1..10 two per iteration. r6 = 10 and r4 = r13 are
 * reloaded before each `bsr`. */
void FUN_0603ffa6(u8 *p)
{
    s16 i;

    if ((s8)*(volatile u8 *)p >= 4)
        *(volatile u8 *)p = (u8)(*(volatile u8 *)p - 4);

    if (*(volatile u8 *)p == 1)
        FUN_0602c84c(0, 0, 1);

    if ((s8)*(volatile u8 *)p < 2) {
        for (i = 1; i <= 10; i += 2) {
            FUN_0603f664(p + 4, i, 10);
            FUN_06005b24();
            FUN_0603f664(p + 4, i + 1, 10);
            FUN_06005b24();
        }
    }
}
