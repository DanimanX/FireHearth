/* ROM 0x0600CFD4 */
// @func 0x0600CFD4 DECOMPILED
#include "sh2.h"

extern void FUN_0600d01c(void *out4, void *out0, s32 a, s32 b, s32 c);

/* Fills p+40 / p+44 from a two-word scratch area that FUN_0600d01c is asked
 * to fill, passing the byte at p+24 and two sign-extended byte arguments.
 *
 * Frame after `add #-16,r15`: sp+0 = r5, sp+4 = r5 (both start as copies of
 * the same word and are handed to FUN_0600d01c as its two out-pointers),
 * sp+8 = (u8)r6, sp+12 = (u8)r7.  Then:
 *   0x0600CFE8..0x0600CFEC  r3 = (s8)sp+12 (= the u8 r7 argument, `mov.b`
 *                           sign-extends), pushed as the fifth argument;
 *   0x0600CFF0..0x0600CFF4  r7 = (s8)sp+12 after the push, i.e. sp+8 = the
 *                           u8 r6 argument, `mov.b` again sign-extends;
 *   0x0600CFF8  r5 = sp+4  -> &word at sp+0  (first out-pointer);
 *   0x0600CFFA  r4 = sp+8  -> &word at sp+4  (second out-pointer);
 *   0x0600CFFE  r6 = *(u8 *)(p + 24) in the `bsr` delay slot (`mov #24,r0`
 *               first, so the load is at r14+24 = p+24).
 * After the call: r2 = sp+8 = the word at sp+4 -> p+40, r3 = sp+4 = the word
 * at sp+0 -> p+44 (`mov.l` stores).
 * r0 is never set as a return value; r4 (= p here, kept in r14) is the only
 * pointer argument, so the signature is (u32 p, u32 v, u8, u8) -> void. */
void FUN_0600cfd4(u32 p, u32 v, u8 a, u8 b)
{
    u32 w0;                                 /* sp+0, first out-pointer  */
    u32 w4;                                 /* sp+4, second out-pointer */
    u8  ba;                                 /* sp+8                     */
    u8  bb;                                 /* sp+12                    */

    ba = a;                                 /* mov.b r0,@(8,r15)  */
    bb = b;                                 /* mov.b r0,@(12,r15) */
    w0 = v;                                 /* mov.l r5,@r15      */
    w4 = v;                                 /* mov.l r5,@(4,r15)  */

    FUN_0600d01c(&w4, &w0, (s32)(s8)*(volatile u8 *)(p + 24),
                 (s32)(s8)ba, (s32)(s8)bb);

    *(volatile u32 *)(p + 40) = w4;          /* mov.l @(8,r15),r2 */
    *(volatile u32 *)(p + 44) = w0;          /* mov.l @(4,r15),r3 */
}
