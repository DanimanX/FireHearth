/* ROM 0x060BCD4E */
// @func 0x060BCD4E DECOMPILED
#include "sh2.h"

/* Checks whether a selected 32-bit field in the structure pointed to by
 * 0x060C47F8 is zero. Returns 1 if the selected field is zero, or 0 if
 * non-zero (or if selector is outside 0..7). */
#define G_060C47F8 (*(u8 * volatile *)0x060C47F8)

s32 FUN_060bcd4e(s32 selector)
{
    u8 *base;
    u32 val;

    switch (selector) {
    case 0:
        base = G_060C47F8;
        val = *(u32 *)(base + 0x0058);
        break;
    case 1:
        base = G_060C47F8;
        val = *(u32 *)(base + 0x0304);
        break;
    case 2:
        base = G_060C47F8;
        val = *(u32 *)(base + 0x030C);
        break;
    case 3:
        base = G_060C47F8;
        val = *(u32 *)(base + 0x0328);
        break;
    case 4:
        base = G_060C47F8;
        val = *(u32 *)(base + 0x0338);
        break;
    case 5:
        base = G_060C47F8;
        val = *(u32 *)(base + 0x0348);
        break;
    case 6:
        base = G_060C47F8;
        val = *(u32 *)(base + 0x01E0);
        break;
    case 7:
        base = G_060C47F8;
        val = *(u32 *)(base + 0x0360);
        break;
    default:
        val = (u32)selector;
        break;
    }

    return (val == 0) ? 1 : 0;
}
