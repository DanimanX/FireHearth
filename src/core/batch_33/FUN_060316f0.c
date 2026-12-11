/* ROM 0x060316F0 */
// @func 0x060316F0 DECOMPILED
#include "sh2.h"

#define TRACE(n) \
    do { \
        *(u16 *)0x06074430 = (u16)(n); \
        ((u32 *)0x060A6CE8)[(*(u8 *)0x0607AF8C)++] = (u32)(0x00020000 | (n)); \
    } while (0)

extern void FUN_06032f80(void);
extern void FUN_06006a50(void);
extern void FUN_060330dc(u32);
extern void vdp2_enable_display(void);
extern void FUN_06033488(u32);
extern void FUN_060043da(void);
extern void FUN_06004490(void);
extern void FUN_0602e14c(u32);
extern void FUN_06006b20(u32);
extern void FUN_0602bf8e(u32);
extern u32 FUN_060355a8(void);

void FUN_060316f0(void)
{
    int i;

    TRACE(0x0134);

    do {
        if (*(u32 *)0x06074434 == 1) {
            FUN_06032f80();
            TRACE(0x0139);
            FUN_06006a50();
            FUN_060330dc(0);
            TRACE(0x013C);
            vdp2_enable_display();
            TRACE(0x013E);

            i = 180;
            do {
                FUN_06033488(0);
                TRACE(0x0141);
                FUN_060043da();
                TRACE(0x0143);
                FUN_06004490();
                TRACE(0x0145);
                i--;

                FUN_06033488(0);
                TRACE(0x0141);
                FUN_060043da();
                TRACE(0x0143);
                FUN_06004490();
                TRACE(0x0145);
                i--;

                FUN_06033488(0);
                TRACE(0x0141);
                FUN_060043da();
                TRACE(0x0143);
                FUN_06004490();
                TRACE(0x0145);
                i--;

                FUN_06033488(0);
                TRACE(0x0141);
                FUN_060043da();
                TRACE(0x0143);
                FUN_06004490();
                TRACE(0x0145);
                i--;
            } while (i != 0);

            FUN_06032f80();
            TRACE(0x0148);
        }

        TRACE(0x014A);
        FUN_0602e14c(0x060A8AC4);
        *(u32 *)0x06074434 = 1;
        FUN_06032f80();
        FUN_06006b20(0x060A8AD0);

        *(u8 *)0x060BFBD6 = 'A';
        *(u8 *)0x060BFBD7 = 'D';
        *(u8 *)0x060BFBD8 = 'V';
        *(u8 *)0x060BFBD9 = '\0';
        FUN_0602bf8e(14);
        TRACE(0x0156);
    } while (FUN_060355a8() == 0);

    TRACE(0x0159);
}
