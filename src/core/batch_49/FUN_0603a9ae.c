/* ROM 0x0603A9AE */
// @func 0x0603A9AE DECOMPILED
#include "sh2.h"

extern void FUN_0602c84c(s32 arg0, s32 arg1, s32 arg2);
extern void FUN_06041974(s32 id);
extern void FUN_0603ac70(void);
extern void FUN_0603ae7c(void);
extern void FUN_0603b2f6(s32 dir);
extern void FUN_0603b89a(s32 dir);
extern void FUN_0603b98c(s32 dir);
extern void FUN_0603b804(s32 dir);
#define CALL_0603BB1A ((void (*)(s32))0x0603BB1A)
#define CALL_0603BC0A ((void (*)(s32))0x0603BC0A)

void FUN_0603a9ae(void)
{
    u16 mask;
    u16 trig;
    u16 held;
    s32 dir;
    s8 idx;
    s32 i;
    s16 stage;
    s16 sel;
    u16 pad;

    mask = (u16)(0x00FFU | *(u16 *)0x060BFBC8 | *(u16 *)0x060BFBCA);
    trig = (u16)(*(u16 *)0x060A13D2 & mask);
    held = (u16)(*(u16 *)0x060A13D0 & mask);
    dir = 0;

    if (trig != 0) {
        *(u16 *)0x060A4D06 = 0;
    } else if (held != 0) {
        *(u16 *)0x060A4D06 = (u16)(*(u16 *)0x060A4D06 + 1U);
        if (*(u16 *)0x060A4D06 >= 30U) {
            trig = held;
            *(u16 *)0x060A4D06 = 24;
        }
    }

    if ((*(u16 *)0x060A13D2 & 0x0080U) != 0) {
        idx = *(s8 *)0x060A4CF9;
        if (*(s8 *)(0x060BFC52 + (s32)(s8)(idx * 10)) != 0) {
            FUN_0602c84c(0, 26, 0);
        } else {
            FUN_06041974(6);
            for (i = 0; i < 6; i++) {
                FUN_06041974(i);
            }
            *(u16 *)0x060A4CF4 = 2;
        }
    }

    stage = *(s16 *)0x060BFBCC;
    if (stage != 1 && stage != 51 && stage != 42) {
        if ((*(u16 *)0x060A13D2 & *(u16 *)0x060BFBCA) != 0 &&
            *(s16 *)0x060A4CF6 == 0) {
            sel = *(s16 *)0x060A4CFA;
            if (sel >= 0 && sel <= 3) {
                FUN_06041974(6);
            }
            *(u16 *)0x060A4CF4 = 9;
            FUN_0602c84c(0, 4, 0);
        }
        if ((*(u16 *)0x060A13D2 & *(u16 *)0x060BFBC8) != 0 &&
            *(s16 *)0x060A4CF6 == 0) {
            sel = *(s16 *)0x060A4CFA;
            if (sel >= 0 && sel <= 3) {
                FUN_06041974(6);
            }
            *(u16 *)0x060A4CF4 = 11;
            FUN_0602c84c(0, 4, 0);
        }
    }

    pad = *(u16 *)0x060A13D2;
    if ((pad & 0x0040U) != 0 || (pad & 0x0020U) != 0) {
        FUN_0603ac70();
    }
    if ((*(u16 *)0x060A13D2 & 0x0010U) != 0) {
        FUN_0603ae7c();
    }

    if ((trig & 0x0001U) != 0) {
        dir = 1;
    }
    if ((trig & 0x0002U) != 0) {
        dir = 2;
    }
    if ((trig & 0x0008U) != 0) {
        dir = 3;
    }
    if ((trig & 0x0004U) != 0) {
        dir = 4;
    }
    if ((trig & 0x1000U) != 0) {
        dir = 5;
    }
    if ((trig & 0x0800U) != 0) {
        dir = 6;
    }

    switch (*(u16 *)0x060A4CF6) {
    case 0:
        FUN_0603b2f6(dir);
        break;
    case 1:
        FUN_0603b89a(dir);
        break;
    case 2:
        FUN_0603b98c(dir);
        break;
    case 3:
        FUN_0603b804(dir);
        break;
    case 4:
        CALL_0603BB1A(dir);
        break;
    case 5:
        CALL_0603BC0A(dir);
        break;
    default:
        break;
    }
}
