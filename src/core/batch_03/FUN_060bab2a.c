/* ROM 0x060BAB2A */
// @func 0x060BAB2A MATCHING
// Byte-exact with Hitachi SHC 5.0r32 `-O1 -speed` (`make verify SHC=1`);
// neither GNU compiler in this repository reproduces it.
#include "sh2.h"

/* Swaps the word at +0x38 for the new value, returns the old one and resets
 * the two words at +0x24 and +0x28. */
u32 FUN_060bab2a(u32 p, u32 v)
{
    u32 old = *(volatile u32 *)(p + 0x38);

    *(volatile u32 *)(p + 0x38) = v;
    *(volatile u32 *)(p + 0x24) = 0;
    *(volatile u32 *)(p + 0x28) = 0;
    return old;
}
