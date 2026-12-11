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
#define G_0609C124 (*(volatile u32 *)0x0609C124)
#define G_0609C218 (*(volatile u16 *)0x0609C218)
#define G_06069BB8 (*(volatile u32 *)0x06069BB8)
#define G_060A14E0 (*(u32 *)0x060A14E0)
#define G_060BFBCC (*(u16 *)0x060BFBCC)
#define G_0606866C (*(u32 *)0x0606866C)
#define G_06068B11 (*(u8  *)0x06068B11)
#define G_25E00000 (*(u32 *)0x25E00000)
#define G_060A173C (*(s16 *)0x060A173C)

extern void FUN_06026dac(u32 a, u32 b, u32 c, u32 d, u32 e);
extern void FUN_06026eca(u32 src, u32 offset);
extern u32 FUN_06027150(u32 a, u32 b, u32 c, u32 d, u32 e);
extern void FUN_060ab330(s16 value, void *record);
extern u32 FUN_06055e70(u32, u32, u32);
extern u32 FUN_060276bc(u32);

/* @func 0x06027754 DECOMPILED */
void FUN_06027754(u32 index, u32 arg4, u32 arg5, u32 arg6, u32 arg7, u32 arg8)
{
    u32 base_a14e5 = (u32)&G_060A14E5;
    u32 base_9c204 = (u32)&G_0609C204;
    u32 base_a16f0 = (u32)&G_060A16F0;
    u32 base_a16e8 = (u32)&G_060A16E8;
    u32 base_a16e4 = (u32)&G_060A16E4;
    u32 base_9bf5c = (u32)&G_0609BF5C;
    u32 base_a14ea = (u32)&G_060A14EA;
    u32 scaled_index;
    u32 table_base;
    u32 table_entry;
    u32 flag_value;
    s16 sentinel;
    u32 result;
    u32 output_value;
    u32 output_ptr;
    u32 output_index;

    scaled_index = index * 76;
    table_base = base_9c204 + (scaled_index << 2);
    table_entry = *(u32 *)(base_a14e5 + scaled_index) - 16;

    flag_value = *(u8 *)(base_a14e5 + (s16)(scaled_index & 0xFFFF));

    if (flag_value == 1) {
        output_value = *(u32 *)base_a16e8 + *(u32 *)base_a16f0;
        output_ptr = output_value;
        *(u32 *)table_base = output_value;
        output_value += 0x25E00000u;
    } else {
        sentinel = G_060A47A8;
        if (sentinel == -1) {
            *(u32 *)table_base = (u32)(s16)sentinel;
        } else {
            *(u32 *)table_base = *(u32 *)base_a16e4 + *(u32 *)base_a16e4;
        }
        output_ptr = table_entry;
        output_value = *(u32 *)(base_9c204 + (scaled_index << 2)) + 0x25E00000u;
    }
    (void)output_value;

    FUN_06026dac(arg4, arg5, output_ptr, arg7, arg8);

    output_index = base_9c204 + (scaled_index << 2);
    result = FUN_06027150(0, *(u32 *)output_index, *(u32 *)(base_9bf5c + (scaled_index << 2)), arg6, arg7);

    if ((scaled_index & 0xFFFF) == 4) {
        *(u16 *)base_a14ea = (u16)(result | *(u16 *)base_a14ea);
    } else {
        *(u32 *)base_a16f0 = *(u32 *)base_a16f0 + table_entry;
    }
}

