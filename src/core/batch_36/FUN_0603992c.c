/* ROM 0x0603992C */
// @func 0x0603992C DECOMPILED
#include "sh2.h"

/* Iterates over the -1-terminated byte table at 0x060747CC, registering each
 * entry from the resource table pointed to by 0x060A4CD8 via FUN_060af756,
 * incrementing the slot counter at 0x060A1432, and storing the count at
 * 0x060A4CCC. */
extern void FUN_060af756(s32 slot, s32 arg2, u32 flags, s32 w, s32 h, u8 *data);

#define G_060A4CC8 (*(volatile u16 *)0x060A4CC8)
#define G_060A4CCC (*(volatile u16 *)0x060A4CCC)
#define G_060A4CD8 (*(u8 * volatile *)0x060A4CD8)
#define G_060A1432 (*(volatile u16 *)0x060A1432)
#define G_060747CC ((volatile s8 *)0x060747CC)

void FUN_0603992c(void)
{
    u16 i;
    u8 *base;
    u32 offset;
    u8 *entry;
    u8 *data;
    u32 flags;
    s32 slot;
    s32 w;
    s32 h;

    G_060A4CC8 = G_060A1432;
    i = 0;

    while (G_060747CC[i] != -1) {
        base = G_060A4CD8;
        offset = *(u32 *)(base + (u32)i * 4);
        offset = (offset >> 2) << 2;
        entry = base + offset;

        data = entry + 16 + (u32)(*(u16 *)(entry + 2)) * 2;
        flags = ((((u32)((s32)G_060747CC[i] & 0x3F)) << 4) & 0x03F0U) | 0x5000U;
        h = (s32)(*(s16 *)(entry + 6));
        w = (s32)(*(s16 *)(entry + 4));
        slot = (s32)(*(s16 *)&G_060A4CC8) + (s32)i;

        FUN_060af756(slot, 0, flags, w, h, data);

        i++;
        G_060A1432 = (u16)(G_060A1432 + 1);
    }

    G_060A4CCC = i;
}
