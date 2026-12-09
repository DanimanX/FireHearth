/* ROM 0x060B34BE */
// @func 0x060B34BE DECOMPILED
#include "sh2.h"

#define G_060B3500 (*(u16 *)0x060B3500)
#define G_060B35E6 (*(u16 *)0x060B35E6)
#define G_060B35E8 (*(u32 *)0x060B35E8)
#define G_060B35EC (*(u32 *)0x060B35EC)

extern u32 FUN_060b391e(void);
extern u32 FUN_060b38d4(u32);

/* Reads a 10-byte source struct, packs fields into a 10-byte output buffer
   at HIGH_WORK_RAM+2, and writes a BIOS constant word at offset 7.
   Returns 0 on success, 1 if the allocation check fails. */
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
    __asm__ volatile ("stc sr, %0" : "=r"(cache_index));
    cache_index = (cache_index >> 4) & 0xF;

    __asm__ volatile ("ldc %0, sr" :: "r"(saved_sr));

    alloc_result = FUN_060b391e();

    if ((alloc_result & 0xFF) != 0) {
        temp = (cache_index & 0xF) << 4;
        __asm__ volatile ("stc sr, %0" : "=r"(temp2));
        temp2 = (temp2 & (G_060B3500 & 0xFFFF)) | temp;
        __asm__ volatile ("ldc %0, sr" :: "r"(temp2));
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
    __asm__ volatile ("stc sr, %0" : "=r"(temp2));
    temp2 = (temp2 & (G_060B35E6 & 0xFFFF)) | temp;
    __asm__ volatile ("ldc %0, sr" :: "r"(temp2));

    return 0;
}
