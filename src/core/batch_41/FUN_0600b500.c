/* ROM 0x0600B500 */
// @func 0x0600B500 DECOMPILED
#include "sh2.h"

extern s32 FUN_0600adb8(s32 id);
extern s32 FUN_0600adca(s32 id);

void FUN_0600b500(u16 *out, u8 *obj, u16 *spr, s16 char_id)
{
    u16 ctrl;
    s16 id;
    s32 mode;
    s32 col;
    u32 pmod;
    s32 col_out;
    s32 pal_idx;
    s8 flag114;
    u8 *pal_tbl;
    u8 b145;
    s8 b144;
    s8 b142;
    s8 b141;

    ctrl = (u16)(((spr[3] & 15) << 4) ^ ((s32)(*(s8 *)(obj + 140)) << 4));

    if (char_id == -1) {
        id = (s16)(*(s16 *)(obj + 112) + (spr[2] & 0x7FFF));
    } else {
        id = char_id;
    }

    mode = FUN_0600adb8(id);

    if (*(u32 *)(obj + 172) != 0) {
        pal_idx = ((s32)(s16)spr[3] & 0xFF00) >> 8;
        flag114 = *(s8 *)(obj + 114);
        if (flag114 >= 0) {
            pal_tbl = *(u8 **)(*(u8 **)(obj + 172) + 20);
            col = *(s16 *)(pal_tbl + (pal_idx << 3));
        } else {
            col = flag114 & 127;
        }
        col = (col << 4) & 0x03F0;
    } else {
        col = FUN_0600adca(id);
    }

    b145 = *(u8 *)(obj + 145);
    pmod = (((u32)b145 & 0xE0) << 8) | (u32)mode | 0x0080;

    if ((u16)mode == 8 || (u16)mode == 40) {
        pmod |= ((u32)b145 & 3);
        col_out = col;
    } else {
        b144 = *(s8 *)(obj + 144);
        b142 = *(s8 *)(obj + 142);
        b141 = *(s8 *)(obj + 141);
        if (b141 == 0) {
            col_out = (((s32)b142 | (s32)b144) << 8) | col;
        } else if (b141 == 1) {
            col_out = (((s32)b142 | (s32)b144) << 8) | 0x02B0;
        } else if (b141 == 2) {
            pmod |= 0x8000;
            col_out = ((s32)b142 | (s32)b144) << 8;
        } else {
            col_out = (s32)b144;
        }
    }

    out[0] = ctrl;
    out[1] = (u16)pmod;
    out[2] = (u16)col_out;
    out[3] = (u16)id;
}
