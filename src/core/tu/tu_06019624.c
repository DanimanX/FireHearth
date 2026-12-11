/* Translation unit tu_06019624 (0x06019624..0x06019ADC, 1208 bytes) */
#include "sh2.h"

extern void FUN_06007ba2(void);
extern void FUN_0602ba1e(void);
extern void FUN_0600b07c(void);

#define G_0609AAA4 (*(u32 *)0x0609AAA4)
#define G_060A481C (*(u32 *)0x060A481C)
#define G_060A1458 (*(u32 *)0x060A1458)
#define G_060A4840 (*(u32 *)0x060A4840)

#define CALL_06007BA2 ((u32 *(*)(u32))(void *)FUN_06007ba2)
#define CALL_0602BA1E ((u32 (*)(u32, u32, u32))(void *)FUN_0602ba1e)
#define CALL_0600B07C ((u32 (*)(u32, u32, u32, u32, u32))(void *)FUN_0600b07c)

/* @func 0x06019624 DECOMPILED */
void FUN_06019624(u32 source_index)
{
    u16 *src;
    u16 *dst;
    s32 i;

    src = *(u16 **)(0x0609AAA4 + (s8)(source_index * 36));
    dst = (u16 *)CALL_06007BA2((u32)((s8 *)0x0605A6E6)[(s8)(source_index * 6)] << 4);

    for (i = 16; i != 0; i -= 4) {
        u16 c, r, g, b;
        u16 r1, g1, b1, r2, g2, b2, r3, g3, b3;
        u16 r_out, g_out, b_out;

        c = *src++;
        r = c & 0x1F;
        g = (c >> 5) & 0x1F;
        b = (c >> 10) & 0x1F;
        r1 = r >> 1; g1 = g >> 1; b1 = b >> 1;
        r2 = r >> 2; g2 = g >> 2; b2 = b >> 2;
        r3 = r >> 3; g3 = g >> 3; b3 = b >> 3;
        r_out = r1 + r2 + r3;
        g_out = g1 + g2 + g3;
        b_out = b1 + b2 + b3;
        *dst++ = (u16)(((u16)b_out << 10) | ((u16)g_out << 5) | r_out);

        c = *src++;
        r = c & 0x1F;
        g = (c >> 5) & 0x1F;
        b = (c >> 10) & 0x1F;
        r1 = r >> 1; g1 = g >> 1; b1 = b >> 1;
        r2 = r >> 2; g2 = g >> 2; b2 = b >> 2;
        r3 = r >> 3; g3 = g >> 3; b3 = b >> 3;
        r_out = r1 + r2 + r3;
        g_out = g1 + g2 + g3;
        b_out = b1 + b2 + b3;
        *dst++ = (u16)(((u16)b_out << 10) | ((u16)g_out << 5) | r_out);

        c = *src++;
        r = c & 0x1F;
        g = (c >> 5) & 0x1F;
        b = (c >> 10) & 0x1F;
        r1 = r >> 1; g1 = g >> 1; b1 = b >> 1;
        r2 = r >> 2; g2 = g >> 2; b2 = b >> 2;
        r3 = r >> 3; g3 = g >> 3; b3 = b >> 3;
        r_out = r1 + r2 + r3;
        g_out = g1 + g2 + g3;
        b_out = b1 + b2 + b3;
        *dst++ = (u16)(((u16)b_out << 10) | ((u16)g_out << 5) | r_out);

        c = *src++;
        r = c & 0x1F;
        g = (c >> 5) & 0x1F;
        b = (c >> 10) & 0x1F;
        r1 = r >> 1; g1 = g >> 1; b1 = b >> 1;
        r2 = r >> 2; g2 = g >> 2; b2 = b >> 2;
        r3 = r >> 3; g3 = g >> 3; b3 = b >> 3;
        r_out = r1 + r2 + r3;
        g_out = g1 + g2 + g3;
        b_out = b1 + b2 + b3;
        *dst++ = (u16)(((u16)b_out << 10) | ((u16)g_out << 5) | r_out);
    }
}

typedef struct {
    s32 f00;
    s32 f04;
    s32 f08;
    s32 f0c;
    s32 f10;
    s32 f14;
    s32 f18;
    s32 f1c;
    s32 f20;
} RegionA_060198d4;

typedef struct {
    s32 f00;
    s32 f04;
    s32 f08;
    s32 f0c;
    s32 f10;
    s32 f14;
    s32 f18;
    s32 f1c;
} RegionB_060198d4;

typedef struct {
    s8  f00;
    s8  f01;
    u8  f02;
    u8  f03;
    s32 f04;
    s32 f08;
    s32 f0c;
    s32 f10;
} DevTable_060198d4;

