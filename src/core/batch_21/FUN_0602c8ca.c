/* ROM 0x0602C8CA */
// @func 0x0602C8CA DECOMPILED
#include "sh2.h"

/* Looks `value` up in the 9-entry pointer table at 0x0606B8A8 (pool
 * 0x0602C91C) and unregisters the slot it occupies.
 *
 *   bra 0x0602C8D8 / mov #1,r14     -> i = 1 (slot 0 is never searched)
 *   mov r14,r0 / shll2 r0 / mov.l @(r0,r13),r3 / cmp/eq r4,r3
 *                                   -> table[i] == value ?
 *   cmp/eq #8,r0 / bf 0x0602C8D6    -> otherwise i++, loop while i != 8
 *   found: cmp/eq #8,r0 / bt exit   -> a match on slot 8 returns without
 *                                     clearing (0x0602C8E8 is shared with the
 *                                     "not found" exit)
 *   pool 0x0602C90C = 0x060B2F44    -> called with r4 = i (`mov r14,r4` in
 *                                     the jsr delay slot)
 *   mov r14,r0 / shll2 r0 / mov #0,r3 / mov.l r3,@(r0,r13)
 *                                   -> table[i] = 0
 * Both exits fall into the epilogue at 0x0602C8FC; r0 is unused, so void. */
extern void FUN_060b2f44(u32 index);

void FUN_0602c8ca(u32 value)
{
    s32 i;

    for (i = 1; ; i++) {
        if (*(vu32 *)(0x0606B8A8u + (u32)i * 4) == value)
            break;
        if (i == 8)
            return;
    }
    if (i == 8)
        return;
    FUN_060b2f44((u32)i);
    *(vu32 *)(0x0606B8A8u + (u32)i * 4) = 0;
}
