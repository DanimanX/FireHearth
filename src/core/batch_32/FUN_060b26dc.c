/* ROM 0x060B26DC */
// @func 0x060B26DC DECOMPILED
#include "sh2.h"

extern s32 FUN_060b79c4(u32 mode, u16 *out);
extern void FUN_060b273c(u32 *buf);
extern void FUN_060b7828(u32 arg0);

/* Calls FUN_060b79c4 with mode 0x82 (if arg0 == 1) or 2, post-processes
   status, optionally calls FUN_060b273c, then calls FUN_060b7828(0xFFFD). */
s32 FUN_060b26dc(u32 arg0)
{
    u16 status;
    u32 buf;
    s32 result;
    u32 mode;

    mode = 2;
    if (arg0 == 1) {
        mode = 0x82;
    }

    result = FUN_060b79c4(mode, &status);

    if (arg0 == 1 && result == 0 && (status & 0x80) != 0) {
        result = -4;
    }

    if (result != 0) {
        FUN_060b273c(&buf);
    }

    FUN_060b7828(0xFFFD);

    return result;
}
