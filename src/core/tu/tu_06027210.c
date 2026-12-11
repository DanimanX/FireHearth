/* Translation unit tu_06027210 (0x06027210..0x060274B0) */
#include "sh2.h"

#define G_OUT_0609BF5C  ((u32 *)0x0609BF5C)

extern u32 FUN_060270ec(s8 a0, s8 a1, s8 a2, s8 a3);
extern u16 FUN_06027150(s32 sel, u32 table, u32 raw);
extern u32 FUN_06055b7c(u32 divisor, u32 dividend);
extern s32 FUN_060276bc(s32 unit_size, s32 x, s32 y);
extern void FUN_06026dac(u32 src, u32 dst, s32 size);

/* @func 0x06027210 DECOMPILED */
void FUN_06027210(s32 idx)
{
    u8 t0[2] = { 0, 1 };
    u8 t1[2] = { 1, 0 };
    u8 t2[2] = { 0, 1 };
    u8 t3[5] = { 0, 1, 2, 3, 4 };
    volatile u8 *src;
    volatile u8 *dst;

    src = (volatile u8 *)0x0609C0B0 + (idx * 8);
    dst = (volatile u8 *)0x060A14E0 + (s16)(idx * 76);

    dst[0] = 1;
    dst[1] = t0[(*(volatile u32 *)(src + 0) >> 16) & 1];
    dst[2] = t1[(*(volatile u16 *)(src + 4) >> 15) & 1];
    dst[8] = t2[(*(volatile u16 *)(src + 4) >> 14) & 1];
    dst[5] = t3[(*(volatile u32 *)(src + 0) >> 20) & 7];

    G_OUT_0609BF5C[idx] = FUN_060270ec(
        *(volatile s8 *)(dst + 1),
        *(volatile s8 *)(dst + 5),
        *(volatile s8 *)(dst + 8),
        *(volatile s8 *)(dst + 2)
    );
}

/* @func 0x060272EA DECOMPILED */
void FUN_060272ea(u32 key)
{
    s32 row = (s16)(key >> 16);
    s32 off = (s16)(row * 76);
    u32 *acc;
    u32 *back;
    u32 sum;
    u32 table;
    u32 step;
    u32 rem;

    if (*((u8 *)0x060A14E5 + off) == 1) {
        acc = (u32 *)0x060A16EC;
        back = (u32 *)0x060A16E4;
    } else {
        acc = (u32 *)0x060A16F0;
        back = (u32 *)0x060A16E8;
    }

    sum = *acc + *back;
    table = *(u32 *)(0x0609BF5C + (key << 2));

    step = ((u32)FUN_06027150(2, table, sum) & 0xFFFFu) * 32;

    rem = FUN_06055b7c(step, *acc);
    step -= rem;

    if (*(u32 *)0x0609C114 > step + 16)
        *acc += step;
}

/* @func 0x06027354 DECOMPILED */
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
