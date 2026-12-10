/* ROM 0x06040D8E */
// @func 0x06040D8E DECOMPILED
#include "sh2.h"

extern void FUN_0602c84c(s32 a0, s32 a1, s32 a2);
extern void FUN_06005b24(void);
extern void FUN_06040d1a(void);

#define G_060A13D2 (*(volatile u16 *)0x060A13D2)
#define G_060A4928 (*(volatile u32 *)0x060A4928)
#define G_060A695C (*(volatile s16 *)0x060A695C)
#define G_060A695E (*(volatile s16 *)0x060A695E)
#define G_060A6960 (*(volatile u8  *)0x060A6960)
#define G_060A6961 (*(volatile u8  *)0x060A6961)
#define G_060BFBB8 (*(volatile u8  *)0x060BFBB8)
#define G_060BFC49 (*(volatile u8  *)0x060BFC49)

/* Runs a two-item selection prompt anchored to win, toggling selection (0/1)
 * on pad bits 0/1 until confirm buttons (0x70) or the external abort state
 * trigger, then plays the confirm SFX, cleans up, and returns the selection. */
s32 FUN_06040d8e(u8 *win)
{
    s32 sel;
    u16 pad;

    sel = 0;
    G_060A6960 = 1;
    G_060A6961 = 0;
    G_060A695C = (s16)(*(s16 *)(win + 4) - 2);
    G_060A695E = (s16)(*(s16 *)(win + 6) + *(s16 *)(win + 22) - 32);

    for (;;) {
        pad = G_060A13D2;
        if ((pad & 1u) != 0 || (pad & 2u) != 0) {
            sel = 1 - sel;
            G_060A6960 = (u8)(sel + 1);
            G_060A695E = (s16)(*(s16 *)(win + 6) + *(s16 *)(win + 22) + (sel << 4) - 32);
            FUN_0602c84c(0, 15, 1);
        }

        FUN_06005b24();

        if (G_060BFBB8 != 0 && G_060A4928 != 0 && G_060BFC49 == 0) {
            break;
        }
        if ((G_060A13D2 & 0x70u) != 0) {
            break;
        }
    }

    FUN_0602c84c(0, 3, 0);
    FUN_06040d1a();
    G_060A6960 = (u8)0xFFu;
    return sel;
}
