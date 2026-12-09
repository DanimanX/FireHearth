/* ROM 0x0603C48E */
// @func 0x0603C48E DECOMPILED
#include "sh2.h"

#define G_060A945E ((u8 *)0x060A945E)
#define G_060A4CFC ((u16 *)0x060A4CFC)
#define G_060BFC42 ((u8 *)0x060BFC42)
#define G_060BFC34 ((u8 *)0x060BFC34)
#define G_060BFC38 ((u8 *)0x060BFC38)

extern s32 FUN_0601dbae(s32);
extern void FUN_06041974(s32);

s32 FUN_0603c48e(void)
{
    u8 local_buf[14];
    s32 result;
    s32 param;
    s32 mode_flag;
    s32 i;
    s32 found;
    s32 *ptr;
    u8 val;
    u8 *scan_ptr;
    u8 *scan_end;
    u8 *state_ptr;

    for (i = 0; i < 14; i++)
        local_buf[i] = G_060A945E[i];

    param = (s32)(s16)*G_060A4CFC;
    result = -1;

    if (param < 14) {
        state_ptr = G_060BFC34;
        val = state_ptr[param];
        if (val == 2) {
            if (param == 12) {
                result = 54;
            } else {
                result = 50;
            }
        } else if (val == 1) {
            result = (s32)(s8)local_buf[param];
        } else {
            result = -1;
        }
    } else if (param == 14) {
        scan_ptr = G_060BFC42;
        scan_end = scan_ptr + 7;
        found = 0;
        while (scan_ptr < scan_end) {
            if (*scan_ptr != 0) {
                found = -1;
                break;
            }
            scan_ptr++;
        }
        if (found != 0) {
            result = 46;
        } else {
            result = -1;
        }
    } else if (param == 15) {
        if (FUN_0601dbae(0) == 1) {
            result = 47;
        } else {
            result = -1;
        }
    } else if (param == 16) {
        if (FUN_0601dbae(111) == 1) {
            result = 48;
        } else {
            result = -1;
        }
    } else if (param == 17) {
        if (FUN_0601dbae(0) == 1) {
            result = 49;
        } else {
            result = -1;
        }
    } else {
        result = -1;
    }

    if (*G_060A4CFC == 4) {
        mode_flag = G_060BFC38[0];
        if (mode_flag == 0) {
            result = -1;
        } else if (mode_flag == 1) {
            result = 36;
        } else if (mode_flag == 2) {
            result = 51;
        } else if (mode_flag == 3) {
            result = 52;
        } else if (mode_flag == 4) {
            result = 53;
        }
    }

    if (result >= 0) {
        return result;
    }

    FUN_06041974(result);
    return result;
}
