/* ROM 0x0603AFB4 */
// @func 0x0603AFB4 DECOMPILED
#include "sh2.h"

extern void FUN_06007ac8(s32 slot, s32 count, void *data);

/* Copies a 384-byte palette/data block from 0x060A90E0 to the stack and
 * uploads either six slices indexed by *(s16 *)0x060A4CF8 (when arg0 == 0)
 * or a single slice at (arg0 - 1) * 64 to slot 832 (when arg0 != 0). */
void FUN_0603afb4(s32 arg0)
{
    u8 buf[384];
    const u8 *src;
    s32 i;
    s16 idx;

    src = (const u8 *)0x060A90E0;
    for (i = 0; i < 384; i++) {
        buf[i] = src[i];
    }

    if (arg0 == 0) {
        idx = *(volatile s16 *)0x060A4CF8;
        FUN_06007ac8(832, 16, buf + ((s32)idx << 6));
        idx = *(volatile s16 *)0x060A4CF8;
        FUN_06007ac8(848, 16, buf + ((s32)idx << 6) + 32);
        idx = *(volatile s16 *)0x060A4CF8;
        FUN_06007ac8(976, 16, buf + ((s32)idx << 5) + 192);
        FUN_06007ac8(928, 16, buf + 288);
        FUN_06007ac8(944, 16, buf + 320);
        FUN_06007ac8(992, 16, buf + 352);
    } else {
        FUN_06007ac8(832, 16, buf + ((arg0 - 1) << 6));
    }
}
