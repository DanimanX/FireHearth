/* ROM 0x06004BA8 */
// @func 0x06004BA8 DECOMPILED
#include "sh2.h"

#define G_06004C32 (*(u16 *)0x06004C32)
#define G_06004C34 (*(u16 *)0x06004C34)
#define G_06004C36 (*(u16 *)0x06004C36)
#define G_06004C38 (*(u16 *)0x06004C38)
#define G_06004C3A (*(u16 *)0x06004C3A)
#define G_06004C3C (*(u16 *)0x06004C3C)
#define G_06004C3E (*(u16 *)0x06004C3E)
#define G_06004C40 (*(u16 *)0x06004C40)

/* Maps a 16-bit hardware capability mask to a 32-bit feature bitmask. */
u32 FUN_06004ba8(u32 capability_mask)
{
    u32 result;
    u16 cap16;
    u16 val;

    cap16 = (u16)capability_mask;
    result = 0;

    if (cap16 & G_06004C32)
        result |= 4;

    if (cap16 & G_06004C34)
        result |= 8;

    if (cap16 & G_06004C36)
        result |= 2;

    val = G_06004C38;
    if (cap16 & val)
        result |= 1;

    if (cap16 & G_06004C3A)
        result |= G_06004C3A;

    if (cap16 & G_06004C3C)
        result |= 64;

    if (cap16 & G_06004C3E)
        result |= 32;

    val = G_06004C40;
    if (cap16 & val)
        result |= 16;

    if (cap16 & 16)
        result |= val;

    if (cap16 & 32)
        result |= G_06004C3E;

    if (cap16 & 64)
        result |= G_06004C3C;

    if (cap16 & G_06004C3A) {
        if (cap16 & 8)
            result |= G_06004C38;
    } else {
        if (cap16 & 8)
            result |= val;
    }

    return result;
}
