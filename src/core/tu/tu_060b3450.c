/* Translation unit tu_060b3450 (0x060B3450..0x060B37A8) */
#include "sh2.h"

extern u32 get_sr(void);      /* SH-2: stc sr,r0 */
extern void set_sr(u32 v);    /* SH-2: ldc r4,sr */
extern u8 FUN_060b391e(void);
extern u32 FUN_060b38d4(u32);

#define G_060B3500 (*(u16 *)0x060B3500)
#define G_060B35E6 (*(u16 *)0x060B35E6)
#define G_060B35E8 (*(u32 *)0x060B35E8)
#define G_060B35EC (*(u32 *)0x060B35EC)

/* @func 0x060B3450 DECOMPILED */
u32 FUN_060b3450(u32 arg)
{
    u32 imask, sr;

    sr = get_sr();
    imask = (sr >> 4) & 15;
    sr = get_sr();
    sr = (sr & 0xFF0F) | 0xF0;
    set_sr(sr);

    if ((u8)FUN_060b391e() == 0) {
        sr = get_sr();
        sr = (sr & 0xFF0F) | (imask << 4);
        set_sr(sr);
        return 1;
    }

    *(u8 *)(*(u32 *)0x060C46C0 + 2) = (u8)arg;
    *(u16 *)(*(u32 *)0x060C46C0) = 0x8600;

    sr = get_sr();
    sr = (sr & 0xFF0F) | (imask << 4);
    set_sr(sr);
    return 0;
}

/* @func 0x060B34BE DECOMPILED */
u32 FUN_060b34be(u8 *source)
{
    u32 saved_sr;
    u32 cache_index;
    u32 alloc_result;
    u32 *work_base;
    u8 *out_ptr;
    u32 temp;
    u32 temp2;

    saved_sr = (G_060B3500 & 0xFFFF) | 0xF0;
    cache_index = get_sr();
    cache_index = (cache_index >> 4) & 0xF;

    set_sr(saved_sr);

    alloc_result = (u32)FUN_060b391e();

    if ((alloc_result & 0xFF) != 0) {
        temp = (cache_index & 0xF) << 4;
        temp2 = get_sr();
        temp2 = (temp2 & (G_060B3500 & 0xFFFF)) | temp;
        set_sr(temp2);
        return 1;
    }

    work_base = (u32 *)G_060B35E8;
    out_ptr = (u8 *)(*(u32 *)work_base + 2);

    out_ptr[0] = source[0];

    temp = (u32)source[1] << 6;
    alloc_result = FUN_060b38d4((u32)source[2]);
    temp |= (alloc_result & 0xFFFF);
    out_ptr[1] = (u8)(temp & 0xFF);

    temp = (u32)(*(u16 *)(source + 4) & 0xFFFF);
    out_ptr[2] = (u8)((temp >> 8) & 0xFF);
    out_ptr[3] = (u8)(temp & 0xFF);

    temp = ((u32)source[6] << 6) | (u32)source[7];
    out_ptr[4] = (u8)(temp & 0xFF);

    temp = ((u32)source[8] << 6) | (u32)source[9];
    out_ptr[5] = (u8)(temp & 0xFF);

    temp = *(u32 *)work_base;
    *(u16 *)(out_ptr + 6) = (u16)G_060B35EC;

    temp = (cache_index & 0xF) << 4;
    temp2 = get_sr();
    temp2 = (temp2 & (G_060B35E6 & 0xFFFF)) | temp;
    set_sr(temp2);

    return 0;
}
