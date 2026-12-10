/* ROM 0x0603AE7C */
// @func 0x0603AE7C DECOMPILED
#include "sh2.h"

extern void FUN_0602c84c(s32 a, s32 b, s32 c);
extern void FUN_06041974(s32 idx);

void FUN_0603ae7c(void)
{
    s16 *state_ptr;
    u16 sel;
    s8 idx;
    s32 off;
    u8 *p1;
    s8 *p2;
    s32 i;

    state_ptr = (s16 *)0x060A4CF4;
    sel = *(u16 *)0x060A4CF6;

    switch (sel) {
    case 0:
        idx = *(s8 *)0x060A4CF9;
        off = (s8)((idx * 4 + idx) * 2);
        if (*((s8 *)0x060BFC52 + off) != 0) {
            FUN_0602c84c(0, 26, 0);
        } else {
            FUN_06041974(6);
            *state_ptr = 2;
        }
        break;
    case 1:
        *state_ptr = 15;
        break;
    case 2:
        *(u8 *)0x060A4D1D = 0;
        p1 = (u8 *)0x060A4A5F;
        p2 = (s8 *)0x060A49FC;
        for (i = 0; i < 99; i++) {
            p1[1] = 0;
            p1[0] = 0;
            p1 += 2;
            *p2++ = -1;
        }
        *state_ptr = 18;
        for (i = 0; i < 6; i++) {
            FUN_06041974(i);
        }
        break;
    case 3:
        *state_ptr = 21;
        break;
    case 4:
        *state_ptr = 24;
        break;
    case 5:
        *state_ptr = 27;
        break;
    default:
        break;
    }

    *(s16 *)0x060A4D08 = 1;
}