/* @func 0x0602781A DECOMPILED */
void FUN_0602781a(s32 slot, u32 src)
{
    u32 local_hdr[4];
    u32 *hdr_src;
    u32 size;
    u32 orig_size;
    u32 cnt;
    u16 *p;
    u32 buf;
    s16 *len_slot;

    hdr_src = (u32 *)0x060A7D94;
    local_hdr[0] = hdr_src[0];
    local_hdr[1] = hdr_src[1];
    local_hdr[2] = hdr_src[2];
    local_hdr[3] = hdr_src[3];
    (void)local_hdr;

    size = *(u32 *)0x0609C124 - 16;

    if (slot == 1) {
        buf = *(u32 *)0x06069BB8;
        FUN_06026dac(src, buf, size, 0, 0);
        cnt = size >> 1;
        *(u16 *)0x0609C218 = (u16)(cnt >> 8);
        p = (u16 *)(*(u32 *)0x06069BB8);
        while (cnt != 0) {
            *p &= 0x7FFF;
            p++;
            cnt--;
        }
    } else {
        orig_size = size;
        if (size > 512) {
            size = 512;
        }
        *(u16 *)(0x060A16B8 + ((u32)slot << 1)) = 1;
        len_slot = (s16 *)(0x060A16C2 + ((u32)slot << 1));
        *len_slot = (s16)size;
        buf = 0x0609C21A + ((u32)slot << 9);
        FUN_06026dac(src, buf, size, 0, 0);
        cnt = size >> 1;
        p = (u16 *)buf;
        while (cnt != 0) {
            *p &= 0x7FFF;
            p++;
            cnt--;
        }
        *len_slot = (s16)(*len_slot / 2);
        FUN_06026eca(src, *(u32 *)0x0609C120 + 16 + orig_size);
    }
}

/* @func 0x0602792A DECOMPILED */
void FUN_0602792a(u32 a)
{
    volatile u32 copy[4];
    u32 n;
    u16 *p;

    copy[0] = *(volatile u32 *)(0x060A7DA4u + 0);
    copy[1] = *(volatile u32 *)(0x060A7DA4u + 4);
    copy[2] = *(volatile u32 *)(0x060A7DA4u + 8);
    copy[3] = *(volatile u32 *)(0x060A7DA4u + 12);
    (void)copy;
    n = G_0609C124 - 16;
    FUN_06026dac(a, G_06069BB8 + ((u32)G_0609C218 << 10), n, 0, 0);
    p = (u16 *)(G_06069BB8 + ((u32)G_0609C218 << 10));
    n >>= 1;
    for (; n != 0; n--) {
        *p &= 0x7FFF;
        p++;
    }
}

/* @func 0x0602798A DECOMPILED */
void FUN_0602798a(s16 arg0)
{
    s16 slot;
    s16 offset;
    volatile s16 *count_ptr;
    u8 *src;
    volatile s16 *dst;
    s16 i;

    if (*(volatile s8 *)(0x060A14E1UL + (s16)(arg0 * 76)) == 0) {
        *(volatile s16 *)0x0609CCB2 = 8;
    } else {
        *(volatile s16 *)0x0609CCB2 = 16;
    }

    if (arg0 == 4) {
        slot = 1;
        offset = *(volatile s16 *)0x0609C218;
    } else {
        slot = 0;
        offset = 0;
    }

    count_ptr = (volatile s16 *)0x0609CCAE + slot;
    *count_ptr = 0;

    src = (u8 *)0x0609C138;
    dst = (volatile s16 *)(0x0609CA1AUL + (s16)(slot * 330));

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
    u8 *work = (u8 *)0x060A14E0;

    for (i = 0; i < 4; i++) {
        s32 entry = *(s32 *)(0x060A16F4 + ((s16)i << 2));
        if (entry != 0) {
            s16 row_off = (s16)(*(s16 *)0x060BFBCC * 52);
            u16 val = *(u16 *)(0x06068B0C + row_off + 6 + ((s16)i << 1));
            u8 *rec = (u8 *)(0x060A14E0 + (s16)(i * 76));

            if (*(u8 *)(rec + 2) == 1) {
                u16 mask;
                u16 *dst;
                s32 cnt;
                s32 idx;

                if (*(u8 *)(rec + 5) == 1) {
                    mask = (u16)((val << 4) & 0xF000);
                } else {
                    mask = (u16)((val << 8) & 0xF000);
                    *(u16 *)(work + 10) |= (u16)(((s16)val >> 3) & 0xE0);
                }
                idx = *(s8 *)(0x06068B11 + (s16)(*(s16 *)0x060BFBCC * 52));
                dst = (u16 *)(*(u32 *)(0x0606866C + (idx << 6) + (i << 2)) + 0x25E00000u);
                cnt = entry / 2;
                while (cnt != 0) {
                    *dst++ |= mask;
                    cnt--;
                }
            } else {
                u32 mask32 = ((u32)val << 12) & 0x007F0000u;
                s32 idx = *(s8 *)(rec + 5);
                u32 *dst = (u32 *)(*(u32 *)(0x0606866C + (idx << 6) + (i << 8)) + 0x25E00000u);
                s32 cnt = entry / 4;
                while (cnt != 0) {
                    *dst++ |= mask32;
                    cnt--;
                }
            }
        }
        work += 76;
    }
}

