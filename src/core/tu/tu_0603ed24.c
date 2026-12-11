/* Translation unit tu_0603ed24 (0x0603ED24..0x0603EF54, 560 bytes) */
#include "sh2.h"

extern void FUN_0603f0ba(void);
extern void FUN_06007bb4(s32);
extern u32  FUN_06006648(s32);
extern void FUN_06042e00(const char *);
extern void FUN_06042e04(void);
extern u32  FUN_06007ba2(s32);
extern void FUN_060afb14(s32);
extern void FUN_060afbd8(void);
extern void FUN_060aeb48(void);
extern void FUN_06006b20(u32);
extern void FUN_0603ef54(void);
extern void FUN_0603f050(void);
extern void FUN_06006a50(void);
extern void FUN_0600e200(void);
extern void FUN_06041538(void);
extern void FUN_06007ac8(s32, s32, u32);
extern void thunk_thunk_FUN_06006706(u32);
extern void FUN_06005b24(void);
extern void FUN_0603f092(void);

extern void FUN_0603f22e(void);
extern void FUN_0603f182(s32 a);
extern void FUN_0603f0e2(s16 a, s16 b);
extern void FUN_0603f2d4(void);
extern void FUN_060043da(void);
extern void FUN_0603f310(void);
extern void FUN_0602d42c(void);

void FUN_0603eea2(void);

#define G_MODE_48F8 (*(s8  *)0x060A48F8)
#define G_FLAG_1454 (*(u8  *)0x060A1454)
#define G_BUF_4CE8  (*(u32 *)0x060A4CE8)
#define G_060BFC30  (*(s8  *)0x060BFC30)
#define G_060A4D14  (*(s16 *)0x060A4D14)
#define G_060A4D16  (*(s16 *)0x060A4D16)
#define G_PAD_TRIG  (*(u16 *)0x060A13D2)

/* @func 0x0603ED24 DECOMPILED */
void FUN_0603ed24(void)
{
    u32 buf;
    u16 *src16;
    u16 *dst16;
    s32 cnt;
    u32 *src32;
    u32 *dst32;
    u32 i;

    if (G_MODE_48F8 == 0) {
        return;
    }

    G_FLAG_1454 = 1;
    FUN_0603f0ba();
    FUN_06007bb4(0);

    buf = FUN_06006648(0x0200);
    G_BUF_4CE8 = buf;
    if (buf == 0) {
        FUN_06042e00((const char *)0x060A9594);
        FUN_06042e04();
    }

    src16 = (u16 *)FUN_06007ba2(0);
    dst16 = (u16 *)G_BUF_4CE8;
    cnt = 0x0100;
    while (cnt != 0) {
        *dst16++ = *src16++;
        *dst16++ = *src16++;
        cnt -= 2;
    }

    FUN_060afb14(0);
    FUN_060afbd8();
    FUN_060aeb48();
    FUN_060aeb48();

    src32 = (u32 *)0x25C00000;
    dst32 = (u32 *)0x00263800;
    for (i = 0; i < 0x8C80U; i++) {
        *dst32++ = *src32++;
    }

    FUN_06006b20(0x060A95B8);

    switch (G_MODE_48F8) {
    case 1:
        FUN_0603eea2();
        break;
    case 2:
        FUN_0603ef54();
        break;
    case 3:
        FUN_0603f050();
        break;
    default:
        break;
    }

    FUN_0603f0ba();
    FUN_060afb14(0);
    FUN_060afbd8();
    FUN_060aeb48();
    FUN_060aeb48();

    src32 = (u32 *)0x00263800;
    dst32 = (u32 *)0x25C00000;
    for (i = 0; i < 0x8C80U; i++) {
        *dst32++ = *src32++;
    }

    FUN_06006a50();
    FUN_0600e200();
    FUN_06041538();
    FUN_06007ac8(0, 0x0100, G_BUF_4CE8);
    thunk_thunk_FUN_06006706(G_BUF_4CE8);
    FUN_06007bb4(1);
    G_FLAG_1454 = 0;
    G_MODE_48F8 = 0;
    FUN_06005b24();
    FUN_0603f092();
}

/* @func 0x0603EEA2 DECOMPILED */
void FUN_0603eea2(void)
{
    u16 v;

    G_060A4D14 = G_060BFC30;
    FUN_0603f22e();
    FUN_0603f182(0);
    FUN_0603f0e2(G_060A4D16, G_060A4D14);
    FUN_0603f2d4();
    FUN_0603f092();

    do {
        FUN_060aeb48();
        FUN_060043da();
        FUN_0603f310();
        v = G_PAD_TRIG;
    } while ((v & 0x80) == 0 && (v & 0x10) == 0);

    FUN_0602d42c();
}
