/* ROM 0x0602DEC0 */
// @func 0x0602DEC0 DECOMPILED
#include "sh2.h"

extern s8 FUN_060acf68(u32);
extern u32 FUN_060ad176(void);
extern void scsp_cmd_flush(s32, s32);
extern void FUN_0601dc26(void);
extern void FUN_060afb14(s32);
extern void FUN_060afbd8(void);
extern void FUN_060aeb48(void);
extern void FUN_06007bb4(s32);
extern s32 FUN_0602e14c(char *);
extern void FUN_0602bf74(void);
extern s32 FUN_0602c976(void);
extern void FUN_0602bf8e(s32);
extern void scsp_cmd_dispatch(s32, s32);
extern void FUN_06006a50(void);
extern void FUN_0600e200(void);
extern void FUN_060acce8(u32, s32);
extern void FUN_060aca88(s32, s32, s32);
extern void FUN_060ac868(u32);
extern void FUN_0601dbf8(void);
extern void FUN_06006b20(u32);

s32 FUN_0602dec0(s8 arg0, s8 arg1, s8 arg2, s8 arg3, s8 arg4)
{
    const u32 *id_tbl;
    s8 saved_pri[12];
    s32 i;
    u16 reg;
    s8 saved_a;
    s8 saved_b;
    s8 saved_c;
    u32 saved_val;
    char *fname;
    volatile u32 *src32;
    volatile u32 *dst32;
    s32 ret;

    id_tbl = (const u32 *)0x0606C354;
    for (i = 0; i < 12; i++) {
        saved_pri[i] = FUN_060acf68(id_tbl[i]);
    }

    reg = *(volatile u16 *)0x060C3528;
    saved_a = (s8)(reg & 15);
    saved_b = (s8)((reg & 32) >> 5);
    saved_c = (s8)((reg & 16) >> 4);
    saved_val = FUN_060ad176();

    fname = (char *)0x0606C348;
    fname[5] = (char)(((s32)arg0 / 10) + '0');
    fname[6] = (char)(((s32)arg0 % 10) + '0');

    if (arg1 == 0) {
        scsp_cmd_flush(0, 1);
    }

    *(volatile u8 *)0x060A1454 = 1;
    FUN_0601dc26();
    FUN_060afb14(0);
    FUN_060afbd8();
    FUN_060aeb48();
    FUN_060aeb48();

    src32 = (volatile u32 *)0x25C00000;
    dst32 = (volatile u32 *)0x002E3800;
    for (i = 0; i < 0x6900; i++) {
        *dst32++ = *src32++;
    }

    FUN_06007bb4(0);
    ret = FUN_0602e14c(fname);
    FUN_06007bb4(1);

    if (arg1 == 1) {
        scsp_cmd_flush(0, 1);
    }

    if (arg1 != 2) {
        switch (arg2) {
        case 0:
            FUN_0602bf74();
            scsp_cmd_dispatch(FUN_0602c976(), 0);
            break;
        case 1:
            FUN_0602bf8e(arg3);
            scsp_cmd_dispatch(arg4, 0);
            break;
        default:
            break;
        }
    }

    src32 = (volatile u32 *)0x002E3800;
    dst32 = (volatile u32 *)0x25C00000;
    for (i = 0; i < 0x6900; i++) {
        *dst32++ = *src32++;
    }

    FUN_06006a50();
    FUN_0600e200();

    for (i = 0; i < 12; i++) {
        FUN_060acce8(id_tbl[i], saved_pri[i]);
    }

    FUN_060aca88(saved_a, saved_b, saved_c);
    FUN_060ac868(saved_val);

    FUN_060afb14(0);
    FUN_060afbd8();
    FUN_060aeb48();
    FUN_060aeb48();

    if (*(volatile u8 *)0x060A1365 == 0) {
        FUN_0601dbf8();
    }

    *(volatile u8 *)0x060A1454 = 0;
    FUN_06006b20(0x060BFBD6U);

    return ret;
}