/* @func 0x06027BA8 DECOMPILED */
void FUN_06027ba8(void)
{
    u8 *dst = (u8 *)0x060A174E;
    u8 *src = (u8 *)0x060A14E0;
    s32 row;

    for (row = 0; row < 64; row++) {
        u8 *s = src;
        s16 *d = (s16 *)dst;
        s32 k = 0;

        do {
            k += 2;
            d[0] = *(volatile u16 *)(s + 10);
            s += 76;
            d[1] = *(volatile u16 *)(s + 10);
            s += 76;
            d += 2;
        } while (k < 4);

        dst += 8;
    }
}

/* @func 0x06027BF2 DECOMPILED */
void FUN_06027bf2(s16 index)
{
    s16 i;

    for (i = 0; i < 4; i++) {
        u8 *record = (u8 *)(0x060A14E0 + 76 * i);

        *(volatile u16 *)(record + 10) = ((const volatile u16 *)0x060A174E)[4 * index + i];
        FUN_060ab330((s16)((const volatile u16 *)0x0606865E)[i], record);
    }
}

/* @func 0x06027CCA DECOMPILED */
u32 FUN_06027cca(u32 param4, u32 param5, u32 param6)
{
    u32 base_table;
    u32 record_offset;
    u32 record_byte;
    u32 flag_a;
    u32 mask;
    u32 count;
    u32 masked_param5;
    u32 masked_param6;
    u32 result_a;
    u32 result_b;
    u32 scaled_flag;
    u32 product;
    u32 low_product;
    u32 high_product;
    u32 counter;
    u32 table_base;
    u32 index;
    u32 entry_offset;
    u32 entry_value;
    u32 final_result;

    base_table = G_060A14E0;
    record_offset = (u32)(s16)param4 * 76;
    record_byte = base_table + record_offset;

    if (*(u8 *)(record_byte + 2) == 1) {
        flag_a = 4;
    } else {
        flag_a = 2;
    }

    if (*(u8 *)(record_byte + 1) != 0) {
        count = 5;
        mask = 31;
    } else {
        count = 6;
        mask = 63;
    }

    masked_param5 = param5 & mask;
    masked_param6 = param6 & mask;

    result_a = FUN_06055e70(masked_param6, count, masked_param5);
    result_b = FUN_06055e70(masked_param5, count, masked_param6);

    scaled_flag = flag_a << 10;
    FUN_060276bc(scaled_flag);

    product = result_b * flag_a;
    low_product = product;
    high_product = (u32)(((u32)(s32)product) >> 16);

    product = result_a * flag_a;
    low_product += product;
    high_product += (u32)(((u32)(s32)product) >> 16);

    counter = G_060BFBCC;
    counter = counter * 52;
    counter = (u32)(((u32)(s32)counter) >> 16);
    (void)counter;

    table_base = G_0606866C;
    index = (u32)(s16)param4;
    entry_offset = (u32)G_06068B11 << 12;
    entry_offset += index << 8;
    entry_offset += table_base;

    entry_value = *(u32 *)entry_offset;
    entry_value += G_25E00000;

    final_result = high_product;
    final_result += low_product;
    final_result += entry_value;

    return final_result;
}

/* @func 0x06027D86 DECOMPILED */
u32 FUN_06027d86(s32 a0, s32 a1)
{
    s32 off = (s32)(s16)((s16)a0 * 52) + (s32)(s16)a1;

    return *(volatile u8 *)(0x06068B38u + (u32)off);
}

/* @func 0x06027DD8 DECOMPILED */
s32 FUN_06027dd8(void)
{
    return G_060A173C;
}
