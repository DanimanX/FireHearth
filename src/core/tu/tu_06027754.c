/* Translation unit tu_06027754 (0x06027754..0x06027E9A, 1862 bytes) */
#include "sh2.h"

#define G_060A14E5 (*(u8  *)0x060A14E5)
#define G_0609C114 (*(u32 *)0x0609C114)
#define G_0609C204 (*(u32 *)0x0609C204)
#define G_060A16EC (*(u32 *)0x060A16EC)
#define G_060A47A8 (*(s16 *)0x060A47A8)
#define G_060A16E4 (*(u32 *)0x060A16E4)
#define G_060A16F0 (*(u32 *)0x060A16F0)
#define G_060A16E8 (*(u32 *)0x060A16E8)
#define G_0609BF5C (*(u32 *)0x0609BF5C)
#define G_060A14EA (*(u32 *)0x060A14EA)
#define G_0609C124 (*(u32 *)0x0609C124)
#define G_0609C218 (*(u16 *)0x0609C218)
#define G_06069BB8 (*(u32 *)0x06069BB8)
#define G_060A14E0 (*(u32 *)0x060A14E0)
#define G_060BFBCC (*(u16 *)0x060BFBCC)
#define G_0606866C (*(u32 *)0x0606866C)
#define G_06068B11 (*(u8  *)0x06068B11)
#define G_25E00000 (*(u32 *)0x25E00000)
#define G_060A173C (*(s16 *)0x060A173C)

extern void FUN_06026dac(u32 a, u32 b, u32 c);
extern void FUN_06026eca(u32 src, u32 offset);
extern u16 FUN_06027150(s32 a, u32 b, u32 c);
extern void FUN_060ab330(s16 value, void *record);
extern u32 FUN_060276bc(s32, s32, s32);

typedef struct {
    u8 unk00;
    u8 unk01;
    u8 unk02;
    u8 pad03[2];
    u8 unk05;
    u8 pad06[4];
    u16 unk0a;
    u8 pad0c[64];
} S060A14E0;

typedef struct {
    u32 w[4];
} Hdr16;

/* @func 0x06027754 DECOMPILED */
void FUN_06027754(s32 index, u32 arg4)
{
    u32 *slot_c204 = &((u32 *)0x0609C204)[index];
    u32 table_entry;
    u32 *accum;
    s16 sentinel;
    u32 output_ptr;
    u16 *flag_ea;

    table_entry = G_0609C114 - 16;

    if (*(u8 *)(0x060A14E5u + (s16)((s16)index * 76)) == 1) {
        accum = &G_060A16EC;
        sentinel = G_060A47A8;
        if (sentinel == -1) {
            *slot_c204 = *accum + G_060A16E4;
        } else {
            *slot_c204 = (s32)sentinel;
        }
        output_ptr = *slot_c204 + 0x25E00000u;
    } else {
        accum = &G_060A16F0;
        *slot_c204 = *accum + G_060A16E8;
        output_ptr = *slot_c204 + 0x25E00000u;
    }

    FUN_06026dac(arg4, output_ptr, table_entry);

    flag_ea = (u16 *)(0x060A14EAu + (s16)((s16)index * 76));
    *flag_ea |= FUN_06027150(0, ((u32 *)0x0609BF5C)[index], *slot_c204);

    if (index != 4) {
        *accum += table_entry;
    }
}

/* @func 0x0602781A DECOMPILED */
void FUN_0602781a(s32 slot, u32 src)
{
    Hdr16 local_hdr;
    u32 size;
    u32 orig_size;
    u32 cnt;
    u16 *p;
    u32 buf;
    s16 *len_slot;

    local_hdr = *(Hdr16 *)0x060A7D94;
    (void)local_hdr;

    size = G_0609C124 - 16;

    if (slot == 1) {
        FUN_06026dac(src, G_06069BB8, size);
        cnt = size >> 1;
        G_0609C218 = (u16)(cnt >> 8);
        p = (u16 *)G_06069BB8;
        while (cnt-- != 0) {
            *p++ &= 0x7FFF;
        }
    } else {
        orig_size = size;
        if (size > 512) {
            size = 512;
        }
        ((u16 *)0x060A16B8)[slot] = 1;
        len_slot = &((s16 *)0x060A16C2)[slot];
        *len_slot = (s16)size;
        buf = 0x0609C21A + ((u32)slot << 9);
        FUN_06026dac(src, buf, size);
        cnt = size >> 1;
        p = (u16 *)buf;
        while (cnt-- != 0) {
            *p++ &= 0x7FFF;
        }
        *len_slot = (s16)(*len_slot / 2);
        FUN_06026eca(src, *(u32 *)0x0609C120 + 16 + orig_size);
    }
}

/* @func 0x0602792A DECOMPILED */
void FUN_0602792a(u32 a)
{
    Hdr16 copy;
    u32 n;
    u16 *p;

    copy = *(Hdr16 *)0x060A7DA4;
    (void)copy;
    n = G_0609C124 - 16;
    FUN_06026dac(a, G_06069BB8 + ((u32)G_0609C218 << 9), n);
    p = (u16 *)(G_06069BB8 + ((u32)G_0609C218 << 9));
    n >>= 1;
    while (n-- != 0) {
        *p &= 0x7FFF;
        p++;
    }
}

