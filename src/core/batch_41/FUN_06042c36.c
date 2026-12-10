/* ROM 0x06042C36 */
// @func 0x06042C36 DECOMPILED
#include "sh2.h"

extern void FUN_06004f08(void);
extern void FUN_0602cfe6(void);
extern void FUN_060acce8(s32 a, s32 b);
extern void FUN_06005dc0(void);
extern void FUN_060ac868(s32 a);
extern void FUN_060aca88(s32 a, s32 b, s32 c);
extern void FUN_060acbcc(s32 a, s32 b, s32 c);
extern void FUN_060421e8(void *ctx, s32 a, s32 b);
extern void FUN_060aeb48(void);
extern void FUN_060acb08(s32 a, s32 b, s32 c, void *d);
extern void vdp2_enable_display(void);
extern void FUN_060422f4(void *ctx, void *buf);
extern s32 FUN_06042338(void);
extern void FUN_060afb14(s32 a);
extern void FUN_060afdce(s32 a, void *b);
extern void FUN_060b0514(s32 a, s32 b, s32 c, u32 d, s32 e, void *f, u32 g);
extern void FUN_060afbd8(void);
extern void FUN_0602d316(void);
extern void FUN_060af91c(s32 a);
extern void FUN_0602c4fc(void);
extern void FUN_0602d046(void);
extern void FUN_06006a50(void);

s32 FUN_06042c36(void)
{
    s16 *timer_ptr;
    u8 *ctx;
    s32 res;

    *(s8 *)0x060A6CD7 = 1;
    *(s16 *)0x060A6CE4 = 96;
    *(s16 *)0x060A6CE6 = 16;

    timer_ptr = (s16 *)0x060A6CD4;
    ctx = (u8 *)0x060A6CD8;

restart:
    *(s8 *)0x060A6CD6 = 0;
    *timer_ptr = 0x0300;
    FUN_06004f08();
    FUN_0602cfe6();
    FUN_060acce8(0x0100, 7);
    FUN_06005dc0();
    FUN_060ac868(0);
    FUN_060aca88(3, 0, 0);
    FUN_060acbcc(0x0100, 0x0100, 1);

    if (*(s8 *)0x060A6CD7 != 0) {
        FUN_060421e8(ctx, 16, 24);
    } else {
        FUN_060421e8(ctx, 13, 7);
    }

    FUN_060aeb48();
    FUN_060acb08(0x0100, 0x03F0, 15, (void *)0x0607AF6E);
    vdp2_enable_display();

    ctx[6] = 1;
    ctx[7] = 1;
    ctx[8] = 3;
    FUN_060422f4(ctx, (void *)0x060A9764);

    for (;;) {
        res = FUN_06042338();
        if (res == -1) {
            break;
        }
        if (res == 1) {
            goto restart;
        }

        FUN_060afb14(1);
        FUN_060afdce(1, (void *)0x0607AF6A);
        FUN_060b0514(1, 0, 0x00C0, 0x0000FFFF, 0x0300,
                     (void *)0x060A6CE4, 0x0000FFFF);
        FUN_060afbd8();
        FUN_0602d316();
        FUN_060aeb48();
    }

    FUN_060afb14(0);
    FUN_060afbd8();
    FUN_060aeb48();
    *timer_ptr = (s16)(*timer_ptr - 1);
    FUN_060af91c(*timer_ptr);
    FUN_0602c4fc();
    FUN_0602d046();
    FUN_06006a50();

    return (s32)(*(s8 *)0x0607AF59);
}
