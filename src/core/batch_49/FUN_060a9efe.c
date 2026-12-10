/* ROM 0x060A9EFE */
// @func 0x060A9EFE DECOMPILED
#include "sh2.h"

extern void FUN_060aa92e(s32 arg0);
extern void FUN_060aa8b4(void);
extern void FUN_060aa95c(void);
extern void FUN_060aa7e4(void);
extern s32  FUN_060aa840(void);

s32 FUN_060a9efe(u32 *out_per, u32 *out_sys)
{
    u8 mode;
    u32 tmp;
    u8 *p;

    mode = *(u8 *)0x060C0C97;
    if (mode != 1 && mode != 2) {
        *out_per = 0;
        return 1;
    }

    if ((*(vu8 *)0x20100061 & 0x10U) == 0x10U) {
        *(s32 *)0x060C0CF0 += 1;
        if (*(s32 *)0x060C0CF0 >= 3) {
            *(u8 *)0x060C0C7C = 1;
            *(s32 *)0x060C0CF0 -= 1;
        }
    } else {
        *(u8 *)0x060C0C7C = 0;
        *(s32 *)0x060C0CF0 = 0;
    }

    if (*(s32 *)0x060C0CA8 < (s32)*(u8 *)0x060C0C98) {
        *(s32 *)0x060C0CA8 += 1;
        return 0;
    }
    *(s32 *)0x060C0CA8 = 0;

    if (*(u32 *)0x060C0CA4 == 0 || *(u8 *)0x060C0D00 == 2) {
        *(u8 *)0x060C0C91 = (u8)(*(u8 *)0x060C0C91 + 1);
        if (*(u8 *)0x060C0C91 >= 3) {
            if (*(u8 *)0x060C0D0D == 1) {
                FUN_060aa92e(15);
            }
            if (*(s32 *)0x060C0D04 > 0) {
                *(s32 *)0x060C0CF8 += 1;
            }
            FUN_060aa8b4();
            while (*(s32 *)0x060C0CF8 < 2) {
                p = (u8 *)(*(u32 *)0x060C0CE8 + ((u32)*(s32 *)0x060C0CF8 << 1));
                p[0] = 0xF0;
                p[1] = 0;
                *(s32 *)0x060C0CF8 += 1;
            }
            *(u8 *)0x060C0C91 = (u8)(*(u8 *)0x060C0C91 - 1);
        } else {
            FUN_060aa95c();
        }
    } else {
        *(u8 *)0x060C0C91 = 0;
    }

    if (*(u8 *)0x060C0CC8 == 1) {
        *(u8 *)0x060C0C92 = 1;
        tmp = *(u32 *)0x060C0CD8;
        *(u32 *)0x060C0CB4 = tmp;
        *(u32 *)0x060C0CD8 = *(u32 *)0x060C0C80;
        *(u32 *)0x060C0C80 = *(u32 *)0x060C0CB4;
    } else {
        *(u8 *)0x060C0C92 = 0;
    }

    tmp = *(u32 *)0x060C0CE8;
    *(u32 *)0x060C0CEC = tmp;
    *(u32 *)0x060C0CE8 = *(u32 *)0x060C0CE4;
    *(u32 *)0x060C0CE4 = *(u32 *)0x060C0CEC;

    tmp = *(u32 *)0x060C0CB0;
    *(u32 *)0x060C0CB4 = tmp;
    *(u32 *)0x060C0CB0 = *(u32 *)0x060C0CAC;
    *(u32 *)0x060C0CAC = *(u32 *)0x060C0CB4;

    *out_per = *(u32 *)0x060C0CAC;
    *out_sys = *(u32 *)0x060C0CE4;

    FUN_060aa7e4();
    return FUN_060aa840();
}
