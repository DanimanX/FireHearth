/* ROM 0x060046AE */
// @func 0x060046AE DECOMPILED
#include "sh2.h"

/* A byte-sized write cursor at 0x0607AF8C, the u32 trace ring buffer it fills
 * at 0x060A6CE8, and a word at 0x06056A4C that is cleared in between. */
#define G_0607AF8C (*(u8 *)0x0607AF8C)
#define G_060A6CE8 ((u32 *)0x060A6CE8)
#define G_06056A4C (*(u32 *)0x06056A4C)

/* Appends two trace tags (0x00010145, 0x00010147) to the 256-entry ring buffer
 * at 0x060A6CE8 using the post-incremented u8 cursor at 0x0607AF8C, clearing
 * 0x06056A4C in between. */
void FUN_060046ae(void)
{
    G_060A6CE8[G_0607AF8C++] = 0x00010145;
    G_06056A4C = 0;
    G_060A6CE8[G_0607AF8C++] = 0x00010147;
}
