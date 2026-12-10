/* ROM 0x06031A0C */
// @func 0x06031A0C DECOMPILED
#include "sh2.h"

/* Initializes backup RAM devices, checks for existing save data on internal
 * and cartridge storage (0x060A49E4 / 0x060A49E5), verifies free block space
 * when no save is present, displays error prompts on failure, and launches
 * FUN_06032f80. */
extern u32  FUN_06035490(void);
extern s32  FUN_060311a0(s32 dev);
extern void FUN_06042e00(s32 a0, s32 a1, s32 a2, s32 a3, void *buf);
extern void FUN_06042e04(void);
extern s32  FUN_060310da(void);
extern void FUN_060330dc(s32 msg);
extern void vdp2_enable_display(void);
extern void FUN_06033488(s32 arg);
extern void FUN_060043da(void);
extern void FUN_06004490(void);
extern void FUN_060311ac(s32 dev);
extern s32  FUN_06031502(void *buf);
extern s32  FUN_060304a2(void);
extern s32  FUN_0603049c(void);
extern s32  FUN_060311cc(s32 needed);
extern void vdp2_disable_display(void);
extern void FUN_06032f80(void);

#define G_TRACE_TAG   (*(volatile u16 *)0x06074430)
#define G_TRACE_IDX   (*(volatile u8  *)0x0607AF8C)
#define G_TRACE_BUF   ((volatile u32 *)0x060A6CE8)
#define G_PAD_TRIG    (*(volatile u16 *)0x060A13D2)
#define G_BIOS_RESET  (*(void (** volatile)(void))0x0600026C)
#define G_FLAG_49C6   (*(volatile u8  *)0x060A49C6)
#define G_FLAG_49C7   (*(volatile u8  *)0x060A49C7)
#define G_CART_AVAIL  (*(volatile u32 *)0x060A49E0)
#define G_SAVE_INT    (*(volatile u8  *)0x060A49E4)
#define G_SAVE_CART   (*(volatile u8  *)0x060A49E5)

void FUN_06031a0c(void)
{
    s32 err;
    s32 needed;
    s32 e0;
    s32 e1;
    u8 idx;

    err = 0;

    G_TRACE_TAG = 0x0169;
    idx = G_TRACE_IDX;
    G_TRACE_IDX = (u8)(idx + 1);
    G_TRACE_BUF[idx] = 0x00020169;

    G_FLAG_49C6 = (u8)FUN_06035490();

    if (FUN_060311a0(0) == 0) {
        FUN_06042e00(0, 0, 0, 0, (void *)0x060A8AD4);
        FUN_06042e04();
    }

    if (FUN_060310da() < 0) {
        FUN_060330dc(1);
        vdp2_enable_display();
        do {
            FUN_06033488(1);
            FUN_060043da();
            FUN_06004490();
        } while ((G_PAD_TRIG & 0x0080) == 0);
        G_BIOS_RESET();
    }

    if (FUN_060311a0(1) >= 1) {
        G_CART_AVAIL = 1;
        if (FUN_060310da() < 0) {
            FUN_060330dc(1);
            vdp2_enable_display();
            do {
                FUN_06033488(1);
                FUN_060043da();
                FUN_06004490();
            } while ((G_PAD_TRIG & 0x0080) == 0);
            G_BIOS_RESET();
        }
    }

    if (G_CART_AVAIL == 0) {
        FUN_060311ac(0);
        if (FUN_06031502((void *)0x060A8AF0) > 0) {
            G_SAVE_INT = 1;
        } else {
            G_SAVE_INT = 0;
        }
    } else {
        FUN_060311ac(0);
        if (FUN_06031502((void *)0x060A8AF0) > 0) {
            G_SAVE_INT = 1;
        } else {
            G_SAVE_INT = 0;
        }
        FUN_060311ac(1);
        if (FUN_06031502((void *)0x060A8AF0) > 0) {
            G_SAVE_CART = 1;
        } else {
            G_SAVE_CART = 0;
        }
    }

    if (G_SAVE_INT != 0 || G_SAVE_CART != 0) {
        G_FLAG_49C7 = 1;
        FUN_06032f80();
        return;
    }

    needed = FUN_060304a2() - FUN_0603049c();

    if (G_CART_AVAIL != 1) {
        FUN_060311ac(0);
        if (FUN_060311cc(needed) <= 0) {
            err = -1;
        }
    } else {
        FUN_060311ac(0);
        e0 = (FUN_060311cc(needed) <= 0) ? -1 : 0;
        FUN_060311ac(1);
        e1 = (FUN_060311cc(needed) <= 0) ? -1 : 0;
        if (e0 == -1 && e1 == -1) {
            err = -1;
        } else {
            err = 0;
        }
    }

    if (err < 0) {
        FUN_060330dc(2);
        vdp2_enable_display();
        do {
            FUN_06033488(1);
            FUN_060043da();
            FUN_06004490();
        } while ((G_PAD_TRIG & 0x0080) == 0);
    }

    G_FLAG_49C7 = 0;
    vdp2_disable_display();
    FUN_06032f80();

    G_TRACE_TAG = 0x01E7;
    idx = G_TRACE_IDX;
    G_TRACE_IDX = (u8)(idx + 1);
    G_TRACE_BUF[idx] = 0x000201E7;
}
