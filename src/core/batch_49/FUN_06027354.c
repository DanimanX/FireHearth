/* ROM 0x06027354 */
// @func 0x06027354 DECOMPILED
#include "sh2.h"

extern void FUN_060272ea(s32 arg0);
extern s32  FUN_060276bc(s32 unit_size, s32 x, s32 y);
extern void FUN_06026dac(u32 src, u32 dst, s32 size);
extern u16  FUN_06027150(s32 mode, u32 param1, u32 param2);

void FUN_06027354(s32 layer, u32 src)
{
    s16 stage_off;
    s32 bank_idx;
    u32 vram_off;
    s32 data_size;
    u32 layer_off4;
    s16 *layer_info;
    s32 unit_size;
    s32 y;
    s32 x;
    s32 tile_off;
    u32 param_base;
    u32 param_add;
    u16 delta;
    s32 count;
    u16 *p16;
    u32 *p32;

    FUN_060272ea(layer);

    stage_off = (s16)(*(s16 *)0x060BFBCC * 52);
    bank_idx = (s32)*(s8 *)(0x06068B11 + stage_off);
    vram_off = *(u32 *)(0x0606866C + (bank_idx << 6) + (layer << 4));

    data_size = *(s32 *)0x0609C104 - 16;
    layer_off4 = (u32)layer << 2;
    *(s32 *)(0x060A16F4 + layer_off4) = data_size;

    layer_info = (s16 *)(0x0609BF78 + (s16)((s16)layer * 52));
    unit_size = data_size / ((s32)layer_info[0] * (s32)layer_info[1]);

    for (y = 0; y < (s32)layer_info[1]; y++) {
        for (x = 0; x < (s32)layer_info[0]; x++) {
            tile_off = FUN_060276bc(unit_size, x, y);
            FUN_06026dac(src, 0x25E00000U + vram_off + (u32)tile_off, unit_size);
        }
    }

    if (*(u8 *)(0x060A14E5 + (s16)((s16)layer * 76)) == 1) {
        param_add = *(u32 *)0x060A16EC;
        param_base = *(u32 *)0x060A16E4;
    } else {
        param_add = *(u32 *)0x060A16F0;
        param_base = *(u32 *)0x060A16E8;
    }

    if (*(u32 *)0x0609C114 != 0) {
        delta = FUN_06027150(1, *(u32 *)(0x0609BF5C + layer_off4), param_base + param_add);
        if (delta != 0) {
            if (*(u32 *)(0x0609BF5C + layer_off4) != 0) {
                p16 = (u16 *)(0x25E00000U + vram_off);
                count = data_size / 2;
                while (count != 0) {
                    *p16 = (u16)(*p16 + delta);
                    p16++;
                    count--;
                }
            } else {
                p32 = (u32 *)(0x25E00000U + vram_off);
                count = data_size / 4;
                while (count != 0) {
                    *p32 += (u32)delta;
                    p32++;
                    count--;
                }
            }
        }
    }
}
