/* ROM 0x06008EDC */
// @func 0x06008EDC DECOMPILED
#include "sh2.h"

#define G_06008FD0 (*(u16 *)0x06008FD0)
#define G_06008FD2 (*(u16 *)0x06008FD2)
#define G_06008FD4 (*(u16 *)0x06008FD4)
#define G_06008FD6 (*(u16 *)0x06008FD6)
#define G_06008FD8 (*(u16 *)0x06008FD8)
#define G_06008FDA (*(u16 *)0x06008FDA)
#define G_06008FDC (*(u32 *)0x06008FDC)
#define G_06008FE0 (*(u32 *)0x06008FE0)
#define G_060090D2 (*(u16 *)0x060090D2)
#define G_060090D4 (*(u16 *)0x060090D4)
#define G_060090D6 (*(u16 *)0x060090D6)
#define G_060090D8 (*(u16 *)0x060090D8)
#define G_060090DA (*(u16 *)0x060090DA)
#define G_060090DC (*(u16 *)0x060090DC)
#define G_060090DE (*(u16 *)0x060090DE)
#define G_060090E0 (*(u16 *)0x060090E0)
#define G_060090E2 (*(u16 *)0x060090E2)
#define G_060090E4 (*(u16 *)0x060090E4)
#define G_060090E6 (*(u16 *)0x060090E6)
#define G_060090E8 (*(u16 *)0x060090E8)
#define G_060090EA (*(u16 *)0x060090EA)
#define G_060090EC (*(u16 *)0x060090EC)
#define G_060090EE (*(u16 *)0x060090EE)
#define G_060090F0 (*(u32 *)0x060090F0)
#define G_060090F4 (*(u32 *)0x060090F4)
#define G_060090F8 (*(u32 *)0x060090F8)
#define G_060090FC (*(u32 *)0x060090FC)
#define G_06009100 (*(u32 *)0x06009100)

extern u32 FUN_0605591c(u8 *src, u32 arg1);
extern u32 FUN_060558e0(u8 *src, u32 arg1);

void FUN_06008edc(u8 *out_struct, u8 *src_data, u8 *extra_data)
{
    u8 fill_byte;
    u8 zero_byte;
    u8 result;
    u8 flag;
    u8 type_val;
    u8 sign_ext;
    u8 tmp;
    u8 tmp2;
    u32 shifted;
    u32 call_result;
    u32 *ptr;

    fill_byte = 48;
    zero_byte = 0;

    out_struct[114] = fill_byte;
    out_struct[115] = fill_byte;

    if (src_data == 0) {
        goto done;
    }

    shifted = (u32)(*(u16 *)(src_data + 2)) << 16;
    *(u32 *)(out_struct + 28) = shifted;

    shifted = (u32)(*(u16 *)(src_data + 4)) << 16;
    *(u32 *)(out_struct + 32) = shifted;

    ptr = (u32 *)(out_struct + G_06008FD0);
    *(u16 *)ptr = *(u16 *)(src_data + 10);

    *(u32 *)(out_struct + G_06008FD2) = (u32)src_data;

    flag = (src_data[6] & 32) ? 0 : 1;
    out_struct[96] = flag;

    call_result = FUN_0605591c(src_data + 6, G_06008FD2);

    if (call_result == 0) {
        tmp = G_06008FD4;
        out_struct[tmp] = fill_byte;
        out_struct[tmp - 1] = fill_byte;
    } else if (call_result == 1) {
        tmp = 64;
        out_struct[tmp + 99] = tmp;
        out_struct[tmp + 98] = tmp;
    } else if (call_result == 2) {
        tmp = G_06008FD4;
        tmp2 = 16;
        out_struct[tmp] = tmp2;
        out_struct[tmp - 1] = tmp2;
    }

    call_result = FUN_0605591c(src_data + 6, G_06008FD6);

    if (call_result == 0) {
        tmp = G_06008FD8;
        out_struct[tmp] = zero_byte;
    } else if (call_result == 1) {
        tmp = G_06008FD8;
        tmp2 = 1;
        out_struct[tmp] = tmp2;
    } else if (call_result == 2) {
        tmp = G_06008FD8;
        tmp2 = 2;
        out_struct[tmp] = tmp2;
    }

    call_result = FUN_060558e0(src_data + 7, 5);
    sign_ext = (s8)(u8)call_result;

    if (sign_ext >= 0) {
        type_val = extra_data[20];
        if (type_val == 4 || type_val == 3) {
            tmp = G_06008FDA;
            *(u16 *)(out_struct + tmp) |= 2;

            call_result = FUN_060558e0(src_data + 7, 82);
            *(u16 *)(out_struct + 82) = (u16)call_result;
            out_struct[84] = 1;
        } else {
            out_struct[24] = (u8)call_result;
        }
    }

    if (extra_data[20] == 2) {
        tmp = src_data[8];
        *(u16 *)(out_struct + 22) = (u16)tmp;
        *(u16 *)(out_struct + G_060090D2) = (u16)tmp;

        type_val = src_data[9];
        if (type_val == 0) {
            *(u32 *)(out_struct + G_060090D4) = G_060090F0;
        } else if (type_val == 1) {
            *(u32 *)(out_struct + G_060090D4) = G_060090F4;
        } else if (type_val == 2) {
            *(u32 *)(out_struct + G_060090D4) = G_060090F8;
        } else if (type_val == 3) {
            *(u32 *)(out_struct + G_060090D4) = G_060090FC;
        }

        *(u16 *)(out_struct + G_060090D6) = *(u16 *)(src_data + 10);
    } else {
        *(u16 *)(out_struct + 22) = *(u16 *)(out_struct + G_060090D8);
    }

done:
    if (extra_data != 0) {
        tmp = G_060090DA;
        out_struct[tmp] = extra_data[8];

        tmp = G_060090DC;
        out_struct[tmp] = extra_data[9];

        tmp = G_060090DE;
        out_struct[tmp] = extra_data[12];

        tmp = G_060090E0;
        out_struct[tmp] = extra_data[13];

        tmp = G_060090E2;
        out_struct[tmp] = extra_data[14];

        tmp = G_060090E4;
        out_struct[tmp] = extra_data[15];

        out_struct[143] = extra_data[16];
        out_struct[144] = extra_data[17];

        tmp = G_060090E6;
        out_struct[tmp] = extra_data[18];

        tmp = G_060090E8;
        out_struct[tmp] = extra_data[19];

        out_struct[143] = extra_data[10];
        out_struct[144] = extra_data[11];

        tmp = G_060090EA;
        out_struct[tmp] = extra_data[19];

        tmp = extra_data[20];
        if (tmp >= 3) {
            tmp2 = G_060090EC;
            *(u16 *)(out_struct + tmp2) |= 8;
        }
    }

    tmp = G_060090EE;
    out_struct[tmp] = zero_byte;
}
