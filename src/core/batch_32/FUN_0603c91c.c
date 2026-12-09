/* ROM 0x0603C91C */
// @func 0x0603C91C DECOMPILED
#include "sh2.h"

#define G_060A4D46 (*(u16 *)0x060A4D46)
#define G_060A4D48 (*(u16 *)0x060A4D48)
#define G_0603C9DE (*(u16 *)0x0603C9DE)
#define G_0603C9E0 (*(u16 *)0x0603C9E0)
#define G_0603C9E2 (*(u16 *)0x0603C9E2)
#define G_0603C9E4 (*(u16 *)0x0603C9E4)
#define G_0603C9E6 (*(u16 *)0x0603C9E6)
#define G_0603C9E8 (*(u16 *)0x0603C9E8)

extern void FUN_0603bdbc(u16 dest, u16 src, u16 count);
extern void FUN_0603bdf4(u16 dest, u16 src, u16 count, u16 param4);

void FUN_0603c91c(void)
{
    u16 base_a = G_060A4D46;
    u16 base_b = G_060A4D48;

    FUN_0603bdbc(base_a, base_b, G_060A4D48);

    FUN_0603bdf4(base_a, base_a + 15, base_b + 16, base_b + 39);

    FUN_0603bdf4(base_a + 24, base_a + G_0603C9DE, base_b, base_b + 15);

    FUN_0603bdbc(base_a, base_b + 40, base_b + 32);

    FUN_0603bdf4(base_a + 16, base_a + G_0603C9DE, base_b + 48, base_b + 55);

    FUN_0603bdbc(base_a + G_0603C9E0, base_b, 5);

    FUN_0603bdf4(base_a + G_0603C9E4, base_a + G_0603C9E2, base_b + 16, base_b + 31);

    FUN_0603bdbc(base_a + G_0603C9E4, base_b + 32, 7);

    FUN_0603bdbc(base_a + G_0603C9E6, base_b + 48, 8);

    FUN_0603bdf4(base_a + 16, base_a + G_0603C9E8, base_b + 16, base_b + 47);
}
