/* Translation unit tu_06015c60 (0x06015C60..0x0601605C, 1020 bytes) */
#include "sh2.h"

extern s32 FUN_060416be(void);
extern s16 FUN_06027f50(s16);

#define G_0609AB00 (*(u8  *)0x0609AB00)
#define G_060A4928 (*(u32 *)0x060A4928)
#define G_0609AB03 (*(u8  *)0x0609AB03)
#define G_0609AB07 (*(u8  *)0x0609AB07)
#define G_060A4856 (*(u8  *)0x060A4856)
#define G_060A4818 (*(u16 *)0x060A4818)
#define G_060BFBBC (*(u16 *)0x060BFBBC)
#define G_060BFBCC (*(s16 *)0x060BFBCC)
#define G_060A4816 (*(u16 *)0x060A4816)

/* @func 0x06015C60 DECOMPILED */
void FUN_06015c60(u32 obj)
{
    s32 state;
    u32 *base;
    u32 v24;
    u32 v0;
    u32 v8;
    u32 v12;
    u32 v20;
    u8 f24;
    u8 l24;
    u8 f0;
    u8 l0;
    u8 f8;
    u8 l8;
    u8 f12;
    u8 l12;
    u8 f20;
    u8 l20;
    s32 idx;
    s32 off;
    u32 *dst;

    state = *(s8 *)(obj + 12);
    if (state == 14 || state == 10) {
        return;
    }
    if (*(s8 *)0x0609AB05 == 1) {
        return;
    }

    base = (u32 *)0x0609AB14;
    v24 = base[6];
    f24 = (u8)((v24 >> 20) & 3);
    l24 = (u8)(v24 & 127);

    v0 = base[0];
    f0 = (u8)((v0 >> 20) & 3);
    l0 = (u8)(v0 & 127);

    v8 = base[2];
    f8 = (u8)((v8 >> 20) & 3);
    l8 = (u8)(v8 & 127);

    v12 = base[3];
    f12 = (u8)((v12 >> 20) & 3);
    l12 = (u8)(v12 & 127);

    v20 = base[5];
    f20 = (u8)((v20 >> 20) & 3);
    l20 = (u8)(v20 & 127);

    if (f24 != 0 || l24 == 127) {
        return;
    }
    if (f0 != 0 || l0 == 127) {
        return;
    }
    if (f8 != 0 || l8 == 127) {
        return;
    }
    if (f12 != 0 || l12 == 127) {
        return;
    }
    if (f20 != 0 || l20 == 127) {
        return;
    }

    dst = (u32 *)0x060A486C;
    idx = *(s8 *)(obj + 251);
    off = (s8)((idx * 5) * 2);
    if ((*(s8 *)(0x060BFC4F + (s32)off) & 1) == 0) {
        if (l0 == 8 || l0 == 8 || l8 == 8 || l12 == 8 || l20 == 8) {
            return;
        }
        dst[0] = *(u32 *)(obj + 28);
        dst[1] = *(u32 *)(obj + 32);
        dst[2] = *(u32 *)(obj + 36);
        dst[3] = *(u32 *)(obj + 40);
        dst[4] = *(u32 *)(obj + 44);
        dst[5] = *(u32 *)(obj + 48);
        *((s8 *)dst + 24) = *(s8 *)(obj + 25);
    } else {
        dst[0] = *(u32 *)(obj + 28);
        dst[1] = *(u32 *)(obj + 32);
        dst[2] = *(u32 *)(obj + 36);
        dst[3] = *(u32 *)(obj + 40);
        dst[4] = *(u32 *)(obj + 44);
        dst[5] = *(u32 *)(obj + 48);
        *((s8 *)dst + 24) = *(s8 *)(obj + 25);
    }
}

