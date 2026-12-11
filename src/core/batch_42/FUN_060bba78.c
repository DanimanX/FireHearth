/* ROM 0x060BBA78 */
// @func 0x060BBA78 DECOMPILED
#include "sh2.h"

typedef struct {
    u8 pad_00[40];
    s32 start;
    s32 end;
} SubCtx;

typedef struct {
    u32 pad_00;
    s32 base_offset;
    u8 pad_08[20];
    SubCtx sub;
    s32 mode;
    s32 pad_50;
    s32 total;
    s32 done;
    s32 max_chunk;
} Ctx;

typedef struct {
    u8 pad_00[0xAC];
    s32 start;
    s32 end;
} WindowState;

#define g_window (*(WindowState **)0x060C46C8)

extern s32 FUN_060bbdd4(SubCtx *subctx);
extern s32 FUN_060bb898(Ctx *ctx, s32 pos);
extern s32 FUN_060bbcc4(Ctx *ctx, s32 limit, s32 arg2);

/* Advances a streaming/transfer context and updates *out_len and *out_status
 * against the global window bounds stored at *(u32 *)0x060C46C8 (+0xAC/+0xB0). */
s32 FUN_060bba78(Ctx *ctx, s32 *out_len, s32 *out_status)
{
    SubCtx *sub = &ctx->sub;
    s32 rem;
    s32 max_len;
    s32 pos;
    s32 avail;
    s32 g_start;
    s32 g_end;
    s32 start;
    s32 end;

    rem = ctx->total - ctx->done;
    *out_len = rem;
    max_len = ctx->max_chunk;
    if (rem >= max_len) {
        *out_len = max_len;
    } else {
        *out_len = rem;
    }

    pos = FUN_060bbdd4(sub);
    pos = FUN_060bb898(ctx, pos) + ctx->base_offset;

    if (ctx->mode == 1) {
        avail = FUN_060bbcc4(ctx, 0x7FFFFFFF, 0);
        if (avail < 0) {
            avail = 0;
        }
        if (avail > 0) {
            g_start = g_window->start;
            if (pos < g_start) {
                avail -= g_window->start - pos;
            }
        }
    } else {
        avail = 0;
    }

    if (avail >= *out_len) {
        ctx->done += *out_len;
        if (ctx->total == ctx->done) {
            *out_status = 4;
            g_window->start = g_window->end;
        } else {
            *out_status = 2;
            g_window->start = pos;
        }
        return 0;
    }

    *out_len -= avail;
    sub->start = pos;
    end = FUN_060bb898(ctx, FUN_060bbdd4(sub) + *out_len) + ctx->base_offset;
    sub->end = end;

    g_start = g_window->start;
    start = sub->start;
    if (g_start > start) {
        return 1;
    }
    g_end = g_window->end;
    if (start >= g_end) {
        return 1;
    }
    end = sub->end;
    if (g_start >= end) {
        return 1;
    }
    g_end = g_window->end;
    if (end > g_end) {
        return 1;
    }

    g_window->start = sub->start;
    *out_status = 1;
    return 0;
}
