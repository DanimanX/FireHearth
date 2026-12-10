/* ROM 0x060BC89C */
// @func 0x060BC89C DECOMPILED
#include "sh2.h"

extern u16 FUN_060bc840(u8 *status_out);
extern void FUN_060b285a(u32 arg0);

#define G_060C47F8 (*(volatile u32 *)0x060C47F8)

/* Validates a handle against the active context at 0x060C47F8, queries the
 * status block via FUN_060bc840, and invokes FUN_060b285a on success. */
s32 FUN_060bc89c(u32 arg0, u32 expected)
{
    u8 status[12];
    u32 ctx;
    u16 flags;

    ctx = G_060C47F8;
    if (expected != *(volatile u32 *)(ctx + 56)) {
        return -9;
    }

    flags = FUN_060bc840(status);
    if ((flags & 0x20U) != 0) {
        return -13;
    }

    if ((status[0] & 0x0FU) == 7U) {
        return -14;
    }

    FUN_060b285a(arg0);
    return 0;
}
