/* ROM 0x060BA26C */
// @func 0x060BA26C DECOMPILED
#include "sh2.h"

extern s32 FUN_0605638c(const void *a, const void *b, s32 len);

s32 FUN_060ba26c(u8 *table, const void *name, s32 count)
{
    s32 i;
    u8 *entry;

    entry = table;
    for (i = 0; i < count; i++) {
        if (FUN_0605638c(name, entry + 12, 12) == 0) {
            return i;
        }
        if ((entry[11] & 1) != 0) {
            return -1;
        }
        entry += 24;
    }

    return -1;
}