/* @func 0x0602798A DECOMPILED */
void FUN_0602798a(s32 arg0)
{
    s16 slot;
    s16 offset;
    s16 *count_ptr;
    u8 *src;
    s16 *dst;
    s16 i;

    if (*(u8 *)(0x060A14E1UL + (s16)((s16)arg0 * 76)) == 0) {
        *(s16 *)0x0609CCB2 = 8;
    } else {
        *(s16 *)0x0609CCB2 = 16;
    }

    if (arg0 != 4) {
        slot = 0;
        offset = 0;
    } else {
        slot = 1;
        offset = *(s16 *)0x0609C218;
    }

    count_ptr = (s16 *)0x0609CCAE + slot;
    *count_ptr = 0;

    src = (u8 *)0x0609C138;
    dst = (s16 *)(0x0609CA1AUL + (s16)(slot * 330));

    for (i = 0; i < 33; i++) {
        dst[0] = (s16)(u16)*src++;
        dst[1] = (s16)(u16)*src++;
        dst[2] = (s16)(u16)*src++;
        dst[3] = (s16)(u16)*src++;
        dst[4] = (s16)((u16)*src++ + offset);

        if (dst[2] == 0) {
            break;
        }
        *count_ptr = (s16)(*count_ptr + 1);
        dst += 5;
    }
}

/* @func 0x06027A4E DECOMPILED */
void FUN_06027a4e(void)
{
    s16 i;
    S060A14E0 *work = (S060A14E0 *)0x060A14E0;

    for (i = 0; i < 4; i++) {
        s32 entry = ((s32 *)0x060A16F4)[i];
        if (entry != 0) {
            u8 *row_ptr = (u8 *)0x06068B0C + (s16)(G_060BFBCC * 52);
            u16 val = *(u16 *)(row_ptr + 6 + (i << 1));
            S060A14E0 *rec = &((S060A14E0 *)0x060A14E0)[i];

            if (rec->unk02 == 1) {
                u16 mask;
                u16 *dst;
                s32 cnt;
                s32 idx;

                if (rec->unk05 == 1) {
                    mask = (u16)((val << 4) & 0xF000);
                } else {
                    mask = (u16)((val << 8) & 0xF000);
                    work->unk0a |= (u16)(((s16)val >> 3) & 0xE0);
                }
                idx = *(s8 *)(0x06068B11u + (s16)(G_060BFBCC * 52));
                dst = (u16 *)(*(u32 *)(0x0606866C + (idx << 6) + (i << 4)) + 0x25E00000u);
                cnt = entry / 2;
                while (cnt-- != 0) {
                    *dst++ |= mask;
                }
            } else {
                u32 mask32 = ((u32)val << 12) & 0x007F0000u;
                s32 idx = *(s8 *)(row_ptr + 5);
                u32 *dst = (u32 *)(*(u32 *)(0x0606866C + (idx << 6) + (i << 4)) + 0x25E00000u);
                s32 cnt = entry / 4;
                while (cnt-- != 0) {
                    *dst++ |= mask32;
                }
            }
        }
        work++;
    }
}

/* @func 0x06027BA8 DECOMPILED */
void FUN_06027ba8(void)
{
    u16 (*dst)[4] = (u16 (*)[4])0x060A174E;
    S060A14E0 *src = (S060A14E0 *)0x060A14E0;
    s16 row;
    s16 k;

    for (row = 0; row < 64; row++) {
        for (k = 0; k < 4; k++) {
            dst[row][k] = src[k].unk0a;
        }
    }
}

/* @func 0x06027BF2 DECOMPILED */
void FUN_06027bf2(s16 index)
{
    S060A14E0 *src = (S060A14E0 *)0x060A14E0;
    s16 i;

    for (i = 0; i < 4; i++) {
        src[i].unk0a = ((u16 (*)[4])0x060A174E)[index][i];
        FUN_060ab330(((s16 *)0x0606865E)[i], &src[i]);
    }
}

/* @func 0x06027CCA DECOMPILED */
u32 FUN_06027cca(s16 plane, s16 x, s16 y)
{
    S060A14E0 *rec = &((S060A14E0 *)0x060A14E0)[plane];
    s32 cell_size;
    s32 shift;
    s32 mask;
    s32 local_x;
    s32 local_y;
    s32 tile_off;
    s32 idx;

    if (rec->unk02 == 1) {
        cell_size = 2;
    } else {
        cell_size = 4;
    }

    if (rec->unk01 != 0) {
        shift = 5;
        mask = 31;
    } else {
        shift = 6;
        mask = 63;
    }

    local_x = x & mask;
    local_y = y & mask;
    tile_off = FUN_060276bc(cell_size << 10, x >> shift, y >> shift);
    idx = *(s8 *)(0x06068B11u + (s16)(G_060BFBCC * 52));

    return tile_off + (((local_y * cell_size) << shift) + local_x * cell_size)
           + (*(u32 *)(0x0606866C + (idx << 6) + (plane << 4)) + 0x25E00000u);
}

/* @func 0x06027D86 DECOMPILED */
s32 FUN_06027d86(s16 a0, s16 a1)
{
    return *(s8 *)(0x06068B38u + (s16)(a0 * 52) + a1);
}

/* @func 0x06027DD8 DECOMPILED */
s32 FUN_06027dd8(void)
{
    return G_060A173C;
}
