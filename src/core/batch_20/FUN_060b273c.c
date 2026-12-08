/* ROM 0x060B273C */
// @func 0x060B273C DECOMPILED
#include "sh2.h"

/* Three-buffer command helper used all over the B-rank code:
 * FUN_060B7A48(buf) initialises an 8-byte request block,
 * FUN_060B7A5A(cmd, buf_a, buf_b) runs it, FUN_060B7828(code) reports a
 * status. */
extern void FUN_060b7a48(u32 buf);
extern s32 FUN_060b7a5a(s32 a, u32 b, u32 c);
extern void FUN_060b7828(u32 a0);

/* Issues command 0 and publishes the low 24 bits of its 8-byte result.
 *
 * Frame: 24 bytes. sp+0 holds the caller's pointer (`mov.l r4,@r15`), sp+4
 * holds the command's return value, sp+8..sp+15 is the second buffer and
 * sp+16..sp+23 the first one:
 *
 *   FUN_060b7a48(sp + 16);            (`r4 = r15; add #16,r4` in the
 *                                      `jsr` delay slot)
 *   *(u8 *)(sp + 16) = 6;             (`mov #6,r3`, then `mov.b r3,@r2`)
 *   r = FUN_060b7a5a(0, sp + 16, sp + 8);
 *                                     (r4 = 0 in the delay slot, r5 = sp+16,
 *                                      r6 = sp+8 computed just before)
 *   *out = *(u32 *)(sp + 8);
 *   *out = *out & 0x00FFFFFF;         (pool 0x00FFFFFF; the word is re-read
 *                                      from *out before the mask)
 *   FUN_060b7828(0x0000FFFD);         (pool r4)
 *   return r;
 *
 * The command word (6) is written *after* FUN_060b7a48 has filled the same
 * buffer, so the two bytes from the initialiser are overwritten by the
 * command bytes only where the callee does not touch them. */
s32 FUN_060b273c(u32 *out)
{
    u32 buf[4];
    u8 *lo = (u8 *)buf;                 /* sp + 8  */
    u8 *hi = (u8 *)buf + 8;             /* sp + 16 */
    s32 r;

    FUN_060b7a48((u32)hi);
    hi[0] = 6;
    r = FUN_060b7a5a(0, (u32)hi, (u32)lo);

    out[0] = *(volatile u32 *)lo;
    out[0] = out[0] & 0x00FFFFFFu;

    FUN_060b7828(0x0000FFFDu);
    return r;
}
