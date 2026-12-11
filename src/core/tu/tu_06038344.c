/* Translation unit tu_06038344 (0x06038344..0x06038E94, 2896 bytes) */
#include "sh2.h"

typedef struct {
    u32 w[4];
} Struct16;

typedef struct {
    u32 x;
    u32 y;
} Vec2_32;

typedef struct {
    s16 a;
    s16 b;
} Entry4;

typedef struct {
    Entry4 entries[11];
} Struct44;

extern void FUN_060abe50(Struct16 arg);
extern void FUN_06007be6(u32 arg);
extern void FUN_060ac868(u32 arg);
extern void FUN_060acbcc(u16 a0, u16 a1, u32 a2);
extern void FUN_060aad90(void *p);
extern void FUN_060aadb4(void *p);
extern void FUN_060ab2e8(void *p);
extern void FUN_060ab330(u32 arg);
extern u32 FUN_0602a1ca(u32 a0, u32 a1);
extern u32 FUN_0602a14c(u32 a0, u32 a1);

extern void FUN_060294aa(void);
extern u32 FUN_060b1ba8(u32 a, u32 b);
extern void FUN_060ac318(s32 arg0);
extern void FUN_060ac348(u32 x, u32 y, s32 arg2);
extern void FUN_060abf2c(u32 tbl);
extern void FUN_060ac32c(void);

extern u32 FUN_0601dbae(u16 arg0);

/* @func 0x06038344 DECOMPILED */
void FUN_06038344(void)
{
    u16 reg_val;
    u8 *ch_a;
    u8 *ch_b;
    u8 *smi_base;
    u8 *smi_regs;

    FUN_060abe50(*(const Struct16 *)0x060A8FDC);
    FUN_06007be6(1);

    reg_val = *(u16 *)0x25F80000 & 0xFEFFU;
    *(u16 *)0x25F80000 = reg_val;
    *(u16 *)0x060C262C = reg_val;

    FUN_060ac868(0);
    FUN_060acbcc(0x010C, 0x0400, 0);
    FUN_060aad90((void *)0x060A14D0);

    *(u8 *)(0x060A14D0 + 8) = 1;
    *(u8 *)(0x060A14D0 + 9) = 1;
    FUN_060aadb4((void *)0x060A14D0);

    ch_a = (u8 *)0x060A14E0;
    FUN_060ab2e8(ch_a);
    ch_a[0] = 1;
    ch_a[1] = 0;
    ch_a[2] = 0;
    ch_a[8] = 1;
    ch_a[3] = 0;
    ch_a[5] = 1;
    ch_a[6] = 0;
    ch_a[7] = 0;
    *(u32 *)(ch_a + 12) = 0x25E00000;
    *(u32 *)(ch_a + 16) = 0x25E04000;
    *(u32 *)(ch_a + 20) = 0x25E08000;
    *(u32 *)(ch_a + 24) = 0x25E0C000;

    ch_b = (u8 *)0x060A152C;
    *(u16 *)(ch_b + 10) = 0;
    FUN_060ab330(4);
    FUN_060ab2e8(ch_b);
    ch_b[0] = 1;
    ch_b[1] = 0;
    ch_b[2] = 0;
    ch_b[8] = 1;
    ch_b[3] = 0;
    ch_b[5] = 1;
    ch_b[6] = 0;
    ch_b[7] = 0;
    *(u32 *)(ch_b + 12) = 0x25E10000;
    *(u32 *)(ch_b + 16) = 0x25E14000;
    *(u32 *)(ch_b + 20) = 0x25E18000;
    *(u32 *)(ch_b + 24) = 0x25E1C000;
    *(u16 *)(ch_b + 10) = 0;
    FUN_060ab330(8);

    smi_base = (u8 *)0x060C2654;
    *(u16 *)(smi_base + 8) = 0;
    *(u16 *)(smi_base + 10) = 0;
    *(u16 *)(smi_base + 12) = 0;
    *(u16 *)(smi_base + 14) = 0;
    *(u16 *)(smi_base + 16) = 0;
    *(u16 *)(smi_base + 18) = 0;

    *(u16 *)(0x060C262C + 34) = 0;
    *(u16 *)(0x060C262C + 36) = 0;
    *(u16 *)(0x060C262C + 38) = 0;

    smi_regs = (u8 *)0x060C269C;
    *(u32 *)(smi_regs + 0) = 0;
    *(u32 *)(smi_regs + 4) = 0;
    *(u32 *)(smi_regs + 8) = 0x00010000;
    *(u32 *)(smi_regs + 12) = 0x00010000;
    *(u32 *)(smi_regs + 16) = 0;
    *(u32 *)(smi_regs + 20) = 0;
    *(u32 *)(smi_regs + 24) = 0x00010000;
    *(u32 *)(smi_regs + 28) = 0x00010000;
    *(u16 *)(smi_regs + 32) = 0;
    *(u16 *)(smi_regs + 34) = 0;
    *(u16 *)(smi_regs + 36) = 0;
    *(u16 *)(smi_regs + 38) = 0;
    *(u16 *)(smi_regs + 40) = 0;
    *(u16 *)(smi_regs + 42) = 0;
    *(u32 *)(smi_regs + 44) = 0;
    *(u32 *)(smi_regs + 48) = 0;
    *(u32 *)(smi_regs + 52) = 0;
    *(u32 *)(smi_regs + 56) = 0;
    *(u32 *)(smi_regs + 60) = 0;

    FUN_0602a1ca(0, 0);
    FUN_0602a1ca(1, 0);
    FUN_0602a1ca(2, 0);
    FUN_0602a1ca(3, 0);
    FUN_0602a14c(0, 0);
    FUN_0602a14c(1, 0);
}

