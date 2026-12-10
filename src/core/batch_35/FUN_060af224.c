/* ROM 0x060AF224 */
// @func 0x060AF224 DECOMPILED
#include "sh2.h"

extern int  get_imask(void);
extern void set_imask(int mask);
extern void FUN_060af2b8(s32 a0, s32 a1, s32 a2);
extern void FUN_060af3b2(u32 a0, s32 a1, s32 a2, u32 a3, u32 a4);

#define G_060C3BC6 (*(volatile s16 *)0x060C3BC6)
#define G_060C3BCA (*(volatile s16 *)0x060C3BCA)
#define G_060C3BCE (*(volatile u16 *)0x060C3BCE)
#define G_060C5514 (*(volatile u32 *)0x060C5514)

#define VDP1_FBCR  (*(volatile u16 *)0x25D00002)
#define VDP1_PTMR  (*(volatile u16 *)0x25D00004)
#define VDP1_EWDR  (*(volatile u16 *)0x25D00006)
#define VDP1_EWLR  (*(volatile u16 *)0x25D00008)
#define VDP1_EWRR  (*(volatile u16 *)0x25D0000A)

/* Initializes VDP1 registers and command table head under interrupt mask 15.
 * Writes the uncached VDP1 VRAM base (0x25C00000) to *out_vram, marks the
 * first command table entry with end-bit 0x8000, restores SR IMASK, and sets
 * the init flag at 0x060C5514. */
void FUN_060af224(u32 *out_vram)
{
    int old_imask;

    old_imask = get_imask();
    set_imask(15);

    G_060C3BCE = 0;
    FUN_060af2b8(0, 0, 0);

    VDP1_FBCR = G_060C3BCE;
    VDP1_PTMR = 2;
    VDP1_EWDR = 0x8000u;
    VDP1_EWLR = 0;
    VDP1_EWRR = 0xFFFFu;

    FUN_060af3b2(0x8000u, 0, 0,
                 (u32)((s32)G_060C3BC6 + 0xFFFF),
                 (u32)((s32)G_060C3BCA + 0xFFFF));

    *out_vram = 0x25C00000u;
    *(volatile u8 *)0x25C00000u = 0x80u;
    *((volatile u8 *)(*out_vram) + 1) = 0;

    set_imask(old_imask);
    G_060C5514 = 1;
}
