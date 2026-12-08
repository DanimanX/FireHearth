/* ROM 0x0600BF50 */
// @func 0x0600BF50 DECOMPILED
#include "sh2.h"

/* Converts a 3-word vector to 16.16-fixed-point pixels into two halfwords:
 *   r = FUN_0600bf1c(&a, &b, v);   (r4 = sp+0, r5 = sp+4, r6 = the caller's
 *                                   third argument, never written here)
 *   *out_x = (s16)(((u32)a + 0x8000) >> 16);  (`add`, `shlr16`, `exts.w`)
 *   *out_y = (u16)(((u32)b + 0x8000) >> 16);  (`add`, `shlr16`, `mov.w`)
 * `shlr16` is a *logical* shift, hence the unsigned arithmetic: a negative
 * value must not be sign-propagated into the discarded low half.
 *   return r;                              (r0 from the bsr is left intact;
 *                                           the routine does not write r0)
 * 0x8000 is the pool word at 0x0600C010 (printed as "BIOS" by inspect_func
 * only because the value lands in the BIOS window; here it is plainly the
 * +0.5 rounding constant for the 16.16 -> integer conversion).
 * The third argument is a pass-through: FUN_0600bf1c reads it as a pointer to
 * the source vector (its own r6), and this routine never touches r6. */
extern s32 FUN_0600bf1c(s32 *out_x, s32 *out_y, s32 *v);

s32 FUN_0600bf50(u16 *out_x, u16 *out_y, s32 *v)
{
    s32 a;
    s32 b;
    s32 r = FUN_0600bf1c(&a, &b, v);

    *out_x = (s16)(((u32)a + 0x8000u) >> 16);
    *out_y = (u16)(((u32)b + 0x8000u) >> 16);
    return r;
}
