/* ROM 0x060BBCC4 */
// @func 0x060BBCC4 DECOMPILED
#include "sh2.h"

extern s32 FUN_060bc6b8(u32 a, u32 b, u32 c, s32 *out_count, s32 *out_bytes);
extern s32 FUN_060bce2a(void);
extern void FUN_060bb554(u32 handle, u32 a, u32 b, s32 *p2, s32 *p3, s32 *p1,
                         u32 c, u32 d);
extern s32 FUN_060bbdd4(u32 sub);

/* Queries transfer progress via FUN_060bc6b8 and FUN_060bce2a; when
 * out_bytes is non-NULL, adjusts *out_bytes if the final sector has a
 * trailing remainder. Returns the sector count (or 0 on error). */
s32 FUN_060bbcc4(u32 handle, u32 arg1, s32 *out_bytes)
{
    s32 loc0;
    s32 loc1;
    s32 loc2;
    s32 loc3;
    u32 sub;
    s32 res;

    sub = handle + 28;
    if (FUN_060bc6b8(*(u32 *)(sub + 4), *(u32 *)(sub + 36), arg1,
                     &loc0, out_bytes) != 0) {
        return 0;
    }

    if (FUN_060bce2a() != 0) {
        return 0;
    }

    if (out_bytes != 0) {
        FUN_060bb554(handle, 0, 0, &loc2, &loc3, &loc1, 0, 0);
        res = FUN_060bbdd4(sub);
        if (res + loc0 >= loc3 && loc1 != 0 && loc0 > 0) {
            *out_bytes -= (loc2 - loc1);
        }
    }

    return loc0;
}
