/* Translation unit tu_0602a3cc (0x0602A3CC..0x0602A4F4) */
#include "sh2.h"

#define G_060C269C ((volatile u8 *)0x060C269C)
#define G_060C54D8 (*(volatile u16 *)0x060C54D8)
#define G_060A4788 ((volatile u32 *)0x060A4788)

/* @func 0x0602A3CC DECOMPILED */
void FUN_0602a3cc(s16 sign_flag, u8 *descriptor)
{
    u16 flags;
    volatile u8 *work_base;
    volatile u32 *dest_ptr = (volatile u32 *)0;
    u32 mask;
    u16 tmp16;

    work_base = G_060C269C;

    flags = descriptor[3] & 1;
    flags |= (descriptor[2] << 1) & 2;
    flags |= (descriptor[1] << 2) & 4;
    flags |= (descriptor[0] << 3) & 8;
    flags |= (descriptor[4] << 4) & 48;

    tmp16 = *(volatile u16 *)(work_base + 42);
    if (sign_flag == 0) {
        dest_ptr = (volatile u32 *)(work_base + 48);
        *(volatile u16 *)(work_base + 42) = (u16)((tmp16 & 0xFF00u) | flags);
    } else if (sign_flag == 1) {
        dest_ptr = (volatile u32 *)(work_base + 52);
        *(volatile u16 *)(work_base + 42) = (u16)((tmp16 & 0x00FFu) | ((u16)flags << 8));
    } else {
        return;
    }

    mask = (*(u32 *)(descriptor + 8) >> 1) & 0x0007FFFFu;
    *dest_ptr = mask;

    if (G_060C54D8 == 0) {
        G_060C54D8 = 1;
    }
}

/* @func 0x0602A450 DECOMPILED */
void FUN_0602a450(s16 index, u8 *pEntry)
{
    volatile u32 *workBase;
    u16 i;
    u32 offset;

    if (index != 0 && index != 1)
        return;

    pEntry[2] = 0;
    pEntry[1] = 0;
    pEntry[0] = 0;
    pEntry[3] = 0;
    *(u32 *)(pEntry + 8) = 0;
    *(u32 *)(pEntry + 12) = 0;
    pEntry[4] = 0;
    *(u16 *)(pEntry + 0x0A90) = 0;

    offset = 0;
    i = 0;
    do {
        *(u32 *)(pEntry + 16 + offset) = 0;
        offset += 4;
        *(u32 *)(pEntry + 16 + offset) = 0;
        offset += 4;
        *(u32 *)(pEntry + 16 + offset) = 0;
        offset += 4;
        i += 3;
    } while (i < 0x02A0);

    FUN_0602a3cc(index, pEntry);

    workBase = G_060A4788;
    workBase[index + 4] = 0;
    workBase[index] = 0;
    workBase[index + 2] = 0;
}
