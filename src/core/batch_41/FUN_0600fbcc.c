/* ROM 0x0600FBCC */
// @func 0x0600FBCC DECOMPILED
#include "sh2.h"

extern void FUN_0601dfc8(s32 a, s32 b, s32 c, s32 d);
extern void FUN_0601e034(void);

void FUN_0600fbcc(s16 a, s8 b, s8 c)
{
    s32 val;
    s32 abs_val;
    s8 *state_ptr;
    s8 state;

    if (a >= (s32)b) {
        if ((a & 1) != 0) {
            if (a > (s32)c) {
                if ((a & 2) != 0) {
                    val = 0x00026666;
                } else {
                    val = (s32)0xFFFD999A;
                }
            } else {
                if ((a & 2) != 0) {
                    val = 0x00019999;
                } else {
                    val = (s32)0xFFFE6667;
                }
            }
            if (val > 0) {
                abs_val = val;
            } else {
                abs_val = -val;
            }
            FUN_0601dfc8(0, val, 0, abs_val);
        } else {
            FUN_0601e034();
        }
    }

    state_ptr = (s8 *)0x0609ABDC;
    state = *state_ptr;
    if (state == 123) {
        *state_ptr = 0;
    } else if (state == 124 || state == 125) {
        FUN_0601dfc8(0, 0x00050000, 0, 0x00050000);
        *state_ptr = (s8)(*state_ptr - 1);
    } else if (state == 126 || state == 127) {
        FUN_0601dfc8(0, (s32)0xFFFB0000, 0, 0x00050000);
        *state_ptr = (s8)(*state_ptr - 1);
    }
}
