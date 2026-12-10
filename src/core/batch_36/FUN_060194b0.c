/* ROM 0x060194B0 */
// @func 0x060194B0 DECOMPILED
#include "sh2.h"

/* Updates the active pad state at 0x060A4816 (held) and 0x060A4818 (trigger).
 * If FUN_0600613c() is non-zero or 0x060A4854 is negative, processes override
 * input from 0x060A4854 or copies live input from 0x060A13D0/0x060A13D2 when
 * 0x060A4928 is zero, optionally masking/clearing input based on 0x0609AB09,
 * 0x060BFC30, and 0x060BFC4A. */
extern s32 FUN_0600613c(void);

#define G_060A4854 (*(volatile s16 *)0x060A4854)
#define G_060A4818 (*(volatile u16 *)0x060A4818)
#define G_060A4816 (*(volatile u16 *)0x060A4816)
#define G_060A4928 (*(volatile u32 *)0x060A4928)
#define G_060A13D2 (*(volatile u16 *)0x060A13D2)
#define G_060A13D0 (*(volatile u16 *)0x060A13D0)
#define G_0609AB09 (*(volatile s8 *)0x0609AB09)
#define G_060BFC4A ((volatile s8 *)0x060BFC4A)
#define G_060BFC30 (*(volatile s8 *)0x060BFC30)

void FUN_060194b0(void)
{
    s16 ovr;

    if (FUN_0600613c() == 0 && G_060A4854 >= 0) {
        return;
    }

    ovr = G_060A4854;
    if (ovr != 0) {
        G_060A4818 = (u16)((u16)ovr ^ G_060A4816);
        G_060A4816 = (u16)G_060A4854;
        return;
    }

    if (G_060A4928 != 0) {
        return;
    }

    G_060A4818 = G_060A13D2;
    G_060A4816 = G_060A13D0;

    if (G_0609AB09 == 0) {
        return;
    }

    switch (G_060BFC30) {
    case 0:
        switch (G_060BFC4A[7]) {
        case 0:
            G_060A4818 = (u16)(G_060A4818 & 0x0FU);
            G_060A4816 = (u16)(G_060A4816 & 0x0FU);
            break;
        case 1:
        case 2:
            G_060A4816 = 0;
            G_060A4818 = 0;
            break;
        default:
            break;
        }
        break;
    case 1:
        switch (G_060BFC4A[17]) {
        case 0:
            G_060A4818 = (u16)(G_060A4818 & 0x0FU);
            G_060A4816 = (u16)(G_060A4816 & 0x0FU);
            break;
        case 1:
        case 2:
            G_060A4816 = 0;
            G_060A4818 = 0;
            break;
        default:
            break;
        }
        break;
    case 2:
        switch (G_060BFC4A[27]) {
        case 0:
        case 1:
            G_060A4816 = 0;
            G_060A4818 = 0;
            break;
        case 2:
            G_060A4818 = (u16)(G_060A4818 & 0x0FU);
            G_060A4816 = (u16)(G_060A4816 & 0x0FU);
            break;
        default:
            break;
        }
        break;
    default:
        break;
    }
}