/* @func 0x060198D4 DECOMPILED */
void FUN_060198d4(void)
{
    RegionA_060198d4 *region_a_base;
    RegionB_060198d4 *region_b_base;
    DevTable_060198d4 *device_table;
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

    region_a_base = (RegionA_060198d4 *)G_060A481C;
    region_b_base = (RegionB_060198d4 *)0x060A1458;
    device_table = (DevTable_060198d4 *)0x060A4840;

    is_valid = device_table->f01;
    if (is_valid != 0) {
        a_start = device_table->f04;
        b_end = device_table->f08;
    } else {
        a_start = region_a_base->f1c;
        b_end = region_a_base->f20;
    }

    a_diff = a_start - region_b_base->f00;
    clamped_a = (s32)0xFF600000 + a_diff;
    out_a = 0;

    if (device_table->f01 != 0) {
        if (clamped_a >= 0) {
            tmp = clamped_a;
        } else {
            tmp = (s32)0x00A00000 - a_diff;
        }
        if (tmp <= device_table->f0c || device_table->f0c == 0) {
            device_table->f02 = 1;
        }
    }

    screen_val = (s16)((u32)((s32)0x00008000 + a_diff) >> 16);
    if (screen_val > 160) {
        out_a = clamped_a;
    }
    if (screen_val < 160) {
        out_a = clamped_a;
    }
    if (device_table->f01 != 0 && out_a == 0) {
        device_table->f02 = 1;
    }

    out_b = 0;
    b_diff = b_end - region_b_base->f04;
    clamped_b = (s32)0xFF880000 + b_diff;

    if (device_table->f01 != 0) {
        if (clamped_b >= 0) {
            tmp = clamped_b;
        } else {
            tmp = (s32)0x00780000 - b_diff;
        }
        if (tmp <= device_table->f10 || device_table->f10 == 0) {
            device_table->f03 = 1;
        }
    }

    screen_val = (s16)((u32)((s32)0x00008000 + b_diff) >> 16);
    if (screen_val > 120) {
        out_b = clamped_b;
    }
    if (screen_val < 120) {
        out_b = clamped_b;
    }
    if (device_table->f01 != 0 && out_b == 0) {
        device_table->f03 = 1;
    }

    if (device_table->f00 == 0) {
        region_b_base->f08 = out_a;
        region_b_base->f0c = out_b;
    } else {
        abs_val = (out_a >= 0) ? out_a : -out_a;
        if (abs_val > device_table->f0c) {
            s32 val;
            s32 sum;
            if (out_a > 0) {
                val = device_table->f0c;
            } else {
                val = -device_table->f0c;
            }
            region_b_base->f08 = val;
            sum = region_b_base->f00 + val;
            if (sum <= region_b_base->f10 || sum >= region_b_base->f18) {
                device_table->f02 = 1;
            }
        } else {
            region_b_base->f08 = out_a;
        }

        abs_val = (out_b >= 0) ? out_b : -out_b;
        if (abs_val > device_table->f10) {
            s32 val;
            s32 sum;
            if (out_b > 0) {
                val = device_table->f10;
            } else {
                val = -device_table->f10;
            }
            region_b_base->f0c = val;
            sum = region_b_base->f04 + val;
            if (sum <= region_b_base->f14 || sum >= region_b_base->f1c) {
                device_table->f03 = 1;
            }
        } else {
            region_b_base->f0c = out_b;
        }
    }
}

typedef struct {
    u8  pad0[0x14];
    u8  f14[8];
    u32 f1c;
    u32 f20;
    u8  pad1[0x3C];
    s8  f60;
} Actor_06019a5a;

/* @func 0x06019A5A DECOMPILED */
s32 FUN_06019a5a(void)
{
    Actor_06019a5a *rec = *(Actor_06019a5a **)0x060A481C;
    u32 r = CALL_0602BA1E(rec->f1c, rec->f20, (s32)rec->f60);

    if (r & 0x00010000u)
        return (s32)(r >> 24) & 0x0F;
    return -1;
}

/* @func 0x06019A8C DECOMPILED */
void FUN_06019a8c(void)
{
    ((void (*)(void *, s32, s32, s32, void *))(void *)FUN_0600b07c)(
        (*(Actor_06019a5a **)0x060A481C)->f14, 1, 0, 0, (void *)0x0605A6F6);
}

/* @func 0x06019AAA DECOMPILED */
void FUN_06019aaa(void)
{
    ((void (*)(void *, s32, s32, s32, void *))(void *)FUN_0600b07c)(
        (*(Actor_06019a5a **)0x060A481C)->f14, 1, 0, 0, (void *)0);
}
