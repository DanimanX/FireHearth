/* ROM 0x060067CC */
// @func 0x060067cc DECOMPILED
#include "sh2.h"

/* 0x06085178 heads a small descriptor: word 0 = 1, word 4 = 0x0100,
 * word 8 = 0x06085184 (a pointer to the next stage). The result of the
 * registration call is kept as a halfword at 0x0608F0A0. */
#define G_06085178 (*(volatile u32 *)0x06085178)
#define G_0608517C (*(volatile u32 *)0x0608517C)
#define G_06085180 (*(volatile u32 *)0x06085180)
#define G_0608F0A0 (*(volatile u16 *)0x0608F0A0)

extern u32 FUN_060b4638(u32, u32, u32);
extern void FUN_06006c9c(void);

void FUN_060067cc(void)
{
    G_06085178 = 1;
    G_06085180 = 0x06085184;
    G_0608517C = 0x0100;
    G_0608F0A0 = (u16)FUN_060b4638(8, 0x06083FD8, 0x06085178);
    FUN_06006c9c();
}
