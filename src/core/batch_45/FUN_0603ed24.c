/* ROM 0x0603ED24 */
// @func 0x0603ED24 DECOMPILED
#include "sh2.h"

extern void FUN_0603f0ba(void);
extern void FUN_06007bb4(s32);
extern u32 FUN_06006648(s32);
extern void FUN_06042e00(const char *);
extern void FUN_06042e04(void);
extern u32 FUN_06007ba2(s32);
extern void FUN_060afb14(s32);
extern void FUN_060afbd8(void);
extern void FUN_060aeb48(void);
extern void FUN_06006b20(u32);
extern void FUN_0603eea2(void);
extern void FUN_0603ef54(void);
extern void FUN_0603f050(void);
extern void FUN_06006a50(void);
extern void FUN_0600e200(void);
extern void FUN_06041538(void);
extern void FUN_06007ac8(s32, s32, u32);
extern void thunk_thunk_FUN_06006706(u32);
extern void FUN_06005b24(void);
extern void FUN_0603f092(void);

void FUN_0603ed24(void)
{
    volatile s8 *mode_ptr;
    volatile u32 *buf_ptr;
    u32 buf;
    u16 *src16;
    u16 *dst16;
    s32 cnt;
    volatile u32 *src32;
    volatile u32 *dst32;
    u32 i;

    mode_ptr = (volatile s8 *)0x060A48F8;
    if (*mode_ptr == 0) {
        return;
    }

    *(volatile u8 *)0x060A1454 = 1;
    FUN_0603f0ba();
    FUN_06007bb4(0);

    buf_ptr = (volatile u32 *)0x060A4CE8;
    buf = FUN_06006648(0x0200);
    *buf_ptr = buf;
    if (buf == 0) {
        FUN_06042e00((const char *)0x060A9594);
        FUN_06042e04();
    }

    src16 = (u16 *)FUN_06007ba2(0);
    dst16 = (u16 *)(*buf_ptr);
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

    src32 = (volatile u32 *)0x25C00000;
    dst32 = (volatile u32 *)0x00263800;
    for (i = 0; i < 0x8C80U; i++) {
        *dst32++ = *src32++;
    }

    FUN_06006b20(0x060A95B8);

    switch (*mode_ptr) {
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

    src32 = (volatile u32 *)0x00263800;
    dst32 = (volatile u32 *)0x25C00000;
    for (i = 0; i < 0x8C80U; i++) {
        *dst32++ = *src32++;
    }

    FUN_06006a50();
    FUN_0600e200();
    FUN_06041538();
    FUN_06007ac8(0, 0x0100, *buf_ptr);
    thunk_thunk_FUN_06006706(*buf_ptr);
    FUN_06007bb4(1);
    *(volatile u8 *)0x060A1454 = 0;
    *mode_ptr = 0;
    FUN_06005b24();
    FUN_0603f092();
}
