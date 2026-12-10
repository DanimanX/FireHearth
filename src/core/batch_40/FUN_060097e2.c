/* ROM 0x060097E2 */
// @func 0x060097E2 DECOMPILED
#include "sh2.h"

extern s32 FUN_060094d8(s16 id);
extern void FUN_060092ae(u32 entry);
extern void FUN_06007ac8(s32 slot_offset, s32 count, u16 *colors);

#define G_060BFBCC (*(volatile s16 *)0x060BFBCC)
#define G_060908D0 ((volatile u32 *)0x060908D0)

/* Iterates over active entries returned by FUN_060094d8, updates each via
 * FUN_060092ae, and for indices 0, 1, 4, 5, 6, 7 sets bit 15 on the palette
 * colors before uploading them via FUN_06007ac8. */
void FUN_060097e2(void)
{
    s32 count;
    s32 i;
    s32 j;
    u32 entry;
    u32 pal_info;
    u16 *colors;
    s32 pal_count;
    s32 slot;

    count = FUN_060094d8(G_060BFBCC);
    for (i = 0; i < count; i++) {
        FUN_060092ae(G_060908D0[i]);
        switch (i) {
        case 0:
        case 1:
        case 4:
        case 5:
        case 6:
        case 7:
            entry = G_060908D0[i];
            pal_info = *(volatile u32 *)(entry + 20);
            colors = (u16 *)(*(volatile u32 *)(pal_info + 4));
            pal_count = (s32)(*(volatile s16 *)(pal_info + 2));
            for (j = 0; j < pal_count; j++) {
                colors[j] = (u16)(colors[j] | 0x8000U);
            }
            colors = (u16 *)(*(volatile u32 *)(pal_info + 4));
            pal_count = (s32)(*(volatile s16 *)(pal_info + 2));
            slot = (s32)(*(volatile s16 *)pal_info);
            FUN_06007ac8(slot << 4, pal_count, colors);
            break;
        case 2:
        case 8:
        default:
            break;
        }
    }
}
