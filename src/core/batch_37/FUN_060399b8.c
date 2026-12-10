/* ROM 0x060399B8 */
// @func 0x060399B8 DECOMPILED
#include "sh2.h"

extern void FUN_060af756(s32 slot, s32 arg1, s32 attr, s32 width, s32 height, void *data);

/* Registers a sequence of textures/sprites from the archive at *0x060A4CD4
 * using the 0xFF-terminated attribute byte table at 0x060747DA, allocating
 * sequential slots starting at 0x060A1432 and recording the starting slot in
 * 0x060A4CCA and the entry count in 0x060A4CCE. */
void FUN_060399b8(void)
{
    volatile u16 *start_slot;
    volatile u16 *cur_slot;
    volatile s8 *attr_tbl;
    u16 i;

    start_slot = (volatile u16 *)0x060A4CCA;
    cur_slot = (volatile u16 *)0x060A1432;
    attr_tbl = (volatile s8 *)0x060747DA;

    *start_slot = *cur_slot;
    i = 0;

    while (attr_tbl[i] != -1) {
        u32 base;
        u32 off;
        u8 *entry;
        u8 *data;
        s32 attr;

        base = *(volatile u32 *)0x060A4CD4;
        off = (*(u32 *)(base + ((u32)i << 2))) & ~3UL;
        entry = (u8 *)(base + off);
        data = entry + 16 + ((u32)(*(u16 *)(entry + 2)) << 1);
        attr = (s32)((((u32)(attr_tbl[i] & 63) << 4) & 0x03F0UL) | 0x5000UL);

        FUN_060af756((s32)(s16)(*start_slot + i),
                     0,
                     attr,
                     (s32)(*(s16 *)(entry + 4)),
                     (s32)(*(s16 *)(entry + 6)),
                     data);

        i++;
        *cur_slot = (u16)(*cur_slot + 1);
    }

    *(volatile u16 *)0x060A4CCE = i;
}
