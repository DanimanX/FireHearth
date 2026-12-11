/* Translation unit tu_060af224 (0x060AF224..0x060AF32A) */
#include "sh2.h"

#ifdef __HITACHI__
#include <machine.h>
#else
extern int  get_imask(void);
extern void set_imask(int mask);
#endif

extern void FUN_060af3b2(u32 a0, s32 a1, s32 a2, s32 a3, s32 a4);

#define G_060C3BC4 (*(u32 *)0x060C3BC4)
#define G_060C3BC6 (*(s16 *)0x060C3BC6)
#define G_060C3BC8 (*(u32 *)0x060C3BC8)
#define G_060C3BCA (*(s16 *)0x060C3BCA)
#define G_060C3BCC (*(u16 *)0x060C3BCC)
#define G_060C3BCE (*(u16 *)0x060C3BCE)
#define G_060C3BD0 (*(u16 *)0x060C3BD0)
#define G_060C3BD2 (*(u16 *)0x060C3BD2)
#define G_060C5514 (*(u32 *)0x060C5514)
#define G_060C5526 (*(u16 *)0x060C5526)
#define G_060C5528 (*(u32 *)0x060C5528)

#define VDP1_TVMR  (*(volatile u16 *)0x25D00000)
#define VDP1_FBCR  (*(volatile u16 *)0x25D00002)
#define VDP1_PTMR  (*(volatile u16 *)0x25D00004)
#define VDP1_EWDR  (*(volatile u16 *)0x25D00006)
#define VDP1_EWLR  (*(volatile u16 *)0x25D00008)
#define VDP1_EWRR  (*(volatile u16 *)0x25D0000A)

void FUN_060af2b8(u16 arg0, u16 arg1, u16 arg2);

/* @func 0x060AF224 DECOMPILED */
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
                 (s32)G_060C3BC6 + 0xFFFF,
                 (s32)G_060C3BCA + 0xFFFF);

    *out_vram = 0x25C00000u;
    *(volatile u8 *)0x25C00000u = 0x80u;
    *((volatile u8 *)(*out_vram) + 1) = 0;

    set_imask(old_imask);
    G_060C5514 = 1;
}

/* @func 0x060AF2B8 DECOMPILED */
void FUN_060af2b8(u16 arg0, u16 arg1, u16 arg2)
{
    s16 *entry;

    G_060C3BCC = arg0 & 7;
    VDP1_TVMR = G_060C3BCC;

    if (arg1 > 7) {
        arg1 = 0;
    }

    entry = (s16 *)(G_060C5528 + ((u32)arg1 << 2));
    G_060C3BC4 = (s32)entry[0];
    G_060C3BC8 = (s32)entry[1];

    if (arg2 == 1) {
        G_060C3BC8 <<= 1;
    }

    if (arg0 == 1 || arg0 == 3) {
        G_060C5526 = 1;
    } else {
        G_060C5526 = 0;
    }

    if (arg2 != 0) {
        G_060C3BD0 = 8;
    } else {
        G_060C3BD0 = 0;
    }

    G_060C3BD2 = 0;
}
