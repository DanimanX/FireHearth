/* ROM 0x060BBDF0 */
// @func 0x060BBDF0 DECOMPILED
#include "sh2.h"

extern s32 FUN_060bbdd4(u8 *ctx);
extern s32 FUN_060bc6b8(u32 fd, s32 a, u32 b, s32 *out_count, s32 e);
extern s32 FUN_060bce2a(void);
extern void FUN_060bc7be(u32 fd, s32 a, s32 count);
extern s32 FUN_060bbdbc(u8 *ctx);

s32 FUN_060bbdf0(u8 *obj, s32 pos, s32 is_rel)
{
    u8 *ctx;
    s32 count;
    s32 mode;

    ctx = obj + 28;
    if (pos < 0) {
        pos = 0;
    }

    if (is_rel == 1) {
        count = pos;
        pos = count + FUN_060bbdd4(ctx);
    } else {
        if (FUN_060bbdd4(ctx) == pos) {
            return pos;
        }
        if (FUN_060bc6b8(*(u32 *)(ctx + 4), 0, 0xFFFF, &count, 0) != 0) {
            return -1;
        }
        if (FUN_060bce2a() != 0) {
            return -1;
        }
        if (count < 0) {
            count = 0;
        }
    }

    mode = *(s32 *)(obj + 76);
    if (mode == 0) {
        if (*(s32 *)(ctx + 32) <= pos && pos < FUN_060bbdd4(ctx)) {
            count = pos - *(s32 *)(ctx + 32);
        }
        if (count > 0) {
            FUN_060bc7be(*(u32 *)(ctx + 4), 0, count);
            if (FUN_060bce2a() != 0) {
                return -1;
            }
        }
        *(s32 *)(ctx + 32) = pos;
        *(s32 *)(ctx + 36) = 0;
    } else if (mode == 1) {
        if (pos < *(s32 *)(ctx + 32) || pos > FUN_060bbdd4(ctx) + 1) {
            if (FUN_060bbdbc(ctx) == 0) {
                return -1;
            }
            *(s32 *)(ctx + 32) = pos;
        }
        *(s32 *)(ctx + 36) = pos - *(s32 *)(ctx + 32);
    }

    return FUN_060bbdd4(ctx);
}
