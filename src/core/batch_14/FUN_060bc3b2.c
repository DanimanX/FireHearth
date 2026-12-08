/* ROM 0x060BC3B2 */
// @func 0x060BC3B2 DECOMPILED
#include "sh2.h"

/* 0x060C47F8 holds the *base address* of a 24-entry flag byte array (the ROM
 * always does `mov.l @r6,r0` before indexing, so the word in RAM is a
 * pointer). */
#define G_060C47F8 (*(volatile u8 **)0x060C47F8)

/* Claims the first free slot of 24 (0 = free, 1 = taken) and stores its index
 * through *slot.  Returns 0 on success; when the table is full it stores -1
 * and returns -4. */
s32 FUN_060bc3b2(s32 *slot)
{
    s32 i;

    for (i = 0; i < 24; i++) {
        if (G_060C47F8[i] == 0) {
            G_060C47F8[i] = 1;
            *slot = i;
            return 0;
        }
    }
    *slot = -1;
    return -4;
}
