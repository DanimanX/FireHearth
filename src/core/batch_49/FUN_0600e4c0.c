/* ROM 0x0600E4C0 */
// @func 0x0600E4C0 DECOMPILED
#include "sh2.h"

extern void FUN_060af756(u16 char_no, u16 color_mode, u16 color,
                         u16 width, u16 height, const void *src);
extern void FUN_06007ae8(s32 dst_off, s32 count, const void *src);

void FUN_0600e4c0(s32 load_palette)
{
    u8 *tbl;
    u8 *tbl_end;
    s32 rem;
    u32 char_no;
    s32 i;
    u32 *slot;
    u32 base;
    u32 pal_tbl;
    s32 pal_count;
    s32 j;
    s32 *off_ptr;
    u8 *entry;
    s16 pal_id;

    tbl = (u8 *)0x0605A6E4;
    tbl_end = tbl + 18;
    while (tbl < tbl_end) {
        char_no = (u32)*(u16 *)0x060A4836 + (u32)(s32)*(s16 *)tbl;
        rem = 40;
        do {
            FUN_060af756((u16)char_no, 0, 0, 16, 8, (const void *)0);
            char_no++;
            FUN_060af756((u16)char_no, 0, 0, 16, 8, (const void *)0);
            char_no++;
            rem -= 2;
        } while (rem != 0);
        tbl += 6;
        *(u16 *)0x060A1432 = (u16)char_no;
    }

    for (i = 0; i < 3; i++) {
        slot = (u32 *)(0x0609AA90 + (s32)(s8)(i * 36));
        base = *(u32 *)(0x0605A6C8 + (i << 3)) + 4U;
        slot[0] = base;
        slot[1] = *(u32 *)(0x0605A6B8 + (i << 2));
        slot[2] = base + (*(u32 *)(base + 0) & ~3U);
        slot[3] = base + (*(u32 *)(base + 8) & ~3U);
        slot[4] = base + (*(u32 *)(base + 16) & ~3U);

        pal_tbl = slot[3];
        pal_count = *(s32 *)pal_tbl;
        tbl = (u8 *)(0x0605A6E4 + (s32)(s8)(i * 6));
        off_ptr = (s32 *)(pal_tbl + 4U);

        for (j = 0; j < pal_count; j++) {
            entry = (u8 *)(pal_tbl + (u32)((*off_ptr / 4) << 2));
            pal_id = *(s16 *)entry;
            if ((s32)pal_id == (s32)*(s8 *)(tbl + 2)) {
                slot[5] = (u32)(entry + 4);
            }
            if ((s32)pal_id == (s32)*(s8 *)(tbl + 3)) {
                slot[6] = (u32)(entry + 4);
            }
            if ((s32)pal_id == (s32)*(s8 *)(tbl + 4)) {
                slot[7] = (u32)(entry + 4);
            }
            if ((s32)pal_id == (s32)*(s8 *)(tbl + 5)) {
                slot[8] = (u32)(entry + 4);
            }
            if (load_palette != 0) {
                FUN_06007ae8((s32)pal_id << 4, 16, (const void *)(entry + 4));
            }
            off_ptr++;
        }
    }
}
