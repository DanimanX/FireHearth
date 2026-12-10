/* ROM 0x0600E740 */
// @func 0x0600E740 DECOMPILED
#include "sh2.h"

extern u32 FUN_060091a2(u32 id);
extern u32 FUN_06009166(void);
extern void FUN_06009198(u32 ent);
extern void FUN_06055f78(u32 dst, u32 src, u32 len);
extern u32 FUN_06006648(u32 size);
extern void FUN_06042e00(u32 msg);
extern void FUN_06042e04(void);
extern void FUN_06009372(u32 slot, s16 pal_id, s16 count, u16 *buf);
extern s32 FUN_060afa2c(s16 char_no);
extern void FUN_060af756(s16 char_no, s32 a1, s32 mode, s16 w, s16 h, u32 data);

/* Parses a sprite/palette resource block from *stream, registers or reuses
 * its resource entry by ID, loads palettes via FUN_06009372, and registers
 * each sprite character in VDP1 via FUN_060af756. Returns the resource entry. */
u32 FUN_0600e740(u32 *stream)
{
    u8 file_hdr[32];
    s16 pal_info[2];
    u16 pal_buf[256];
    u8 spr_hdr[8];
    u32 id;
    u32 ent;
    s32 is_new;
    s32 pal_num;
    s32 spr_num;
    s32 pal_idx;
    s32 i;
    s32 j;
    u32 ptr;
    s16 char_no;
    u16 vram_off;
    s32 pix_bytes;

    id = *(u32 *)(*stream);
    *stream += 4;
    ent = FUN_060091a2(id);
    if (ent == 0) {
        is_new = 1;
    } else {
        is_new = 0;
    }

    if (is_new != 0) {
        ent = FUN_06009166();
        FUN_06009198(ent);
        *(s16 *)(ent + 0) = (s16)id;
    }

    FUN_06055f78((u32)file_hdr, *stream, 32);
    *stream += 32;
    if (is_new != 0) {
        *(u32 *)(ent + 8) = *stream;
    }

    *stream += *(u32 *)(file_hdr + 4);
    pal_num = *(s32 *)(*stream);
    *stream += 4 + ((u32)pal_num << 2);
    if (is_new != 0) {
        ptr = FUN_06006648((u32)pal_num << 3);
        *(u32 *)(ent + 20) = ptr;
        if (ptr == 0) {
            FUN_06042e00(0x060A7750);
            FUN_06042e04();
        }
        *(s8 *)(ent + 18) = (s8)pal_num;
    }

    pal_idx = 0;
    for (i = 0; i < pal_num; i++) {
        FUN_06055f78((u32)pal_info, *stream, 4);
        *stream += 4;
        FUN_06055f78((u32)pal_buf, *stream, (u32)((s32)pal_info[1] << 1));
        *stream += (u32)((s32)pal_info[1] << 1);

        for (j = 0; j < (s32)pal_info[1]; j++) {
            pal_buf[j] = (u16)(pal_buf[j] | 0x8000);
        }

        if (is_new != 0) {
            FUN_06009372(*(u32 *)(ent + 20) + ((u32)pal_idx << 3),
                         pal_info[0], pal_info[1], pal_buf);
            *(s8 *)(ent + 19) = 0;
        }
        pal_idx++;
    }

    if (is_new != 0) {
        *(s8 *)(ent + 17) = (s8)pal_idx;
    }

    spr_num = *(s32 *)(*stream);
    *stream += 4 + ((u32)spr_num << 2);
    if (is_new != 0) {
        *(s16 *)(ent + 12) = *(s16 *)0x060A1432;
        *(s16 *)(ent + 14) = (s16)spr_num;
    }

    if ((s32)*(u16 *)0x060A1432 >= 3584) {
        FUN_06042e00(0x060A7778);
        FUN_06042e04();
    }

    for (i = 0; i < spr_num; i++) {
        FUN_06055f78((u32)spr_hdr, *stream, 8);
        *stream += 8;

        if ((s32)*(u16 *)0x060A1432 >= 3584) {
            FUN_06042e00(0x060A7778);
            FUN_06042e04();
        }
        char_no = *(s16 *)0x060A1432;
        *(s16 *)0x0609AB86 = char_no;
        *(u32 *)0x0609AB88 = *(u32 *)0x060C3BE0 + (u32)(u16)char_no * 10;

        vram_off = (u16)FUN_060afa2c(char_no);
        *(u32 *)0x0609AB8C = 0x25C00000 + ((u32)vram_off << 3);
        *(u32 *)0x0609AB90 = *(u32 *)(spr_hdr + 0);
        *(u32 *)0x0609AB94 = *(u32 *)(spr_hdr + 4);

        FUN_060af756(char_no, 0, ((s32)pal_info[0] << 4) & 0x03F0,
                     *(s16 *)(spr_hdr + 4), *(s16 *)(spr_hdr + 6), *stream);

        pix_bytes = ((s32)*(s16 *)(spr_hdr + 4) * (s32)*(s16 *)(spr_hdr + 6)) / 2;
        *stream += (u32)pix_bytes;
        *(s16 *)0x060A1432 = (s16)(*(s16 *)0x060A1432 + 1);
    }

    return ent;
}
