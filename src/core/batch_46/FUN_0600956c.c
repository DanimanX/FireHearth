/* ROM 0x0600956C */
// @func 0x0600956C DECOMPILED
#include "sh2.h"

extern void FUN_06006952(u32 stream, void *dst, s32 len);
extern u8 *FUN_06009166(void);
extern void FUN_06009198(u8 *obj);
extern u8 *FUN_060091a2(u32 id);
extern void *FUN_06006664(s32 size, s32 align);
extern void FUN_06042e00(void *msg);
extern void FUN_06042e04(void);
extern void FUN_06009796(u32 stream, s32 count);
extern void FUN_06009372(void *dst, s16 a, s16 b, u16 *buf);
extern void FUN_060af756(s16 tex_id, s32 mode, s32 attr, s32 w, s32 h, s32 flag);
extern u16 FUN_060afa2c(s16 tex_id);

#define G_060A1432 (*(volatile u16 *)0x060A1432)

u8 *FUN_0600956c(u32 stream, s32 alloc_flag)
{
    u32 header_id;
    u32 info_buf[8];
    s32 count1;
    s32 count2;
    s32 i;
    s32 pal_idx;
    u16 pal_meta[2];
    u16 pal_buf[256];
    s16 tex_hdr[4];
    u16 tex_id;
    u16 vram_off;
    u8 *obj;
    void *ptr;

    FUN_06006952(stream, &header_id, 4);

    if (alloc_flag != 0) {
        obj = FUN_06009166();
        FUN_06009198(obj);
        *(u16 *)(obj + 0) = (u16)header_id;
    } else {
        obj = FUN_060091a2(header_id);
    }

    FUN_06006952(stream, info_buf, 32);

    if (alloc_flag != 0) {
        ptr = FUN_06006664((s32)info_buf[1], 2);
        *(void **)(obj + 8) = ptr;
        if (ptr == 0) {
            FUN_06042e00((void *)0x060A76C8);
            FUN_06042e04();
        }
    }

    FUN_06006952(stream, *(void **)(obj + 8), (s32)info_buf[1]);
    FUN_06006952(stream, &count1, 4);
    FUN_06009796(stream, count1);

    if (alloc_flag != 0) {
        ptr = FUN_06006664(count1 << 3, 2);
        *(void **)(obj + 20) = ptr;
        if (ptr == 0) {
            FUN_06042e00((void *)0x060A76C8);
            FUN_06042e04();
        }
    }

    *(u8 *)(obj + 18) = (u8)count1;
    pal_idx = 0;

    for (i = 0; i < count1; i++) {
        FUN_06006952(stream, pal_meta, 4);
        FUN_06006952(stream, pal_buf, (s32)(s16)pal_meta[1] << 1);
        FUN_06009372(*(u8 **)(obj + 20) + (pal_idx << 3),
                     (s16)pal_meta[0], (s16)pal_meta[1], pal_buf);
        pal_idx++;
        *(u8 *)(obj + 19) = 0;
    }

    *(u8 *)(obj + 17) = (u8)pal_idx;
    FUN_06006952(stream, &count2, 4);
    FUN_06009796(stream, count2);

    *(u16 *)(obj + 12) = G_060A1432;
    *(u16 *)(obj + 14) = (u16)count2;

    if (G_060A1432 >= 0x0E00) {
        FUN_06042e00((void *)0x060A76F0);
        FUN_06042e04();
    }

    for (i = 0; i < count2; i++) {
        FUN_06006952(stream, tex_hdr, 8);
        tex_id = G_060A1432;
        if (G_060A1432 >= 0x0E00) {
            FUN_06042e00((void *)0x060A76F0);
            FUN_06042e04();
        }
        FUN_060af756((s16)tex_id, 0, ((s32)(s16)pal_meta[0] << 4) & 0x03F0,
                     (s32)tex_hdr[2], (s32)tex_hdr[3], 0);
        vram_off = FUN_060afa2c((s16)tex_id);
        FUN_06006952(stream, (void *)(0x25C00000 + ((u32)vram_off << 3)),
                     ((s32)tex_hdr[2] * (s32)tex_hdr[3]) / 2);
        G_060A1432 = (u16)(G_060A1432 + 1);
    }

    return obj;
}
