/* ROM 0x0602A14C */
// @func 0x0602A14C DECOMPILED
#include "sh2.h"

/* Per-layer colour-calculation setup on VDP2.
 *
 * The argument pair is (mode, value), both truncated with `exts.w`:
 *   0x0602A152  mov.b r5,@(r0,r3)  with r0 = 0x060A16CC (pool 0x0602A374)
 *               and r3 = (s16)mode  -- the value byte is latched per mode.
 *
 * The halfword at 0x060C3532 (0x060C3528 + 10) is then read-modify-written,
 * after setting bit 7 of the byte at 0x060C3568 (the same write-protect
 * release used by FUN_06007be6 in this directory):
 *
 *   mode 0: v = (v & 0xFFFC) | r5
 *   mode 1: v = (v & 0xFFF3) | (r7 << 2)      r7 = (s16)r5, `shll2` once
 *   mode 2: v = (v & 0xFFCF) | (r7 << 4)      `shll2` twice
 *   mode 3: v = (v & 0xFF3F) | (r7 << 6)      `shll2` three times
 *
 * (the repeated `shll2` of r7 is spread around the unlock stores in the
 * listings of modes 2 and 3; only the total shift matters there).  Any other
 * mode skips the register update but still runs the tail:
 *
 *   if (*(u16 *)0x060C54D8 == 0) *(u16 *)0x060C54D8 = 1;
 *
 * which is the "first use" latch found in FUN_060ac868 as well. */
#define G_060A16CC 0x060A16CCu
#define G_060C3568 (*(volatile u8 *)0x060C3568)
#define G_060C3532 (*(volatile u16 *)0x060C3532)
#define G_060C54D8 (*(volatile u16 *)0x060C54D8)

void FUN_0602a14c(u32 mode, u32 value)
{
    s32 m = (s16)mode;
    s32 v = (s16)value;

    *(volatile u8 *)(G_060A16CC + m) = (u8)value;
    switch (m) {
    case 0:
        G_060C3568 |= 0x80;
        G_060C3532 = (G_060C3532 & 0xFFFC) | (u16)value;
        break;
    case 1:
        v <<= 2;
        G_060C3568 |= 0x80;
        G_060C3532 = (G_060C3532 & 0xFFF3) | (u16)v;
        break;
    case 2:
        v <<= 4;
        G_060C3568 |= 0x80;
        G_060C3532 = (G_060C3532 & 0xFFCF) | (u16)v;
        break;
    case 3:
        v <<= 6;
        G_060C3568 |= 0x80;
        G_060C3532 = (G_060C3532 & 0xFF3F) | (u16)v;
        break;
    }
    if (G_060C54D8 == 0)
        G_060C54D8 = 1;
}
