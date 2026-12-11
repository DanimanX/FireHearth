/* ROM 0x060B5E9C */
// @func 0x060B5E9C DECOMPILED
#include "sh2.h"

#define G_060C3528 ((u16 *)0x060C3528)
#define G_060C356C (*(u32 *)0x060C356C)

/* Extracts a bitfield from hardware/work-RAM state at 0x060C3528 (words at
 * +4 and +6) or reads 0x060C356C depending on the bitmask selector. */
u32 FUN_060b5e9c(u32 selector)
{
    u16 *base = G_060C3528;

    switch (selector) {
    case 1:
        return base[3] & 7;
    case 2:
    case 4:
        return base[2] & 7;
    case 8:
    case 0x80:
        return (base[2] & 0x70) >> 4;
    case 0x10:
        return (base[2] & 0x0700) >> 8;
    case 0x20:
        return (base[2] & 0x7000) >> 12;
    case 0x100:
        return (base[3] & 0x70) >> 4;
    case 0x40000:
        return G_060C356C;
    }
}
