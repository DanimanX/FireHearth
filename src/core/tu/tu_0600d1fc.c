/* Translation unit tu_0600d1fc (0x0600D1FC..0x0600D4E0) */
#include "sh2.h"

extern s32 FUN_0600d14e(s32 arg0, s32 arg1);
extern s32 FUN_060b1bc4(s32 arg0);
extern s32 FUN_0602ba5c(s16 x, s16 y, s8 channel);
extern s32 FUN_060b1bbc(u32 v);

s32 FUN_0600d498(u32 value, u32 low, s8 mode);

/* @func 0x0600D1FC DECOMPILED */
s32 FUN_0600d1fc(u8 *param, s32 mode_flag)
{
    s32 sign_byte;
    s16 *box;
    s32 temp;
    s16 x0, x1, y0, y1;
    s32 flag_0, flag_2, flag_4, flag_6;
    u32 computed_0, computed_2, computed_4, computed_6;
    s32 temp2;

    sign_byte = (s8)FUN_0600d14e(*(s32 *)(param + 40), *(s32 *)(param + 44));
    if (sign_byte < 0) {
        return *(s8 *)(param + 24);
    }

    box = *(s16 **)(param + 104);
    temp = FUN_060b1bc4(*(s32 *)(param + 28));
    x0 = (s16)(temp + box[0]);
    x1 = (s16)(x0 + box[1]);
    temp = FUN_060b1bc4(*(s32 *)(param + 32));
    y0 = (s16)(temp + box[2]);
    y1 = (s16)(y0 + box[3]);

    flag_0 = FUN_0602ba5c(x0, y0, *(s8 *)(param + 96)) & 127;
    flag_2 = FUN_0602ba5c(x1, y0, *(s8 *)(param + 96)) & 127;
    flag_4 = FUN_0602ba5c(x0, y1, *(s8 *)(param + 96)) & 127;
    flag_6 = FUN_0602ba5c(x1, y1, *(s8 *)(param + 96)) & 127;

    if ((flag_0 | flag_2 | flag_4 | flag_6) == 0) {
        return *(s8 *)(param + 24);
    }

    computed_0 = 16 - (y0 & 15);
    computed_2 = (y1 & 15) + 1;
    computed_4 = 16 - (x0 & 15);
    computed_6 = (x1 & 15) + 1;

    if (mode_flag == 1) {
        if (sign_byte == 0) {
            if (flag_0 != 0 || flag_2 != 0) {
                *(s32 *)(param + 32) = FUN_0600d498(*(u32 *)(param + 32), computed_0, 0);
                return 1;
            }
        } else if (sign_byte == 1) {
            if (flag_4 != 0 || flag_6 != 0) {
                *(s32 *)(param + 32) = FUN_0600d498(*(u32 *)(param + 32), computed_2, 1);
                return 0;
            }
        } else if (sign_byte == 3) {
            if (flag_0 != 0 || flag_4 != 0) {
                *(s32 *)(param + 28) = FUN_0600d498(*(u32 *)(param + 28), computed_4, 3);
                return 2;
            }
        } else if (sign_byte == 2) {
            if (flag_2 != 0 || flag_6 != 0) {
                *(s32 *)(param + 28) = FUN_0600d498(*(u32 *)(param + 28), computed_6, 2);
                return 3;
            }
        }
        return *(s8 *)(param + 24);
    } else if (mode_flag == 2) {
        if (sign_byte == 4) {
            if (flag_0 == 0) {
                return *(s8 *)(param + 24);
            }
            if (flag_4 == 0 && flag_2 == 0) {
                temp2 = 7;
            } else if (flag_4 != 0 && flag_2 == 0) {
                temp2 = 6;
            } else if (flag_4 == 0 && flag_2 != 0) {
                temp2 = 5;
            } else {
                temp2 = 7;
            }
            *(s32 *)(param + 32) = FUN_0600d498(*(u32 *)(param + 32), computed_0, 0);
            *(s32 *)(param + 28) = FUN_0600d498(*(u32 *)(param + 28), computed_4, 3);
            return temp2;
        } else if (sign_byte == 5) {
            if (flag_4 == 0) {
                return *(s8 *)(param + 24);
            }
            if (flag_6 == 0 && flag_0 == 0) {
                temp2 = 6;
            } else if (flag_6 != 0 && flag_0 == 0) {
                temp2 = 4;
            } else if (flag_6 == 0 && flag_0 != 0) {
                temp2 = 7;
            } else {
                temp2 = 6;
            }
            *(s32 *)(param + 32) = FUN_0600d498(*(u32 *)(param + 32), computed_2, 1);
            *(s32 *)(param + 28) = FUN_0600d498(*(u32 *)(param + 28), computed_4, 3);
            return temp2;
        } else if (sign_byte == 6) {
            if (flag_2 == 0) {
                return *(s8 *)(param + 24);
            }
            if (flag_0 == 0 && flag_6 != 0) {
                temp2 = 4;
            } else {
                temp2 = 5;
            }
            *(s32 *)(param + 32) = FUN_0600d498(*(u32 *)(param + 32), computed_0, 0);
            *(s32 *)(param + 28) = FUN_0600d498(*(u32 *)(param + 28), computed_6, 2);
            return temp2;
        } else if (sign_byte == 7) {
            if (flag_6 == 0) {
                return *(s8 *)(param + 24);
            }
            if (flag_2 == 0 && flag_4 != 0) {
                temp2 = 6;
            } else {
                temp2 = 4;
            }
            *(s32 *)(param + 32) = FUN_0600d498(*(u32 *)(param + 32), computed_2, 1);
            *(s32 *)(param + 28) = FUN_0600d498(*(u32 *)(param + 28), computed_6, 2);
            return temp2;
        }
        return *(s8 *)(param + 24);
    }

    return *(s8 *)(param + 24);
}

/* @func 0x0600D498 DECOMPILED */
s32 FUN_0600d498(u32 value, u32 low, s8 mode)
{
    u32 base = value & 0xFFFF0000u;
    u32 next = low + 1;

    if (mode == 0)
        return (s32)(base + (u32)FUN_060b1bbc(next));
    if (mode == 1 || mode == 2)
        return (s32)(base - (u32)FUN_060b1bbc(next));
    if (mode == 3)
        return (s32)(base + (u32)FUN_060b1bbc(next));
    return mode;
}
