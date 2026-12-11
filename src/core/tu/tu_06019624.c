/* Translation unit tu_06019624 (0x06019624..0x06019ADC, 1208 bytes) */
#include "sh2.h"

#define G_0609AAA4 (*(u32 *)0x0609AAA4)
#define G_060A481C (*(u32 *)0x060A481C)
#define G_060A1458 (*(u32 *)0x060A1458)
#define G_060A4840 (*(u32 *)0x060A4840)

#define CALL_06007BA2 ((u32 *(*)(u32))0x06007BA2)
#define CALL_0602BA1E ((u32 (*)(u32, u32, u32))0x0602BA1E)
#define CALL_0600B07C ((u32 (*)(u32, u32, u32, u32, u32))0x0600B07C)

/* @func 0x06019624 DECOMPILED */
void FUN_06019624(u32 source_index)
{
    u16 *src;
    u16 *dst;
    s32 i;

    src = *(u16 **)(0x0609AAA4 + (s8)(source_index * 36));
    dst = (u16 *)CALL_06007BA2((u32)((s8 *)0x0605A6E6)[(s8)(source_index * 6)] << 4);

    for (i = 16; i != 0; i -= 4) {
        u16 c, r, g, b, r_out, g_out, b_out;

        c = *src++;
        r = c & 0x1F;
        g = (c >> 5) & 0x1F;
        b = (c >> 10) & 0x1F;
        r_out = (r >> 1) + (r >> 2) + (r >> 3);
        g_out = (g >> 1) + (g >> 2) + (g >> 3);
        b_out = (b >> 1) + (b >> 2) + (b >> 3);
        *dst++ = (u16)(((u16)b_out << 10) | ((u16)g_out << 5) | r_out);

        c = *src++;
        r = c & 0x1F;
        g = (c >> 5) & 0x1F;
        b = (c >> 10) & 0x1F;
        r_out = (r >> 1) + (r >> 2) + (r >> 3);
        g_out = (g >> 1) + (g >> 2) + (g >> 3);
        b_out = (b >> 1) + (b >> 2) + (b >> 3);
        *dst++ = (u16)(((u16)b_out << 10) | ((u16)g_out << 5) | r_out);

        c = *src++;
        r = c & 0x1F;
        g = (c >> 5) & 0x1F;
        b = (c >> 10) & 0x1F;
        r_out = (r >> 1) + (r >> 2) + (r >> 3);
        g_out = (g >> 1) + (g >> 2) + (g >> 3);
        b_out = (b >> 1) + (b >> 2) + (b >> 3);
        *dst++ = (u16)(((u16)b_out << 10) | ((u16)g_out << 5) | r_out);

        c = *src++;
        r = c & 0x1F;
        g = (c >> 5) & 0x1F;
        b = (c >> 10) & 0x1F;
        r_out = (r >> 1) + (r >> 2) + (r >> 3);
        g_out = (g >> 1) + (g >> 2) + (g >> 3);
        b_out = (b >> 1) + (b >> 2) + (b >> 3);
        *dst++ = (u16)(((u16)b_out << 10) | ((u16)g_out << 5) | r_out);
    }
}

/* @func 0x060198D4 DECOMPILED */
void FUN_060198d4(void)
{
    s32 *region_a_base;
    s32 *region_b_base;
    u8 *device_table;
    s32 a_start;
    s32 b_end;
    s32 a_diff;
    s32 b_diff;
    s32 out_a;
    s32 out_b;
    s32 clamped_a;
    s32 clamped_b;
    s32 screen_val;
    s32 tmp;
    s8 is_valid;
    s32 abs_val;

    region_a_base = (s32 *)G_060A481C;
    region_b_base = (s32 *)G_060A1458;
    device_table = (u8 *)G_060A4840;

    is_valid = ((s8 *)device_table)[1];
    if (is_valid != 0) {
        a_start = *(s32 *)(device_table + 4);
        b_end = *(s32 *)(device_table + 8);
    } else {
        a_start = region_a_base[7];
        b_end = region_a_base[8];
    }

    a_diff = a_start - region_b_base[0];
    out_a = 0;
    clamped_a = (s32)0xFF600000 + a_diff;

    if (is_valid != 0) {
        if (clamped_a >= 0) {
            tmp = clamped_a;
        } else {
            tmp = (s32)0x00A00000 - a_diff;
        }
        if (tmp <= *(s32 *)(device_table + 12) || *(s32 *)(device_table + 12) == 0) {
            device_table[2] = 1;
        }
    }

    screen_val = (s16)((u32)((s32)0x00008000 + a_diff) >> 16);
    if (screen_val != 160) {
        out_a = clamped_a;
    }
    if (((s8 *)device_table)[1] != 0 && out_a == 0) {
        device_table[2] = 1;
    }

    out_b = 0;
    b_diff = b_end - region_b_base[1];
    clamped_b = (s32)0xFF880000 + b_diff;

    if (((s8 *)device_table)[1] != 0) {
        if (clamped_b >= 0) {
            tmp = clamped_b;
        } else {
            tmp = (s32)0x00780000 - b_diff;
        }
        if (tmp <= *(s32 *)(device_table + 16) || *(s32 *)(device_table + 16) == 0) {
            device_table[3] = 1;
        }
    }

    screen_val = (s16)((u32)((s32)0x00008000 + b_diff) >> 16);
    if (screen_val != 120) {
        out_b = clamped_b;
    }
    if (((s8 *)device_table)[1] != 0 && out_b == 0) {
        device_table[3] = 1;
    }

    if (((s8 *)device_table)[0] == 0) {
        region_b_base[2] = out_a;
        region_b_base[3] = out_b;
    } else {
        abs_val = (out_a >= 0) ? out_a : -out_a;
        if (abs_val < *(s32 *)(device_table + 12)) {
            s32 val = (out_a > 0) ? *(s32 *)(device_table + 12) : -(*(s32 *)(device_table + 12));
            s32 sum;
            region_b_base[2] = val;
            sum = region_b_base[0] + val;
            if (sum <= region_b_base[4] || sum >= region_b_base[6]) {
                device_table[2] = 1;
            }
        } else {
            region_b_base[2] = out_a;
        }

        abs_val = (out_b >= 0) ? out_b : -out_b;
        if (abs_val < *(s32 *)(device_table + 16)) {
            s32 val = (out_b > 0) ? *(s32 *)(device_table + 16) : -(*(s32 *)(device_table + 16));
            s32 sum;
            region_b_base[3] = val;
            sum = region_b_base[1] + val;
            if (sum <= region_b_base[5] || sum >= region_b_base[7]) {
                device_table[3] = 1;
            }
        } else {
            region_b_base[3] = out_b;
        }
    }
}

/* @func 0x06019A5A DECOMPILED */
s32 FUN_06019a5a(void)
{
    u32 rec = G_060A481C;
    u32 r = CALL_0602BA1E(*(u32 *)(rec + 0x1C),
                         *(u32 *)(rec + 0x20),
                         (s32)*(s8 *)(rec + 0x60));

    if ((r & 0x00010000u) == 0)
        return -1;
    return (s32)((r >> 16) >> 8) & 0x0F;
}

/* @func 0x06019A8C DECOMPILED */
u32 FUN_06019a8c(void)
{
    return CALL_0600B07C((u32)((*(u8 **)0x060A481C) + 0x14), 1, 0, 0, 0x0605A6F6);
}

/* @func 0x06019AAA DECOMPILED */
u32 FUN_06019aaa(void)
{
    return CALL_0600B07C((u32)((*(u8 **)0x060A481C) + 0x14), 1, 0, 0, 0);
}
