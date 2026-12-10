/* ROM 0x06016296 */
// @func 0x06016296 DECOMPILED
#include "sh2.h"

extern s32 FUN_060416be(void);
extern s16 FUN_06027f50(s16 param);

void FUN_06016296(u8 *obj)
{
    s8 state;
    u8 *flag_out;
    u8 bit;

    state = *(s8 *)(obj + 12);
    flag_out = (u8 *)0x0609AB01;

    if (*(u32 *)0x060A4928 != 0 ||
        FUN_060416be() != 0 ||
        state == 10 ||
        state == 11 ||
        state == 12 ||
        state == 14 ||
        state == 16 ||
        state == 17 ||
        *(s8 *)0x0609AB00 != 0 ||
        *(s8 *)0x0609AB02 != 0 ||
        *(s8 *)0x0609AB03 != 0 ||
        *(s8 *)0x0609AB06 != 0 ||
        *(s8 *)0x0609AB07 != 0) {
        *flag_out = 0;
        return;
    }

    if (*(s16 *)0x060BFBCC == 7) {
        *flag_out = 0;
        return;
    }

    bit = 0;
    if (*(s8 *)0x060A4856 == 0) {
        if (((u32)(*(u16 *)0x060A4818) & (u32)(*(u16 *)0x060BFBBE)) != 0) {
            if (FUN_06027f50(*(s16 *)0x060BFBCC) != 0) {
                bit = 1;
            }
        }
    }

    *flag_out = (u8)(*flag_out | bit);
}
