/* ROM 0x06008958 */
// @func 0x06008958 DECOMPILED
#include "sh2.h"

/* Loads an object/sprite data file into memory and VDP1 VRAM.
 * Entry 0x06008958 passes alloc_flag=1 (allocate new object node and buffers);
 * entry 0x0600895C passes alloc_flag=0 (reload into existing object by id). */
extern u8 *FUN_06009166(void);
extern u8 *FUN_060091a2(s16 id);
extern void *FUN_06026d8a(const char *filename);
extern void FUN_06026e00(void *fp, void *buf, s32 size);
extern void FUN_06026e60(void *fp);
extern void *FUN_06006664(s32 size, s32 align);
extern void FUN_06006706(void *ptr);
extern void FUN_06009372(void *dst, s16 id, s16 count, u16 *data);
extern void FUN_060093b6(void *dst, s16 flag, s16 count, u16 *data);
extern void FUN_06042e00(const char *msg);
extern void FUN_06042e04(void);
extern void FUN_060af756(s16 char_no, s32 color_mode, s32 color_bank,
                         s32 width, s32 height, s32 flag);
extern u16 FUN_060afa2c(s16 char_no);

#define G_OBJ_LIST_HEAD (*(volatile u32 *)0x060908C0)
#define G_CHAR_COUNT    (*(volatile u16 *)0x060A1432)
#define STR_NO_MEM      ((const char *)0x060A75B0)
#define STR_CHAR_OVER   ((const char *)0x060A75D8)
#define VDP1_VRAM_BASE  0x25C00000UL

static u8 *set_object_data_common(s16 id, const char *filename, s32 alloc_flag)
{
    u8 *obj;
    void *fp;
    u32 hdr[8];
    s16 chunk_hdr[2];
    u16 pal_buf[256];
    s16 char_hdr[4];
    s32 num_palettes;
    s32 num_chars;
    s32 active_count;
    s32 i;
    s32 tmp_size;
    void *tmp_buf;
    void *ptr;
    s32 pixel_bytes;
    u16 char_no;
    s32 color_mode;
    s32 color_bank;
    u16 vram_off;

    if (alloc_flag != 0) {
        obj = FUN_06009166();
        *(u32 *)(obj + 32) = G_OBJ_LIST_HEAD;
        G_OBJ_LIST_HEAD = (u32)obj;
        *(s16 *)(obj + 0) = id;
    } else {
        obj = FUN_060091a2(id);
    }

    fp = FUN_06026d8a(filename);
    FUN_06026e00(fp, hdr, 32);

    if (alloc_flag != 0) {
        ptr = FUN_06006664((s32)hdr[1], 2);
        *(u32 *)(obj + 8) = (u32)ptr;
        if (ptr == 0) {
            FUN_06042e00(STR_NO_MEM);
            FUN_06042e04();
        }
    }

    FUN_06026e00(fp, (void *)(*(u32 *)(obj + 8)), (s32)hdr[1]);

    FUN_06026e00(fp, &num_palettes, 4);
    tmp_size = num_palettes << 2;
    tmp_buf = FUN_06006664(tmp_size, 2);
    if (tmp_buf == 0) {
        FUN_06042e00(STR_NO_MEM);
        FUN_06042e04();
    }
    FUN_06026e00(fp, tmp_buf, tmp_size);
    FUN_06006706(tmp_buf);

    if (alloc_flag != 0) {
        ptr = FUN_06006664(num_palettes << 3, 2);
        *(u32 *)(obj + 20) = (u32)ptr;
        if (ptr == 0) {
            FUN_06042e00(STR_NO_MEM);
            FUN_06042e04();
        }
    }

    *(u8 *)(obj + 18) = (u8)num_palettes;
    active_count = 0;
    for (i = 0; i < num_palettes; i++) {
        FUN_06026e00(fp, chunk_hdr, 4);
        FUN_06026e00(fp, pal_buf, (s32)chunk_hdr[1] << 1);
        if (alloc_flag != 0) {
            if (chunk_hdr[0] >= 64 && chunk_hdr[0] <= 66) {
                *(u8 *)(obj + 19) = 1;
            }
            if (chunk_hdr[0] >= 96 && chunk_hdr[0] <= 98) {
                *(u8 *)(obj + 19) = 2;
            }
            if (chunk_hdr[0] >= 80 && chunk_hdr[0] <= 95) {
                if (chunk_hdr[0] == 80) {
                    ptr = FUN_06006664(8, 2);
                    *(u32 *)(obj + 24) = (u32)ptr;
                    if (ptr == 0) {
                        FUN_06042e00(STR_NO_MEM);
                        FUN_06042e04();
                    }
                    FUN_06009372((void *)(*(u32 *)(obj + 24)),
                                 chunk_hdr[0], chunk_hdr[1], pal_buf);
                } else {
                    FUN_060093b6((void *)(*(u32 *)(obj + 24)),
                                 0, chunk_hdr[1], pal_buf);
                }
            } else {
                FUN_06009372((u8 *)(*(u32 *)(obj + 20)) + (active_count << 3),
                             chunk_hdr[0], chunk_hdr[1], pal_buf);
                if (*(s8 *)(obj + 19) == 1 || *(s8 *)(obj + 19) == 2 ||
                    chunk_hdr[0] <= 63) {
                    active_count++;
                }
            }
        }
    }

    *(u8 *)(obj + 17) = (u8)active_count;

    FUN_06026e00(fp, &num_chars, 4);
    tmp_size = num_chars << 2;
    tmp_buf = FUN_06006664(tmp_size, 2);
    if (tmp_buf == 0) {
        FUN_06042e00(STR_NO_MEM);
        FUN_06042e04();
    }
    FUN_06026e00(fp, tmp_buf, tmp_size);
    FUN_06006706(tmp_buf);

    *(u16 *)(obj + 12) = G_CHAR_COUNT;
    *(u16 *)(obj + 14) = (u16)num_chars;
    if (G_CHAR_COUNT >= 0x0E00) {
        FUN_06042e00(STR_CHAR_OVER);
        FUN_06042e04();
    }

    for (i = 0; i < num_chars; i++) {
        FUN_06026e00(fp, char_hdr, 8);
        pixel_bytes = (s32)char_hdr[2] * (s32)char_hdr[3];
        if (char_hdr[0] == 0) {
            pixel_bytes /= 2;
        }
        char_no = G_CHAR_COUNT;
        if (G_CHAR_COUNT >= 0x0E00) {
            FUN_06042e00(STR_CHAR_OVER);
            FUN_06042e04();
        }
        color_mode = (char_hdr[0] != 0) ? 32 : 0;
        color_bank = ((s32)chunk_hdr[0] << 4) & 0x03F0;
        FUN_060af756((s16)char_no, color_mode, color_bank,
                     (s32)char_hdr[2], (s32)char_hdr[3], 0);
        vram_off = FUN_060afa2c((s16)char_no);
        FUN_06026e00(fp, (void *)(VDP1_VRAM_BASE + ((u32)vram_off << 3)),
                     pixel_bytes);
        G_CHAR_COUNT = (u16)(G_CHAR_COUNT + 1);
    }

    FUN_06026e60(fp);
    return obj;
}

u8 *FUN_06008958(s16 id, const char *filename)
{
    return set_object_data_common(id, filename, 1);
}
