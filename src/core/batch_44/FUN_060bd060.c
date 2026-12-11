/* ROM 0x060BD060 */
// @func 0x060BD060 DECOMPILED
#include "sh2.h"

extern void FUN_060bdc18(s32 handle, s32 *out_size);
extern void FUN_060bd8ba(void);
extern s32  FUN_060bdc68(s32 handle, s32 offset, s32 size);
extern s32  FUN_060bdcb4(s32 *out_words);

typedef struct {
    u8  pad0[0x34];
    s32 f34;
    u8  pad38[0x30C - 0x38];
    s32 f30C;
    s32 f310;
    s32 f314;
    s32 f318;
    s32 f31C;
    s32 *f320;
    s32 *f324;
} Ctx_060bd060;

#define G_CTX (*(Ctx_060bd060 * volatile *)0x060C47F8)

s32 FUN_060bd060(s32 *counter)
{
    s32 local0;
    s32 local4;
    s32 max_len;
    s32 *out_ptr;

    if (G_CTX->f30C == 1) {
        FUN_060bdc18(G_CTX->f310, &local0);
        FUN_060bd8ba();
        (*counter)++;

        local0 -= G_CTX->f314;
        max_len = G_CTX->f318;
        if (local0 >= max_len) {
            local0 = max_len;
        }
        *G_CTX->f320 = local0;

        if (G_CTX->f324 == 0) {
            G_CTX->f30C = 0;
            return 0;
        }
        if (local0 <= 0) {
            G_CTX->f30C = 0;
            out_ptr = G_CTX->f324;
            *out_ptr = 0;
            return 0;
        }
        G_CTX->f30C = 2;
    }

    if (G_CTX->f30C == 2) {
        s32 ret;

        if (G_CTX->f34 != -1) {
            return 2;
        }
        G_CTX->f34 = G_CTX->f310;
        ret = FUN_060bdc68(G_CTX->f310, G_CTX->f314, *G_CTX->f320);
        if (ret != 0) {
            return 2;
        }
        FUN_060bd8ba();
        (*counter)++;
        G_CTX->f30C = 3;
    }

    if (G_CTX->f30C == 3) {
        s32 ret = FUN_060bdcb4(&local4);
        if (ret != 0) {
            return 1;
        }
        FUN_060bd8ba();
        (*counter)++;
        G_CTX->f30C = 0;
        out_ptr = G_CTX->f324;
        *out_ptr = local4 << 1;
        G_CTX->f34 = -1;
        return 0;
    }

    return 1;
}