/* @func 0x06038910 DECOMPILED */
void FUN_06038910(void)
{
    const s32 *sin_tbl;
    u32 line;
    s16 i;
    s16 base_y;
    u16 phase;
    u16 ang;

    FUN_060294aa();

    *(Vec2_32 *)0x060A14AC = *(const Vec2_32 *)0x060A14B4;
    *(Vec2_32 *)0x060A14BC = *(const Vec2_32 *)0x060A14B4;

    *(u8 *)0x060A1954 = 0;
    *(u8 *)0x060A1950 = 1;
    *(u8 *)0x060A1951 = 0;
    *(u8 *)0x060A1952 = 1;

    sin_tbl = (const s32 *)0x06056AF0;
    line = 0x060A1950 + 16;

    for (i = 0; i < 224; i++) {
        base_y = (s16)((*(u32 *)0x060A14B0) >> 16);
        phase = *(u16 *)0x060A47A0;
        ang = (u16)(((((u32)(u16)(base_y + i)) << 4) + (((u32)phase) << 2)) * 182);
        *(s32 *)(line + 0) = sin_tbl[ang >> 6] << 1;
        *(u32 *)(line + 8) = FUN_060b1ba8(0x00010000, *(u32 *)0x060A4934);
        line += 12;
    }

    FUN_060ac318(4);
    FUN_060ac348(*(u32 *)0x060A14AC, *(u32 *)0x060A14B0, 0);
    FUN_060abf2c(0x060A1950);
    FUN_060ac32c();
    *(u16 *)0x060A47A0 += 1;
}

