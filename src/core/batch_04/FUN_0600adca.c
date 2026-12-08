/* ROM 0x0600ADCA */
// @func 0x0600ADCA DECOMPILED
#include "sh2.h"

/* Same 10-byte-stride signed word getter as FUN_0600adb8, but reading the word
 * at +2 of each record (`mov.w @(r0,r1),r0` from 0x06090906). The offset is
 * computed identically -- arg*10 with `extu.w` masking -- and the load
 * sign-extends into r0. Table meaning unknown. */
#define G_06090906 0x06090906u

s32 FUN_0600adca(u32 index)
{
    return *(volatile s16 *)(G_06090906 + ((index * 10u) & 0xFFFFu));
}
