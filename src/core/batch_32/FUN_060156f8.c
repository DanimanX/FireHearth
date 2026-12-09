/* ROM 0x060156F8 */
// @func 0x060156F8 DECOMPILED
#include "sh2.h"

#define G_06015546 (*(u32 *)0x06015546)
#define G_060157C2 (*(u16 *)0x060157C2)
#define G_060157C4 (*(u16 *)0x060157C4)
#define G_060157C6 (*(u16 *)0x060157C6)

extern u32 FUN_06007f5c(u32);

void FUN_060156f8(u32 *param_struct)
{
    u32 bios_call;
    u32 const_fffd0000;
    u32 const_fffc4ccd;
    u32 const_ffff4ccd;
    u32 const_fffb999a;
    s8 iteration;
    u32 *base;
    u32 *entry;
    s8 i;

    bios_call = 0x0000B333;
    const_fffd0000 = 0xFFFD0000;
    const_fffc4ccd = 0xFFFC4CCD;
    const_ffff4ccd = 0xFFFF4CCD;
    const_fffb999a = 0xFFFB999A;
    iteration = 0;

    base = param_struct;
    entry = (u32 *)((u8 *)base + G_060157C2);
    *entry = G_06015546;
    entry[1] = 0xFFFF;

    for (;;) {
        i = iteration;

        switch (iteration) {
        case 0:
            entry[10] = 0x00010000;
            entry[11] = const_fffc4ccd;
            break;
        case 1:
            entry[10] = bios_call;
            entry[11] = const_fffb999a;
            break;
        case 2:
            entry[10] = 0;
            entry[11] = 0xFFFB4CCD;
            break;
        case 3:
            entry[10] = const_ffff4ccd;
            entry[11] = const_fffb999a;
            break;
        case 4:
            entry[10] = 0xFFFF0000;
            entry[11] = const_fffc4ccd;
            break;
        case 5:
            entry[10] = const_ffff4ccd;
            entry[11] = const_fffd0000;
            break;
        case 6:
            entry[10] = 0;
            entry[11] = 0xFFFD4CCD;
            break;
        case 7:
            entry[10] = bios_call;
            entry[11] = const_fffd0000;
            break;
        default:
            break;
        }

        entry[12] = 0;

        i = iteration + 1;
        entry[13] = (u16)(i * 10 - i);
        entry[14] = 0;
        entry[15] = G_060157C6;

        iteration = i;
        if (iteration >= 8)
            break;

        entry = (u32 *)((u8 *)base + G_060157C4);
        FUN_06007f5c((u32)base);
        entry = (u32 *)((u8 *)base + G_060157C2);
        *entry = G_06015546;
        entry[1] = 0xFFFF;
    }
}
