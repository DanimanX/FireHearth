/* ROM 0x0603D2EC */
// @func 0x0603D2EC DECOMPILED
#include "sh2.h"

#define G_060A4D5E (*(u16 *)0x060A4D5E)
#define G_060A4D60 (*(u16 *)0x060A4D60)
#define G_060BFC49 (*(u8 *)0x060BFC49)
#define G_060A4D0D (*(u8 *)0x060A4D0D)
#define G_060A4D02 (*(u16 *)0x060A4D02)

extern void FUN_0603bdbc(u16 dest_x, u16 dest_y, u16 src_x, u16 src_y, u16 width, u16 height);
extern void FUN_0603bdf4(u16 dest_x, u16 dest_y, u16 src_x, u16 src_y, u16 width, u16 height);

void FUN_0603d2ec(void)
{
    u16 base_y = G_060A4D60;
    u16 base_x = G_060A4D5E;
    u16 const_0x8000 = 0x8000;
    u16 const_0x1801 = 0x1801;
    u16 const_0x1800 = 0x1800;
    u16 const_0x1001 = 0x1001;
    u16 const_0xC000 = 0xC000;
    u16 const_0xFFFF = 0xFFFF;
    u16 val_15 = 15;
    u16 val_14 = 14;
    u16 val_11;
    u16 val_12;
    u16 val_9;
    u8 flag_byte;

    FUN_0603bdbc(base_x, base_y, 0, 0, 13, 0);
    FUN_0603bdbc(base_x + 56, base_y, 0, 0, 27, 0);
    FUN_0603bdf4(base_x + const_0x8000, base_y + const_0x1801, base_x + val_15, base_y + val_15, 16, 0);
    FUN_0603bdbc(base_x + const_0x1800, base_y, 0, 0, 16, 0);
    FUN_0603bdbc(base_x + 16, base_y + 16, 0, 0, 17, 0);
    FUN_0603bdf4(base_x + 18, base_y + 32, base_x + val_15, base_y + 79, 0, 0);
    FUN_0603bdbc(base_x + 80, base_y, 0, 0, 19, 0);
    FUN_0603bdbc(base_x + 96, base_y + 16, 0, 0, 20, 0);
    FUN_0603bdf4(base_x + 32, base_y + 96, base_x + const_0x8000, base_y + 103, 21, 0);
    FUN_0603bdf4(base_x + 32, base_y + 32, base_x + const_0x1800, base_y + 87, 22, 0);
    FUN_0603bdbc(base_x + 88, base_y, 0, 0, 23, 0);
    FUN_0603bdbc(base_x + 96, base_y, 0, 0, 24, 0);
    FUN_0603bdf4(base_x + 16, base_y + 16, base_x + const_0x1800, base_y + 95, 25, 0);
    FUN_0603bdbc(base_x + 24, base_y + 24, 0, 0, 59, 0);

    val_11 = const_0x1001;
    val_12 = const_0xC000;
    val_9 = const_0xFFFF;

    flag_byte = G_060BFC49;
    if (flag_byte == 0) {
        FUN_0603bdbc(base_x + 24, base_y, 0, 0, 33, 0);
        FUN_0603bdbc(base_x + val_9, base_y + 24, 0, 0, 29, 0);
        FUN_0603bdbc(base_x + 24, base_y, 0, 0, 30, 0);
    } else if (flag_byte == 10) {
        FUN_0603bdbc(base_x + 24, base_y, 0, 0, 28, 0);
        FUN_0603bdbc(base_x + val_9, base_y + 24, 0, 0, 29, 0);
        FUN_0603bdbc(base_x + 24, base_y, 0, 0, 35, 0);
    } else {
        FUN_0603bdbc(base_x + 24, base_y, 0, 0, 28, 0);
        FUN_0603bdbc(base_x + val_9, base_y + 24, 0, 0, 34, 0);
        FUN_0603bdbc(base_x + 24, base_y, 0, 0, 30, 0);
    }

    FUN_0603bdbc(base_x + 48, base_y + 46, 0, 0, val_14 + 45, 0);
    FUN_0603bdbc(base_x + 48, base_y + 48, 0, 0, val_14 + 47, 0);

    flag_byte = G_060A4D0D;
    if (flag_byte == 0) {
        FUN_0603bdbc(base_x + val_12, base_y + 48, 0, 0, 36, 0);
        FUN_0603bdbc(base_x + val_11, base_y + 48, 0, 0, 30, 0);
    } else if (flag_byte == 1) {
        FUN_0603bdbc(base_x + val_12, base_y + 48, 0, 0, 31, 0);
        FUN_0603bdbc(base_x + val_11, base_y + 48, 0, 0, 37, 0);
    } else {
        FUN_0603bdbc(base_x + val_11, base_y + 48, 0, 0, 30, 0);
    }

    FUN_0603bdbc(base_x + 24, base_y + 72, 0, 0, val_14 + 48, 0);

    if (G_060A4D02 != 5) {
        FUN_0603bdbc(base_x + val_12, base_y + 72, 0, 0, 39, 0);
    }
}
