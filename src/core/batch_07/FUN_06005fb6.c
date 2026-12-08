/* ROM 0x06005FB6 */
// @func 0x06005FB6 DECOMPILED
#include "sh2.h"

/* Three calls, the last one a tail call (`lds.l @r15+,pr` in the `jmp` delay
 * slot). 0x0004013F is the pool literal passed in r4: it is a BIOS-ROM
 * address (below 0x00080000), most likely a vector/callback word, but its
 * role is unconfirmed. The second argument is the halfword literal at
 * 0x06006046, which reads 0x0100, and the third is the constant 0
 * materialised in r6. */
extern void FUN_060ac868(u32 a0);
extern void FUN_060aeb48(void);
extern void FUN_060acbcc(u32 a0, u32 a1, u32 a2);

void FUN_06005fb6(void)
{
    FUN_060ac868(0);
    FUN_060aeb48();
    FUN_060acbcc(0x0004013F, 0x0100, 0);
}