/* @func 0x06015DCE DECOMPILED */
s32 FUN_06015dce(s32 unused, s8 first_selector, s8 second_selector)
{
    s32 first_ext;
    s32 result;
    s16 out_first;
    s16 out_second;

    (void)unused;
    out_first = 0;
    out_second = 0;
    first_ext = first_selector;

    /* First switch on first_selector to determine out_first / out_second */
    switch (first_ext) {
    case 0:
        if (second_selector == 6 || second_selector == 2 || second_selector == 7) {
            out_first = 1;
        } else {
            out_second = 1;
        }
        break;
    case 6:
        if (second_selector == 2 || second_selector == 7 || second_selector == 1) {
            out_first = 1;
        } else {
            out_second = 1;
        }
        break;
    case 2:
        if (second_selector == 7 || second_selector == 1 || second_selector == 5) {
            out_first = 1;
        } else {
            out_second = 1;
        }
        break;
    case 7:
        if (second_selector == 1 || second_selector == 5 || second_selector == 3) {
            out_first = 1;
        } else {
            out_second = 1;
        }
        break;
    case 1:
        if (second_selector == 5 || second_selector == 3 || second_selector == 4) {
            out_first = 1;
        } else {
            out_second = 1;
        }
        break;
    case 5:
        if (second_selector == 3 || second_selector == 4 || second_selector == 0) {
            out_first = 1;
        } else {
            out_second = 1;
        }
        break;
    case 3:
        if (second_selector == 4 || second_selector == 0 || second_selector == 6) {
            out_first = 1;
        } else {
            out_second = 1;
        }
        break;
    case 4:
        if (second_selector == 0 || second_selector == 6 || second_selector == 2) {
            out_first = 1;
        } else {
            out_second = 1;
        }
        break;
    default:
        break;
    }

    if (out_first == 0 && out_second == 0) {
        out_first = 1;
    }

    /* Second switch on first_selector to determine result */
    if (out_first != 0) {
        switch (first_ext) {
        case 0:
            result = 6;
            break;
        case 6:
            result = 2;
            break;
        case 2:
            result = 7;
            break;
        case 7:
            result = 1;
            break;
        case 1:
            result = 5;
            break;
        case 5:
            result = 3;
            break;
        case 3:
            result = 4;
            break;
        case 4:
            result = 0;
            break;
        default:
            result = 6;
            break;
        }
    }

    /* Third switch on first_selector to determine final result */
    if (out_second != 0) {
        switch (first_ext) {
        case 0:
            result = 4;
            break;
        case 6:
            result = 0;
            break;
        case 2:
            result = 6;
            break;
        case 7:
            result = 2;
            break;
        case 1:
            result = 7;
            break;
        case 5:
            result = 1;
            break;
        case 3:
            result = 5;
            break;
        case 4:
            result = 3;
            break;
        default:
            break;
        }
    }

    return result;
}

/* @func 0x06015F60 DECOMPILED */
void FUN_06015f60(u8 *params)
{
    s32 input_byte;

    input_byte = *(s8 *)(params + 12);

    if (G_060A4928 != 0 ||
        FUN_060416be() != 0 ||
        input_byte == 10 ||
        input_byte == 11 ||
        input_byte == 12 ||
        input_byte == 14 ||
        input_byte == 16 ||
        input_byte == 17) {
        G_0609AB00 = 0;
        G_0609AB03 = 0;
        return;
    }

    if (G_0609AB07 == 0) {
        G_0609AB00 = (u8)(G_060A4856 == 0 &&
                          (G_060A4818 & G_060BFBBC) != 0 &&
                          FUN_06027f50(G_060BFBCC) != 0) | G_0609AB00;
    } else {
        G_0609AB00 = (u8)(G_060A4856 == 0 &&
                          (G_060A4816 & G_060BFBBC) == 0 &&
                          FUN_06027f50(G_060BFBCC) != 0) | G_0609AB00;
        G_0609AB03 = 1;
    }
}

/* @func 0x06016028 DECOMPILED */
void FUN_06016028(void)
{
    G_0609AB00 = 0;
}
