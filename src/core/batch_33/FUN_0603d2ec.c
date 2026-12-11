/* ROM 0x0603D2EC */
// @func 0x0603D2EC DECOMPILED
#include "sh2.h"

#define G_060A4D5E (*(volatile s16 *)0x060A4D5E)
#define G_060A4D60 (*(volatile s16 *)0x060A4D60)
#define G_060BFC49 (*(s8 *)0x060BFC49)
#define G_060A4D0D (*(u8 *)0x060A4D0D)
#define G_060A4D02 (*(s16 *)0x060A4D02)

extern void FUN_0603bdbc(s16 x, s16 y, s16 id);
extern void FUN_0603bdf4(s16 x1, s16 x2, s16 y1, s16 y2, s16 id);

void FUN_0603d2ec(void)
{
    s16 base_id = 14;

    FUN_0603bdbc(G_060A4D5E, G_060A4D60, 13);
    FUN_0603bdbc(G_060A4D5E + 56, G_060A4D60, 27);
    FUN_0603bdf4(G_060A4D5E + 128, G_060A4D5E + 279, G_060A4D60, G_060A4D60 + 15, 15);
    FUN_0603bdbc(G_060A4D5E + 280, G_060A4D60, 16);
    FUN_0603bdbc(G_060A4D5E, G_060A4D60 + 16, 17);
    FUN_0603bdf4(G_060A4D5E, G_060A4D5E + 15, G_060A4D60 + 32, G_060A4D60 + 79, 18);
    FUN_0603bdbc(G_060A4D5E, G_060A4D60 + 80, 19);
    FUN_0603bdbc(G_060A4D5E + 16, G_060A4D60 + 96, 20);
    FUN_0603bdf4(G_060A4D5E + 32, G_060A4D5E + 271, G_060A4D60 + 96, G_060A4D60 + 103, 21);
    FUN_0603bdf4(G_060A4D5E + 280, G_060A4D5E + 287, G_060A4D60 + 32, G_060A4D60 + 87, 22);
    FUN_0603bdbc(G_060A4D5E + 280, G_060A4D60 + 88, 23);
    FUN_0603bdbc(G_060A4D5E + 272, G_060A4D60 + 96, 24);
    FUN_0603bdf4(G_060A4D5E + 16, G_060A4D5E + 279, G_060A4D60 + 16, G_060A4D60 + 95, 25);
    FUN_0603bdbc(G_060A4D5E + 24, G_060A4D60 + 24, base_id + 45);

    switch (G_060BFC49) {
    case 0:
        FUN_0603bdbc(G_060A4D5E + 144, G_060A4D60 + 24, 33);
        FUN_0603bdbc(G_060A4D5E + 192, G_060A4D60 + 24, 29);
        FUN_0603bdbc(G_060A4D5E + 240, G_060A4D60 + 24, 30);
        break;
    case 10:
        FUN_0603bdbc(G_060A4D5E + 144, G_060A4D60 + 24, 28);
        FUN_0603bdbc(G_060A4D5E + 192, G_060A4D60 + 24, 29);
        FUN_0603bdbc(G_060A4D5E + 240, G_060A4D60 + 24, 35);
        break;
    default:
        FUN_0603bdbc(G_060A4D5E + 144, G_060A4D60 + 24, 28);
        FUN_0603bdbc(G_060A4D5E + 192, G_060A4D60 + 24, 34);
        FUN_0603bdbc(G_060A4D5E + 240, G_060A4D60 + 24, 30);
        break;
    }

    FUN_0603bdbc(G_060A4D5E + 24, G_060A4D60 + 48, base_id + 46);
    FUN_0603bdbc(G_060A4D5E + 120, G_060A4D60 + 48, base_id + 47);

    switch (G_060A4D0D) {
    case 0:
        FUN_0603bdbc(G_060A4D5E + 144, G_060A4D60 + 48, 36);
        FUN_0603bdbc(G_060A4D5E + 240, G_060A4D60 + 48, 32);
        break;
    case 1:
        FUN_0603bdbc(G_060A4D5E + 144, G_060A4D60 + 48, 31);
        FUN_0603bdbc(G_060A4D5E + 240, G_060A4D60 + 48, 37);
        break;
    }

    FUN_0603bdbc(G_060A4D5E + 24, G_060A4D60 + 72, base_id + 48);

    if (G_060A4D02 == 5) {
        FUN_0603bdbc(G_060A4D5E + 144, G_060A4D60 + 72, 39);
    } else {
        FUN_0603bdbc(G_060A4D5E + 144, G_060A4D60 + 72, 38);
    }
}
