/* ROM 0x0603D73C */
// @func 0x0603D73C DECOMPILED
#include "sh2.h"

/* Forwards to FUN_0603BDBC with the third argument recomputed from a
 * double-buffered counter.
 *
 *   `mov.w r6,@r15` saves (u16) arg3 in the 4-byte frame.
 *   pool 0x0603D920 = 0x06074894  (a 16-bit flip flag)
 *   pool 0x0603D918 = 0x060A4D0A  (a byte)
 *   if ((byte & 7) == 0):
 *       flag == 0 ? flag = 1 : flag = 0
 *       (`mov.w @r14,r2 / tst r2,r2 / bf` then `mov #1,r1 / mov.w r1,@r14`
 *        or `mov #0,r0 / mov.w r0,@r14`)
 *   r6 = extu.w(saved arg3) << 1 + flag + 43
 *       (mov.w @r15,r6 / extu.w r6,r6 / shll r6 / add r3,r6 / add #43,r6)
 *   pool 0x0603D91C = 0x0603BDBC, and `jmp @r2` with `mov.l @r15+,r14` in
 *   the delay slot: a tail call with r4/r5 untouched. Hence void. */
extern void FUN_0603bdbc(u32 a1, u32 a2, u32 a3);

#define G_060A4D0A (*(vu8 *)0x060A4D0A)
#define G_06074894 (*(vu16 *)0x06074894)

void FUN_0603d73c(u32 a1, u32 a2, u32 a3, u32 a4)
{
    u16 v = (u16)a3;

    if ((G_060A4D0A & 7) == 0) {
        if (G_06074894 == 0)
            G_06074894 = 1;
        else
            G_06074894 = 0;
    }
    FUN_0603bdbc(a1, a2,
                 (u16)((u32)v * 2u + (u32)G_06074894 + 43u));
}
