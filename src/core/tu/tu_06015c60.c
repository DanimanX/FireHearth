/* Translation unit tu_06015c60 (0x06015C60..0x0601605C, 1020 bytes) */
#include "sh2.h"

extern u32 FUN_060416be(u32);
extern u32 FUN_06027f50(u32);

#define G_0609AB00 (*(u8  *)0x0609AB00)
#define G_060A4928 (*(u32 *)0x060A4928)
#define G_0609AB03 (*(u8  *)0x0609AB03)
#define G_0609AB07 (*(u8  *)0x0609AB07)
#define G_060A4856 (*(u8  *)0x060A4856)
#define G_060A4818 (*(u16 *)0x060A4818)
#define G_060BFBBC (*(u16 *)0x060BFBBC)
#define G_060BFBCC (*(u16 *)0x060BFBCC)
#define G_060A4816 (*(u16 *)0x060A4816)

/* @func 0x06015C60 DECOMPILED */
void FUN_06015c60(u32 obj)
{
    s8 state;
    u32 base;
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
    s8 idx;
    s8 off;
    u32 dst;

    state = *(s8 *)(obj + 12);
    if (state == 14 || state == 10) {
        return;
    }
    if (*(s8 *)0x0609AB05 == 1) {
        return;
    }

    base = 0x0609AB14;
    v24 = *(u32 *)(base + 24);
    f24 = (u8)((v24 >> 20) & 3);
    l24 = (u8)(v24 & 127);

    v0 = *(u32 *)(base + 0);
    f0 = (u8)((v0 >> 20) & 3);
    l0 = (u8)(v0 & 127);

    v8 = *(u32 *)(base + 8);
    f8 = (u8)((v8 >> 20) & 3);
    l8 = (u8)(v8 & 127);

    v12 = *(u32 *)(base + 12);
    f12 = (u8)((v12 >> 20) & 3);
    l12 = (u8)(v12 & 127);

    v20 = *(u32 *)(base + 20);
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

    dst = 0x060A486C;
    idx = *(s8 *)(obj + 251);
    off = (s8)((idx * 5) * 2);
    if ((*(s8 *)(0x060BFC4F + (s32)off) & 1) == 0) {
        if (l0 == 8 || l8 == 8 || l12 == 8 || l20 == 8) {
            return;
        }
    }

    *(u32 *)(dst + 0) = *(u32 *)(obj + 28);
    *(u32 *)(dst + 4) = *(u32 *)(obj + 32);
    *(u32 *)(dst + 8) = *(u32 *)(obj + 36);
    *(u32 *)(dst + 12) = *(u32 *)(obj + 40);
    *(u32 *)(dst + 16) = *(u32 *)(obj + 44);
    *(u32 *)(dst + 20) = *(u32 *)(obj + 48);
    *(s8 *)(dst + 24) = *(s8 *)(obj + 25);
}

