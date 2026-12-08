/* ROM 0x06007BBC */
// @func 0x06007BBC DECOMPILED
#include "sh2.h"

extern void FUN_060a9b60(u32 dst, u32 src, u32 len);

#define G_0608F0A4 (*(volatile u16 *)0x0608F0A4)
#define G_0608F0A6 (*(volatile u16 *)0x0608F0A6)

/* When both flags are set, copy the inline-literal length (0x800) from the
 * block at 0x0608F0A8 to 0x25F00000 (a VDP2-style address outside this
 * image's RAM windows) and clear the second flag. */
void FUN_06007bbc(void)
{
    if (G_0608F0A4 != 0 && G_0608F0A6 != 0) {
        FUN_060a9b60(0x25F00000, 0x0608F0A8, 0x800);
        G_0608F0A6 = 0;
    }
}
