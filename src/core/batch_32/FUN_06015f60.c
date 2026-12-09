/* ROM 0x06015F60 */
// @func 0x06015F60 DECOMPILED
#include "sh2.h"

#define G_0609AB00 (*(u8  *)0x0609AB00)
#define G_060A4928 (*(u32 *)0x060A4928)
#define G_0609AB03 (*(u8  *)0x0609AB03)
#define G_0609AB07 (*(u8  *)0x0609AB07)
#define G_060A4856 (*(u8  *)0x060A4856)
#define G_060A4818 (*(u16 *)0x060A4818)
#define G_060BFBBC (*(u16 *)0x060BFBBC)
#define G_060BFBCC (*(u16 *)0x060BFBCC)
#define G_060A4816 (*(u16 *)0x060A4816)

extern u32 FUN_060416be(u32);
extern u32 FUN_06027f50(u32);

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
    u16 val_bfbcc;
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

    /* input_byte == 17 falls through to set_zero */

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
                val_bfbcc = *ptr_bfbcc2;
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
                val_bfbcc = *ptr_bfbcc;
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

    return;
}
