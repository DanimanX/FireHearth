/* ROM 0x060046AE */
// @func 0x060046AE DECOMPILED
#include "sh2.h"

/* A byte-sized write cursor at 0x0607AF8C, the u32 queue it fills at
 * 0x060A6CE8, and a word at 0x06056A4C that is cleared in between. */
#define G_0607AF8C (*(volatile u8 *)0x0607AF8C)
#define G_060A6CE8 ((volatile u32 *)0x060A6CE8)
#define G_06056A4C (*(volatile u32 *)0x06056A4C)

/* Appends two constants to the queue at the cursor and resets the 0x06056A4C
 * word in between.
 *   mov.b @r4,r0 / add #1,r0 / mov.b r0,@r4 / add #-1,r0 / extu.b
 *     -> post-increment of the byte cursor
 *   0x00010145 and 0x00010145+2 are opaque payload words (look like a
 *   {0x0001, 0x0145} BIOS-style pair); their meaning is unknown, so they are
 *   kept verbatim. */
void FUN_060046ae(void)
{
    u32 i;

    i = G_0607AF8C++;
    G_060A6CE8[i] = 0x00010145;
    G_06056A4C = 0;
    i = G_0607AF8C++;
    G_060A6CE8[i] = 0x00010147;
}
