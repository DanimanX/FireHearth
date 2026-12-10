/* ROM 0x060BD060 */
// @func 0x060BD060 DECOMPILED
#include "sh2.h"

extern void FUN_060bdc18(s32 handle, s32 *out_size);
extern void FUN_060bd8ba(void);
extern s32  FUN_060bdc68(s32 handle, s32 offset, s32 size);
extern s32  FUN_060bdcb4(s32 *out_words);

#define G_CTX (*(u8 * volatile *)0x060C47F8)
#define CTX_S32(off) (*(volatile s32 *)(G_CTX + (off)))
#define CTX_PTR(off) (*(s32 * volatile *)(G_CTX + (off)))

s32 FUN_060bd060(s32 *counter)
{
    s32 local0;
    s32 local4;
    s32 max_len;
    s32 *out_ptr;

    if (CTX_S32(0x30C) == 1) {
        FUN_060bdc18(CTX_S32(0x310), &local0);
        FUN_060bd8ba();
        (*counter)++;

        local0 -= CTX_S32(0x314);
        max_len = CTX_S32(0x318);
        if (local0 >= max_len) {
            local0 = max_len;
        }
        *CTX_PTR(0x320) = local0;

        if (CTX_PTR(0x324) == 0) {
            CTX_S32(0x30C) = 0;
            return 0;
        }
        if (local0 <= 0) {
            CTX_S32(0x30C) = 0;
            out_ptr = CTX_PTR(0x324);
            *out_ptr = 0;
            return 0;
        }
        CTX_S32(0x30C) = 2;
    }

    if (CTX_S32(0x30C) == 2) {
        if (CTX_S32(0x34) != -1) {
            return 2;
        }
        CTX_S32(0x34) = CTX_S32(0x310);
        if (FUN_060bdc68(CTX_S32(0x310), CTX_S32(0x314), *CTX_PTR(0x320)) != 0) {
            return 2;
        }
        FUN_060bd8ba();
        (*counter)++;
        CTX_S32(0x30C) = 3;
    }

    if (CTX_S32(0x30C) == 3) {
        if (FUN_060bdcb4(&local4) != 0) {
            return 1;
        }
        FUN_060bd8ba();
        (*counter)++;
        CTX_S32(0x30C) = 0;
        out_ptr = CTX_PTR(0x324);
        *out_ptr = local4 << 1;
        CTX_S32(0x34) = -1;
        return 0;
    }

    return 1;
}
