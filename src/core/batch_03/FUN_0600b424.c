/* ROM 0x0600B424 */
// @func 0x0600B424 MATCHING
// Byte-exact with Hitachi SHC 5.0r32 `-O1 -speed` (`make verify SHC=1`);
// neither GNU compiler in this repository reproduces it.
#include "sh2.h"

/* Copies three consecutive words; the last store is in the `rts` delay
 * slot. */
void FUN_0600b424(u32 d, u32 s)
{
    *(volatile u32 *)(d + 0x0) = *(volatile u32 *)(s + 0x0);
    *(volatile u32 *)(d + 0x4) = *(volatile u32 *)(s + 0x4);
    *(volatile u32 *)(d + 0x8) = *(volatile u32 *)(s + 0x8);
}
