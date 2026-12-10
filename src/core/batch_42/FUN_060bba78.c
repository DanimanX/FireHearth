/* ROM 0x060BBA78 */
// @func 0x060BBA78 DECOMPILED
#include "sh2.h"

extern s32 FUN_060bbdd4(u32 subctx);
extern s32 FUN_060bb898(u32 ctx, s32 pos);
extern s32 FUN_060bbcc4(u32 ctx, s32 limit, s32 arg2);

/* Advances a streaming/transfer context and updates *out_len and *out_status
 * against the global window bounds stored at *(u32 *)0x060C46C8 (+0xAC/+0xB0). */
s32 FUN_060bba78(u32 ctx, s32 *out_len, s32 *out_status)
{
    u32 g;
    s32 rem;
    s32 max_len;
    s32 pos;
    s32 avail;
    s32 g_start;
    s32 g_end;
    s32 start;
    s32 end;

    rem = *(s32 *)(ctx + 84) - *(s32 *)(ctx + 88);
    *out_len = rem;
    max_len = *(s32 *)(ctx + 92);
    if (rem >= max_len) {
        *out_len = max_len;
    } else {
        *out_len = rem;
    }

    pos = FUN_060bbdd4(ctx + 28);
    pos = FUN_060bb898(ctx, pos) + *(s32 *)(ctx + 4);

    if (*(s32 *)(ctx + 76) == 1) {
        avail = FUN_060bbcc4(ctx, 0x7FFFFFFF, 0);
        if (avail < 0) {
            avail = 0;
        }
        if (avail > 0) {
            g = *(u32 *)0x060C46C8;
            g_start = *(s32 *)(g + 0xAC);
            if (pos < g_start) {
                g = *(u32 *)0x060C46C8;
                avail -= *(s32 *)(g + 0xAC) - pos;
            }
        }
    } else {
        avail = 0;
    }

    if (avail >= *out_len) {
        *(s32 *)(ctx + 88) += *out_len;
        if (*(s32 *)(ctx + 84) == *(s32 *)(ctx + 88)) {
            *out_status = 4;
            g = *(u32 *)0x060C46C8;
            *(s32 *)(g + 0xAC) = *(s32 *)(g + 0xB0);
        } else {
            *out_status = 2;
            g = *(u32 *)0x060C46C8;
            *(s32 *)(g + 0xAC) = pos;
        }
        return 0;
    }

    *out_len -= avail;
    *(s32 *)(ctx + 68) = pos;
    end = FUN_060bbdd4(ctx + 28);
    end = FUN_060bb898(ctx, end + *out_len) + *(s32 *)(ctx + 4);
    *(s32 *)(ctx + 72) = end;

    g = *(u32 *)0x060C46C8;
    g_start = *(s32 *)(g + 0xAC);
    start = *(s32 *)(ctx + 68);
    if (g_start > start) {
        return 1;
    }
    g = *(u32 *)0x060C46C8;
    g_end = *(s32 *)(g + 0xB0);
    if (start >= g_end) {
        return 1;
    }
    end = *(s32 *)(ctx + 72);
    if (g_start >= end) {
        return 1;
    }
    g = *(u32 *)0x060C46C8;
    g_end = *(s32 *)(g + 0xB0);
    if (end > g_end) {
        return 1;
    }

    g = *(u32 *)0x060C46C8;
    *(s32 *)(g + 0xAC) = *(s32 *)(ctx + 68);
    *out_status = 1;
    return 0;
}
