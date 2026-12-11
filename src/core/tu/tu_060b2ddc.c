/* Translation unit tu_060b2ddc (0x060B2DDC..0x060B2F44, 360 bytes)
 *
 * Sega SBL Sound Driver command wrappers (critical-section command issue).
 * Retail inlines <machine.h> get_imask()/set_imask() via stc/ldc sr; this
 * portable build uses extern get_imask()/set_imask() from src/boot/sh2_ctrl.s.
 *
 * Under Hitachi SHC 5.0r32 (-optimize=1 -speed):
 *   - FUN_060b2ddc  (94B): DECOMPILED (DIFFERS 36% of 47 insns; retail inlines
 *                          stc/ldc sr for get_imask/set_imask)
 *   - FUN_060b2e3a  (94B): DECOMPILED (DIFFERS 26% of 47 insns; retail inlines
 *                          stc/ldc sr and places a 10B literal pool mid-func)
 *   - FUN_060b2ea2 (152B): DECOMPILED (DIFFERS 40% of 76 insns; retail inlines
 *                          stc/ldc sr for get_imask/set_imask)
 */
#include "sh2.h"

extern int  get_imask(void);
extern void set_imask(int mask);
extern u8   FUN_060b391e(void);

#define G_SND_CMD_PTR (*(volatile u32 *)0x060C46C0)

/* ROM 0x060B2DDC */
// @func 0x060B2DDC DECOMPILED
s32 FUN_060b2ddc(void)
{
    int imask;

    imask = get_imask();
    set_imask(15);
    if (FUN_060b391e() == 0) {
        set_imask(imask);
        return 1;
    }
    *(volatile u16 *)G_SND_CMD_PTR = 0x0C00;
    set_imask(imask);
    return 0;
}

/* ROM 0x060B2E3A */
// @func 0x060B2E3A DECOMPILED
s32 FUN_060b2e3a(void)
{
    int imask;

    imask = get_imask();
    set_imask(15);
    if (FUN_060b391e() == 0) {
        set_imask(imask);
        return 1;
    }
    *(volatile u16 *)G_SND_CMD_PTR = 0x0D00;
    set_imask(imask);
    return 0;
}

/* ROM 0x060B2EA2 */
// @func 0x060B2EA2 DECOMPILED
s32 FUN_060b2ea2(u8 a0, u8 a1, u8 a2, u8 a3)
{
    int imask;

    imask = get_imask();
    set_imask(15);
    if (FUN_060b391e() == 0) {
        set_imask(imask);
        return 1;
    }
    *(volatile u8 *)(G_SND_CMD_PTR + 2) = a0;
    *(volatile u8 *)(G_SND_CMD_PTR + 3) = a1;
    *(volatile u8 *)(G_SND_CMD_PTR + 4) = a2;
    *(volatile u8 *)(G_SND_CMD_PTR + 5) = a3;
    *(volatile u16 *)G_SND_CMD_PTR = 0x0100;
    set_imask(imask);
    return 0;
}

/* Unlisted SND_PauseSeq (0x060B2FB2) */
s32 FUN_060b2fb2(u8 seq_no)
{
    int imask = get_imask();
    set_imask(15);
    if (FUN_060b391e() == 0) {
        set_imask(imask);
        return 1;
    }
    *(volatile u8 *)(G_SND_CMD_PTR + 2) = seq_no;
    *(volatile u16 *)G_SND_CMD_PTR = 0x0300;
    set_imask(imask);
    return 0;
}

/* Unlisted SND_ContSeq (0x060B3028) */
s32 FUN_060b3028(u8 seq_no)
{
    int imask = get_imask();
    set_imask(15);
    if (FUN_060b391e() == 0) {
        set_imask(imask);
        return 1;
    }
    *(volatile u8 *)(G_SND_CMD_PTR + 2) = seq_no;
    *(volatile u16 *)G_SND_CMD_PTR = 0x0400;
    set_imask(imask);
    return 0;
}