/* @func 0x06038A22 DECOMPILED */
void FUN_06038a22(void)
{
    u16 p1 = *(u16 *)0x060A13D2 & 0x7F;
    u16 p2 = *(u16 *)0x060A13D0 & 0x7F;
    u16 dir = 0;
    u16 state;
    s8 *cur = (s8 *)0x060A4930;

    if (p1 == 0) {
        *(u16 *)0x060A4CC4 = 0;
    } else if (p2 != 0) {
        *(u16 *)0x060A4CC4 += 1;
        if (*(u16 *)0x060A4CC4 >= 30) {
            *(u16 *)0x060A4CC4 = 24;
            p1 = p2;
        }
    }

    if (p1 & 0x40) {
        p2 = 8;
        *(u16 *)0x060A4932 = 8;
    } else {
        if ((p1 & 0x20) == 0) {
            p2 = 8;
        }
        *(u16 *)0x060A4932 = p2;
    }

    if (p1 & 0x10) {
        p1 = 1;
    } else {
        *cur = *(s8 *)0x060A4931;
        *(u16 *)0x060A4932 = p2;
    }

    if (p1 & 1) dir = 1;
    if (p1 & 2) dir = 2;
    if (p1 & 8) dir = 3;
    if (p1 & 4) dir = 4;

    *(s8 *)0x060A4CC6 = *cur;
    state = (u16)(u8)*cur;

    switch (dir) {
    case 1:
        switch (state) {
        case 1:
            if (FUN_0601dbae(0x1B59) == 1) *cur = 2;
            break;
        case 5:
            if (FUN_0601dbae(0x1B5B) == 1) *cur = 4;
            break;
        case 7:
            if (FUN_0601dbae(0x1B5D) == 1) *cur = 6;
            break;
        case 9:
            *cur = 10;
            break;
        case 10:
            if (FUN_0601dbae(0x1B61) == 1) *cur = 3;
            break;
        }
        break;
    case 2:
        switch (state) {
        case 1:
            if (FUN_0601dbae(0x1B5F) == 1) *cur = 9;
            break;
        case 2:
            if (FUN_0601dbae(0x1B59) == 1) *cur = 1;
            break;
        case 3:
            if (FUN_0601dbae(0x1B61) == 1) *cur = 10;
            break;
        case 4:
            if (FUN_0601dbae(0x1B5B) == 1) *cur = 5;
            break;
        case 6:
            if (FUN_0601dbae(0x1B5D) == 1) *cur = 7;
            break;
        case 10:
            *cur = 9;
            break;
        }
        break;
    case 3:
        switch (state) {
        case 1:
            if (FUN_0601dbae(0x1B58) == 1) *cur = 0;
            break;
        case 3:
            if (FUN_0601dbae(0x1BCE) == 1) *cur = 2;
            break;
        case 4:
            if (FUN_0601dbae(0x1BD0) == 1) *cur = 3;
            break;
        case 5:
            if (FUN_0601dbae(0x1B62) == 1) *cur = 10;
            break;
        case 6:
            if (FUN_0601dbae(0x1B5C) == 1) *cur = 5;
            break;
        case 7:
            if (FUN_0601dbae(0x1B5E) == 1) *cur = 8;
            break;
        case 8:
            if (FUN_0601dbae(0x1B64) == 1) *cur = 9;
            break;
        case 9:
            if (FUN_0601dbae(0x1B5F) == 1) *cur = 1;
            break;
        case 10:
            break;
        }
        break;
    case 4:
        switch (state) {
        case 0:
            if (FUN_0601dbae(0x1B58) == 1) *cur = 1;
            break;
        case 1:
            if (FUN_0601dbae(0x1B60) == 1) *cur = 10;
            break;
        case 2:
            if (FUN_0601dbae(0x1BCE) == 1) *cur = 3;
            break;
        case 3:
            if (FUN_0601dbae(0x1BD0) == 1) *cur = 4;
            break;
        case 5:
            if (FUN_0601dbae(0x1B5C) == 1) *cur = 6;
            break;
        case 8:
            if (FUN_0601dbae(0x1B5E) == 1) *cur = 7;
            break;
        case 9:
            if (FUN_0601dbae(0x1B64) == 1) *cur = 8;
            break;
        case 10:
            if (FUN_0601dbae(0x1B62) == 1) *cur = 5;
            break;
        }
        break;
    }

    if (*cur != *(s8 *)0x060A4CC6) {
        *(u16 *)0x060A4932 = 3;
        *(u16 *)0x060A492C = 1;
    }
}

/* @func 0x06038E1C DECOMPILED */
void FUN_06038e1c(void)
{
    union {
        u32 w[11];
        s16 h[22];
    } buf;
    const u32 *src = (const u32 *)0x060A8FEC;
    s8 idx;

    buf.w[0] = src[0];
    buf.w[1] = src[1];
    buf.w[2] = src[2];
    buf.w[3] = src[3];
    buf.w[4] = src[4];
    buf.w[5] = src[5];
    buf.w[6] = src[6];
    buf.w[7] = src[7];
    buf.w[8] = src[8];
    buf.w[9] = src[9];
    buf.w[10] = src[10];

    idx = *(s8 *)0x060A4930;
    *(s16 *)0x060A47DA = buf.h[idx * 2];
    *(s16 *)0x060A47DC = buf.h[*(s8 *)0x060A4930 * 2 + 1];
}
