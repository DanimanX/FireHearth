/* Translation unit tu_060bc384 (0x060BC384..0x060BC3E0, 92 bytes)
 *
 * Slot table allocator / releaser operating on a struct pointed to by
 * *(void **)0x060C47F8, sharing the single literal pool word 0x060C47F8
 * at 0x060BC3DC.
 *
 * Under Hitachi SHC 5.0r32 (-optimize=1 -speed):
 *   - FUN_060bc384 (46B): MATCHING (byte-identical)
 *   - FUN_060bc3b2 (42B): PARTIAL 90% (identical loop body and epilogue;
 *     only the 4 independent prologue constant loads are scheduled in a
 *     different order with r1/r7 swapped)
 */
#include "sh2.h"

typedef struct {
    volatile s8 slot[24];
    volatile s8 flag[24];
} T_060C47F8;

#define G_060C47F8 (*(T_060C47F8 * volatile *)0x060C47F8)

/* ROM 0x060BC384 */
// @func 0x060BC384 MATCHING
s32 FUN_060bc384(s32 i)
{
    if (i < 0 || i >= 24)
        return -6;
    if (G_060C47F8->flag[i] != 1)
        return -7;
    G_060C47F8->flag[i] = 0;
    return 0;
}

/* ROM 0x060BC3B2 */
// @func 0x060BC3B2 DECOMPILED
s32 FUN_060bc3b2(s32 *slot)
{
    s32 i;

    for (i = 0; i < 24; i++) {
        if (G_060C47F8->slot[i] == 0) {
            G_060C47F8->slot[i] = 1;
            *slot = i;
            return 0;
        }
    }
    *slot = -1;
    return -4;
}
