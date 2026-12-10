/* ROM 0x060B546E */
// @func 0x060B546E DECOMPILED
#include "sh2.h"

/* Allocates a free 168-byte slot from the table at (*(u8 **)0x060C46C8) + 0x0C60.
 * The slot count is stored as a signed 32-bit integer at the start of the manager
 * struct. Marks the first slot whose leading u32 is zero as 1 and returns it,
 * or returns NULL if no free slot is available. */
#define G_060C46C8 (*(u8 * volatile *)0x060C46C8)

void *FUN_060b546e(void)
{
    u8 *entry;
    s32 i;
    s32 count;

    entry = G_060C46C8 + 0x0C60;
    i = 0;

    for (;;) {
        count = *(s32 *)G_060C46C8;
        if (i >= count) {
            break;
        }
        if (*(u32 *)entry == 0) {
            break;
        }
        entry += 0x00A8;
        i++;
    }

    if (i == *(s32 *)G_060C46C8) {
        return (void *)0;
    }

    *(u32 *)entry = 1;
    return (void *)entry;
}
