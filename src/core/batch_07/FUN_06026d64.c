/* ROM 0x06026D64 */
// @func 0x06026D64 DECOMPILED
#include "sh2.h"

/* Range test on the word pointed to by a0: returns 1 when it lies in
 * [0x25E00000, 0x25E80000). That window is the cache-through alias of VDP1/
 * VDP2-era VRAM at 0x05E00000-0x05E7FFFF (docs/SATURN_HW_MAP.md lists
 * 0x05E00000 as VDP2 VRAM, 512 KB), so this answers "is *p a VDP2 VRAM
 * address". Both compares are unsigned (`cmp/hs`). */
#define VDP2_VRAM_CT_BASE 0x25E00000u      /* 0x05E00000 cache-through */
#define VDP2_VRAM_CT_END  0x25E80000u      /* 0x05E00000 + 512 KB       */

u32 FUN_06026d64(u32 *p)
{
    u32 v = *p;

    if (v >= VDP2_VRAM_CT_BASE && v < VDP2_VRAM_CT_END)
        return 1;
    return 0;
}
