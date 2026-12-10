/* Translation unit tu_060b5578 (0x060B5578..0x060B55E4, 108 bytes)
 *
 * Pending-request table lookup and append sharing a single literal pool word
 * (0x060C46C8).
 *
 * Under Hitachi SHC 5.0r32 (-optimize=1 -speed):
 *   - FUN_060b55ac (50B) matches retail size and bsr/control flow, differing
 *     only in scratch register choice and SHC 5.0r32 pipeline scheduling.
 *   - FUN_060b5578 (52B retail, 46B SHC 5.0r32) differs where SHC 5.0r32 folds
 *     the retail `bf +2; bra; nop` break sequence into `bt` and reuses r0=96.
 */
#include "sh2.h"

typedef struct {
    u32 items[24];
    s32 count;
} SubTable_060b5578;

typedef struct {
    u8                pad0[52];
    SubTable_060b5578 sub;
} Table_060b5578;

#define G_060C46C8 (*(Table_060b5578 **)0x060C46C8)

/* ROM 0x060B5578 */
// @func 0x060B5578 DECOMPILED
s32 FUN_060b5578(u32 value)
{
    SubTable_060b5578 *t = &G_060C46C8->sub;
    s32 i;

    for (i = 0; i < t->count; i++) {
        if (t->items[i] == value)
            break;
    }
    if (i == t->count)
        i = -1;
    return i;
}

/* ROM 0x060B55AC */
// @func 0x060B55AC DECOMPILED
void FUN_060b55ac(u32 value)
{
    s32 idx = FUN_060b5578(value);

    if (idx == -1) {
        SubTable_060b5578 *t = &G_060C46C8->sub;
        t->items[t->count] = value;
        t->count++;
    }
}
