/* ROM 0x0600B074 */
// @func 0x0600B074 MATCHING
// Byte-exact with Hitachi SHC 5.0r32 `-O1 -speed` (`make verify SHC=1`);
// neither GNU compiler in this repository reproduces it.
#include "sh2.h"

/* `mov.l @(52,r4),r3` / `cmp/eq r5,r3` / `rts` + `movt r0`: compare the 32-bit
 * word at offset 0x34 of the object in r4 with r5 and return the boolean in r0
 * (0 or 1). r4 is read through, so it is a pointer argument. */
s32 FUN_0600b074(u8 *object, u32 value)
{
    return *(volatile u32 *)(object + 0x34) == value;
}