/* @func 0x06015DCE DECOMPILED */
s32 FUN_06015dce(s32 first_selector, s32 second_selector)
{
    s32 default_val;
    s32 zero_val;
    s32 first_ext;
    s32 second_ext;
    s32 result;
    s32 out_first;
    s32 out_second;

    default_val = 1;
    zero_val = 0;
    first_ext = (s8)first_selector;
    second_ext = (s8)second_selector;

    /* First switch on first_selector to determine out_first */
    switch (first_ext) {
    case 0:
        switch (second_ext) {
        case 6: case 2: case 7:
            out_first = default_val;
            break;
        default:
            out_first = zero_val;
            break;
        }
        break;
    case 6:
        switch (second_ext) {
        case 2: case 7: case 1:
            out_first = default_val;
            break;
        default:
            out_first = zero_val;
            break;
        }
        break;
    case 2:
        switch (second_ext) {
        case 7: case 1: case 5:
            out_first = default_val;
            break;
        default:
            out_first = zero_val;
            break;
        }
        break;
    case 7:
        switch (second_ext) {
        case 1: case 5: case 3:
            out_first = default_val;
            break;
        default:
            out_first = zero_val;
            break;
        }
        break;
    case 1:
        switch (second_ext) {
        case 5: case 3: case 4:
            out_first = default_val;
            break;
        default:
            out_first = zero_val;
            break;
        }
        break;
    case 5:
        switch (second_ext) {
        case 3: case 4:
        case 0:
            out_first = default_val;
            break;
        default:
            out_first = zero_val;
            break;
        }
        break;
    case 3:
        switch (second_ext) {
        case 4:
        case 0: case 6:
            out_first = default_val;
            break;
        default:
            out_first = zero_val;
            break;
        }
        break;
    case 4:
        switch (second_ext) {
        case 0: case 6:
            out_first = default_val;
            break;
        default:
            if (second_ext != 2) {
                out_first = zero_val;
            } else {
                out_first = default_val;
            }
            break;
        }
        break;
    default:
        out_first = zero_val;
        break;
    }

    /* Compute out_second based on whether out_first and second_ext are nonzero */
    first_ext = out_first;

    if (out_first != 0) {
        out_second = zero_val;
    } else if (second_ext != 0) {
        out_second = zero_val;
    } else {
        out_second = default_val;
    }

    /* Second switch on first_selector to determine result */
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
        result = default_val;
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
        result = zero_val;
        break;
    default:
        result = 6;
        break;
    }

    /* Third switch on first_selector to determine final result */
    if (out_second != 0) {
        switch (first_ext) {
        case 0:
            result = 4;
            break;
        case 6:
            result = zero_val;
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
            result = default_val;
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
void FUN_06015f60(u32 *params)
{
    u8 input_byte;
    u32 *ptr_a4928;
    u32 check_result;
    u32 flag;
    u8 *ptr_a4856;
    u16 *ptr_a4818;
    u16 *ptr_bfbcc;
    u16 *ptr_a4816;
    u16 *ptr_bfbcc2;
    u32 (*func_27f50)(u32);
    s16 sign_ext;

    input_byte = params[3];

    ptr_a4928 = (u32 *)0x060A4928;
    check_result = *ptr_a4928;

    if (check_result != 0) {
        goto check_byte;
    }

    check_result = FUN_060416be(input_byte);

    if (check_result == 0) {
        goto check_byte;
    }

    if (input_byte == 10) goto check_byte;
    if (input_byte == 11) goto check_byte;
    if (input_byte == 12) goto check_byte;
    if (input_byte == 14) goto check_byte;
    if (input_byte == 16) goto check_byte;
    if (input_byte == 17) goto set_zero;

set_zero:
    flag = 0;
    G_0609AB00 = flag;
    G_0609AB03 = flag;
    return;

check_byte:
    if (G_0609AB07 == 0) {
        ptr_a4856 = (u8 *)0x060A4856;

        if (*ptr_a4856 == 0) {
            ptr_a4818 = (u16 *)0x060A4818;
            ptr_bfbcc = (u16 *)0x060BFBBC;

            if ((u16)(*ptr_a4818) == (u16)(*ptr_bfbcc)) {
                flag = 0;
            } else {
                ptr_bfbcc2 = (u16 *)0x060BFBCC;
                func_27f50 = (u32 (*)(u32))0x06027F50;
                (void)*ptr_bfbcc2;
                sign_ext = (s16)(u16)func_27f50((u32)(u16)(*ptr_a4818));
                flag = (sign_ext != 0) ? 1 : 0;
            }

            G_060A4856 = (u8)(flag | G_060A4856);
        } else {
            flag = 0;
        }
    } else {
        ptr_a4856 = (u8 *)0x060A4856;

        if (*ptr_a4856 == 0) {
            ptr_a4816 = (u16 *)0x060A4816;
            ptr_bfbcc2 = (u16 *)0x060BFBBC;

            if ((u16)(*ptr_a4816) != (u16)(*ptr_bfbcc2)) {
                ptr_bfbcc = (u16 *)0x060BFBCC;
                func_27f50 = (u32 (*)(u32))0x06027F50;
                (void)*ptr_bfbcc;
                sign_ext = (s16)(u16)func_27f50((u32)(u16)(*ptr_a4816));
                flag = (sign_ext != 0) ? 1 : 0;
            } else {
                flag = 0;
            }
        } else {
            flag = 0;
        }

        G_060A4856 = (u8)(flag | G_060A4856);
        G_0609AB03 = 1;
    }
}

/* @func 0x06016028 DECOMPILED */
void FUN_06016028(void)
{
    G_0609AB00 = 0;
}
