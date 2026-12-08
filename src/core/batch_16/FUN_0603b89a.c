/* ROM 0x0603B89A */
// @func 0x0603B89A DECOMPILED
#include "sh2.h"

extern void FUN_0603c60c(u32, u32);

/* Picks one halfword out of a 24-byte table by index and publishes it.
 *   r5 = extu.w r4 (the index)
 *   pool[0x0603B910] = 0x060A93CC  table source; six `mov.l @(4n,r3)` /
 *                                  `mov.l r1,@(4n,r2)` pairs copy 24 bytes to
 *                                  the frame at r15+4 (r6 = r15+4)
 *   pool[0x0603B914] = 0x060A4CFE  the published halfword (r14)
 *   `mov.b @(1,r15),r0` reads the low byte of the saved halfword (big-endian:
 *   the byte at +1 is bits 7..0), then 3*byte (`shll`/`add`), `shll2` -> 12*byte
 *   and `exts.b`; `shll r5` makes the byte offset of entry n-1.
 *   `mov.w @(r0,r5),r0` fetches the entry and `mov.w r0,@r14` stores it.
 *   The index 0 case skips the lookup (`bt 0x0603B8E4`) and only re-publishes
 *   the old value through the call.
 * The `bsr` passes r4 = old halfword and r5 = halfword after the update (both
 * in the delay slot / prologue), so FUN_0603c60c(old, new). */
void FUN_0603b89a(u32 index)
{
    u32 table[6];
    u16 old;
    u16 n;
    u32 i;

    for (i = 0; i < 6; i++)
        table[i] = sh2_rd32(0x060A93CC + i * 4);

    old = sh2_rd16(0x060A4CFE);
    n = (u16)index;
    if (n != 0) {
        u32 off = (u32)(s8)(u8)((u8)old * 12);
        u32 at = off + ((u32)n - 1) * 2;

        sh2_wr16(0x060A4CFE, sh2_rd16((u32)table + at));
    }

    FUN_0603c60c(old, sh2_rd16(0x060A4CFE));
}
