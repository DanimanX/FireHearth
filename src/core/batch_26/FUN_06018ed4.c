/* ROM 0x06018ED4 */
// @func 0x06018ED4 DECOMPILED
#include "sh2.h"

/* Per-frame mode handler.  r3 = 0x060BFBCC supplies the current mode word:
 *
 *   mode = *(u16 *)0x060BFBCC;            -- `mov.w @r3,r0`, kept in r4
 *   if (mode == 1 || mode == 51) return;  -- both leave through 0x06018F34
 *   if (FUN_06018e5a(mode) == 0 && *(u32 *)0x060A4928 == 0) return;
 *
 * then two "test bit, toggle through FUN_0601d1e4" steps on the byte at
 * 0x060BFC30 (r14):
 *
 *   if (*(u16 *)0x060A4818 & *(u16 *)0x060BFBCA)
 *       *p = FUN_0601d1e4(*p, 1);
 *   if (*(u16 *)0x060A4818 & *(u16 *)0x060BFBC8)
 *       *p = FUN_0601d1e4(*p, -1);
 *
 * The byte load of *p sits in the `jsr` delay slot and the byte store right
 * after the call, so the value handed over is the one read before the call;
 * `mov.b` sign-extends, hence the s8 type.
 * The routine ends with `lds.l @r15+,pr / bra FUN_060190e0` - a tail call
 * whose argument (r4) is whatever the last call left there. */
extern s32 FUN_06018e5a(s32 mode);
extern u8 FUN_0601d1e4(s32 value, s32 step);
extern void FUN_060190e0(void);

#define G_060A4818 (*(volatile u16 *)0x060A4818)
#define G_060BFBC8 (*(volatile u16 *)0x060BFBC8)
#define G_060BFBCA (*(volatile u16 *)0x060BFBCA)
#define G_060BFC30 (*(volatile s8 *)0x060BFC30)
#define G_060A4928 (*(volatile u32 *)0x060A4928)

void FUN_06018ed4(void)
{
    s32 mode = *(volatile s16 *)0x060BFBCC;

    if (mode == 1 || mode == 51)
        return;
    if (FUN_06018e5a(mode) == 0 && G_060A4928 == 0)
        return;
    if (G_060A4818 & G_060BFBCA)
        G_060BFC30 = FUN_0601d1e4(G_060BFC30, 1);
    if (G_060A4818 & G_060BFBC8)
        G_060BFC30 = FUN_0601d1e4(G_060BFC30, -1);
    FUN_060190e0();
}
