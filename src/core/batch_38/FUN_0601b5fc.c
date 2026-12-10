/* ROM 0x0601B5FC */
// @func 0x0601B5FC DECOMPILED
#include "sh2.h"

extern u16 *FUN_06007ba2(s32 offset);
extern void FUN_0601959e(s8 id);
extern void FUN_06007bac(void);

/* Drives a 3-state palette flash effect on obj (state byte at +17, countdown
 * timer at +18). Returns 1 while active, 0 when idle or finished. */
s32 FUN_0601b5fc(u32 obj)
{
    s8 state;
    u32 sub;
    s16 timer;
    s8 id;
    s8 idx;
    s8 pal_idx;
    u16 *dst;
    s32 i;

    state = *(s8 *)(obj + 17);
    if (state == 0) {
        return 0;
    }

    if (state == 1) {
        sub = *(u32 *)(obj + 112);
        if ((*(u16 *)(sub + 92) & 0x0600) != 0) {
            *(s16 *)(obj + 18) = 60;
            *(s8 *)(obj + 17) = (s8)(*(s8 *)(obj + 17) + 1);
            return 1;
        }
        if (*(u32 *)0x060A4928 != 0 || *(s8 *)0x0609AC3C != 0) {
            *(s16 *)(obj + 18) = 60;
            *(s8 *)(obj + 17) = (s8)(*(s8 *)(obj + 17) + 1);
            return 1;
        }
        *(s8 *)(obj + 17) = 0;
        return 0;
    }

    if (state == 2) {
        timer = (s16)(*(s16 *)(obj + 18) - 1);
        *(s16 *)(obj + 18) = timer;
        if (timer > 0) {
            if ((*(u32 *)0x060A144C & 3) == 0) {
                id = *(s8 *)(obj + 251);
                idx = (s8)((id << 1) + (id << 2));
                pal_idx = *(s8 *)(0x0605A6E6 + (s32)idx);
                if ((*(u32 *)0x060A1448 & 1) != 0) {
                    dst = FUN_06007ba2((s32)pal_idx << 4);
                    for (i = 0; i < 16; i++) {
                        dst[i] = 0x7FFF;
                    }
                } else {
                    FUN_0601959e(*(s8 *)(obj + 251));
                }
                FUN_06007bac();
            }
            return 1;
        }

        FUN_0601959e(*(s8 *)(obj + 251));
        FUN_06007bac();
        *(s8 *)(obj + 17) = 0;
        return 0;
    }

    return 0;
}
