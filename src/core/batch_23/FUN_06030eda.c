/* ROM 0x06030EDA */
// @func 0x06030EDA DECOMPILED
#include "sh2.h"

/* Advances a set of four 16-bit counters when more than 160 ticks have
 * accumulated, then re-derives three derived values:
 *
 *   d = *(u16 *)0x060A48E4 - *(u16 *)0x060A49A0;
 *   if (d >= 160) return 1;                 (`mov.w` loads, `sub`,
 *                                            `cmp/ge` against the inline word
 *                                            0x00A0 at 0x06030EFA)
 *   t = *(u16 *)0x060A499C + *(u16 *)0x060A499E;
 *   *(u16 *)0x060A499C = t;                 (`add r3,r2` then store; the
 *                                            later updates reload this word)
 *   *(u16 *)0x060A49A0 -= t;
 *   *(u16 *)0x060A49A4 -= t;
 *   *(u16 *)0x060A49A8 += t;
 *   FUN_06030744(*(u16 *)0x060A49A0, *(u16 *)0x060A49A2);
 *   FUN_060307aa(*(u16 *)0x060A49A4, *(u16 *)0x060A49A6);
 *   FUN_060308a6(*(u16 *)0x060A49A8, *(u16 *)0x060A49AA);
 *   return 0;
 *
 * The three calls each take r4/r5 = the pair of words around the updated
 * cell (0x...A0/A2, A4/A6, A8/AA); the second word of each pair is only read
 * as the argument, never stored. Return value 1 means "too early", 0 means
 * the tick block below was processed.
 *
 * NOTE ON THE SIZE: symbols.txt records 0x68 bytes (ends at 0x06030F42, in
 * the middle of the second block). The `bra` at 0x06030EF2 jumps over the
 * inline literal pool (0x06030EF6..0x06030F3A) to the continuation at
 * 0x06030F3C, which ends with `rts`/`mov.l @r15+,r14` at 0x06030F84/86. The
 * next symbol (FUN_06030f88) starts right after, so the whole routine is
 * reproduced here. */
#define G_060A48E4 (*(volatile u16 *)0x060A48E4)
#define G_060A499C (*(volatile u16 *)0x060A499C)
#define G_060A499E (*(volatile u16 *)0x060A499E)
#define G_060A49A0 (*(volatile u16 *)0x060A49A0)
#define G_060A49A2 (*(volatile u16 *)0x060A49A2)
#define G_060A49A4 (*(volatile u16 *)0x060A49A4)
#define G_060A49A6 (*(volatile u16 *)0x060A49A6)
#define G_060A49A8 (*(volatile u16 *)0x060A49A8)
#define G_060A49AA (*(volatile u16 *)0x060A49AA)

extern void FUN_06030744(u16 a, u16 b);
extern void FUN_060307aa(u16 a, u16 b);
extern void FUN_060308a6(u16 a, u16 b);

s32 FUN_06030eda(void)
{
    s32 d;
    u32 t;

    d = (s32)G_060A48E4 - (s32)G_060A49A0;
    if (d >= 160)
        return 1;

    t = (u32)G_060A499C + (u32)G_060A499E;
    G_060A499C = (u16)t;
    G_060A49A0 = (u16)(G_060A49A0 - t);
    G_060A49A4 = (u16)(G_060A49A4 - t);
    G_060A49A8 = (u16)(G_060A49A8 + t);

    FUN_06030744(G_060A49A0, G_060A49A2);
    FUN_060307aa(G_060A49A4, G_060A49A6);
    FUN_060308a6(G_060A49A8, G_060A49AA);

    return 0;
}
