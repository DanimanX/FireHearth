/* ROM 0x0600D1FC */
// @func 0x0600D1FC DECOMPILED
#include "sh2.h"

extern u32 FUN_0600d14e(u32 arg0, u32 arg1);
extern u32 FUN_060b1bc4(u32 arg0);
extern u32 FUN_0602ba5c(u32 x, u32 y, u8 channel);
extern u32 FUN_0600d498(u32 dest, u32 src, u32 mode);

u32 FUN_0600d1fc(u32 *param, u32 param1, u32 param2, u32 param3, u32 param4)
{
    u32 local_28;
    u32 local_24;
    u32 local_20;
    u32 local_1C;
    u32 local_18;
    u32 local_14;
    u32 local_10;
    u32 local_0C;
    u32 local_08;
    u32 local_04;
    u32 local_00;
    s32 sign_byte;
    u32 result;
    u32 ptr_offset;
    u32 val_0;
    u32 val_2;
    u32 val_4;
    u32 val_6;
    u32 flag_0;
    u32 flag_2;
    u32 flag_4;
    u32 flag_6;
    u32 combined;
    u32 computed_0;
    u32 computed_2;
    u32 computed_4;
    u32 computed_6;
    u32 mode_flag;
    u32 temp;
    u32 temp2;

    local_28 = param4;
    sign_byte = (s8)(s32)FUN_0600d14e(param[10], param[9]);
    if (sign_byte < 0) {
        result = param[6];
        goto epilogue;
    }

    ptr_offset = param[26];
    temp = FUN_060b1bc4(param[7]);
    val_0 = (u16)ptr_offset + temp;
    val_2 = (u16)(ptr_offset + 2) + temp;
    temp = FUN_060b1bc4(param[8]);
    val_4 = (u16)(ptr_offset + 4) + temp;
    val_6 = (u16)(ptr_offset + 6) + temp;

    flag_0 = FUN_0602ba5c(val_0, val_4, param[24]);
    flag_2 = FUN_0602ba5c(val_2, val_6, param[24]);
    flag_4 = FUN_0602ba5c(val_0, val_2, param[24]);
    flag_6 = FUN_0602ba5c(val_4, val_6, param[24]);

    flag_0 &= 127;
    flag_2 &= 127;
    flag_4 &= 127;
    flag_6 &= 127;

    combined = flag_0 | flag_2 | flag_4 | flag_6;
    if (combined == 0) {
        result = param[6];
        goto epilogue;
    }

    computed_0 = 16 - (val_4 & 15);
    computed_2 = (val_6 & 15) + 1;
    computed_4 = 16 - (val_0 & 15);
    computed_6 = (val_2 & 15) + 1;

    mode_flag = local_28;
    if (mode_flag == 1) {
        if (sign_byte == 0) {
            if (flag_0 != 0 || flag_2 != 0) {
                param[8] = FUN_0600d498(computed_0, 0, 0);
                result = 1;
                goto epilogue;
            }
        } else if (sign_byte == 1) {
            if (flag_6 != 0 || flag_4 != 0) {
                param[8] = FUN_0600d498(computed_2, 1, 1);
                result = 0;
                goto epilogue;
            }
        } else if (sign_byte == 3) {
            if (flag_0 != 0 || flag_6 != 0) {
                param[7] = FUN_0600d498(computed_4, 3, 3);
                result = 2;
                goto epilogue;
            }
        } else if (sign_byte == 2) {
            if (flag_2 != 0 || flag_4 != 0) {
                param[7] = FUN_0600d498(computed_6, 2, 2);
                result = 3;
                goto epilogue;
            }
        }
        result = param[6];
        goto epilogue;
    } else if (mode_flag == 2) {
        if (sign_byte == 4) {
            if (flag_0 == 0) {
                result = param[6];
                goto epilogue;
            }
            if (flag_6 != 0 || flag_2 != 0) {
                temp2 = 7;
            } else if (flag_2 != 0 && flag_6 == 0) {
                temp2 = 6;
            } else if (flag_6 == 0 && flag_2 == 0) {
                temp2 = 5;
            } else {
                temp2 = 7;
            }
            param[8] = FUN_0600d498(computed_0, 0, 3);
            param[7] = FUN_0600d498(computed_4, temp2, 3);
            result = temp2;
            goto epilogue;
        } else if (sign_byte == 5) {
            if (flag_6 == 0) {
                result = param[6];
                goto epilogue;
            }
            if (flag_4 != 0 || flag_0 != 0) {
                temp2 = 6;
            } else if (flag_0 != 0 && flag_4 == 0) {
                temp2 = 7;
            } else if (flag_0 == 0 && flag_4 == 0) {
                temp2 = 7;
            } else {
                temp2 = 6;
            }
            param[8] = FUN_0600d498(computed_2, 1, 3);
            param[7] = FUN_0600d498(computed_4, temp2, 3);
            result = temp2;
            goto epilogue;
        } else if (sign_byte == 6) {
            if (flag_2 == 0) {
                result = param[6];
                goto epilogue;
            }
            if (flag_0 != 0) {
                if (flag_4 != 0 || flag_0 == 0) {
                    temp2 = 7;
                } else if (flag_4 == 0 && flag_0 == 0) {
                    temp2 = 5;
                } else {
                    temp2 = 7;
                }
            } else {
                temp2 = 5;
            }
            param[8] = FUN_0600d498(computed_0, 0, 2);
            param[7] = FUN_0600d498(computed_6, temp2, 2);
            result = temp2;
            goto epilogue;
        } else if (sign_byte == 7) {
            if (flag_4 == 0) {
                result = param[6];
                goto epilogue;
            }
            if (flag_2 != 0) {
                if (flag_6 != 0 || flag_2 == 0) {
                    temp2 = 6;
                } else if (flag_6 == 0 && flag_2 == 0) {
                    temp2 = 7;
                } else {
                    temp2 = 6;
                }
            } else {
                temp2 = 7;
            }
            param[8] = FUN_0600d498(computed_2, 1, 2);
            param[7] = FUN_0600d498(computed_6, temp2, 2);
            result = temp2;
            goto epilogue;
        }
        result = param[6];
        goto epilogue;
    }

    result = param[6];

epilogue:
    return result;
}
