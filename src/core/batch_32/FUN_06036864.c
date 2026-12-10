/* ROM 0x06036864 */
// @func 0x06036864 DECOMPILED
#include "sh2.h"

extern void vdp2_disable_display(void);
extern void FUN_0601db64(u16);
extern void FUN_06055fbc(u32, u32, u32);
extern void FUN_06006654(u32, u32, u32);
extern void FUN_06006b20(u32);
extern void FUN_06038344(void);
extern void FUN_060369b8(void);
extern void FUN_06036c48(void);
extern void FUN_0602bf8e(u32, u32);
extern void scsp_cmd_dispatch(u32, u32);
extern void FUN_060ac348(u32, u32, u32);
extern void FUN_060aeeb0(u32, u32, u32, u32, u32, u32, u32);
extern void FUN_06038114(void);
extern void vdp2_enable_display(void);

#define G_060A4B30 (*(u32 *)0x060A4B30)
#define G_060A4B34 (*(u32 *)0x060A4B34)
#define G_060A4BDC (*(u16 *)0x060A4BDC)
#define G_06074650 (*(u32 *)0x06074650)

void FUN_06036864(void)
{
    u32 *tableBase;
    u32 tableIndex;
    void (*tableFunc)(void);

    vdp2_disable_display();

    FUN_0601db64(*(u16 *)0x0603695C);

    FUN_06055fbc(0x00200000, 0x00100000, 0x06055FBC);

    FUN_06006654(0x00200000, 0x00100000, 0x00000000);

    FUN_06055fbc(0x060E8000, 0x00018000, 0x00000000);
    FUN_06006654(0x060E8000, 0x00018000, 0x00000001);
    FUN_06006654(0x060E8000, 0x00018000, 0x00000002);

    {
        u8 *region = (u8 *)0x060BFBCC;
        region[10] = 69;
        region[11] = 78;
        region[12] = 68;
        region[13] = 73;
        region[14] = 78;
        region[15] = 71;
        region[16] = 0;
    }

    FUN_06006b20(0x060A8E98);
    FUN_06038344();
    FUN_060369b8();
    FUN_06036c48();

    FUN_0602bf8e(0, 25);
    scsp_cmd_dispatch(0, 0);

    G_060A4B30 = 0;
    G_060A4B34 = 0;

    FUN_060ac348(0, 0, 0);
    FUN_060ac348(0, 0, 0);

    FUN_060aeeb0(0, 0, 0, 0, 0, 0, 12);

    G_060A4BDC = G_060A4BDC - 1;

    tableIndex = G_060A4B30;
    tableBase = (u32 *)G_06074650;
    tableFunc = (void (*)(void))tableBase[tableIndex << 2];
    tableFunc();

    FUN_06038114();
    vdp2_enable_display();
}
