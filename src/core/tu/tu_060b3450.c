/* Translation unit tu_060b3450 (0x060B3450..0x060B37A8) */
#include "sh2.h"

extern u32  get_sr(void);      /* SH-2: stc sr,r0 */
extern void set_sr(u32 v);     /* SH-2: ldc r4,sr */
extern u8   FUN_060b391e(void);
extern u32  FUN_060b38d4(s8);

#define G_060C46C0 (*(u32 *)0x060C46C0)

/* @func 0x060B3450 DECOMPILED */
u32 FUN_060b3450(u8 arg)
{
    u32 imask, sr;

    sr = get_sr();
    imask = (sr >> 4) & 15;
    sr = get_sr();
    sr = (sr & 0xFF0F) | 0xF0;
    set_sr(sr);

    if (FUN_060b391e() == 0) {
        sr = get_sr();
        sr = (sr & 0xFF0F) | (imask << 4);
        set_sr(sr);
        return 1;
    }

    *((u8 *)G_060C46C0 + 2) = arg;
    *(u16 *)G_060C46C0 = 0x8600;

    sr = get_sr();
    sr = (sr & 0xFF0F) | (imask << 4);
    set_sr(sr);
    return 0;
}

/* @func 0x060B34BE DECOMPILED */
u32 FUN_060b34be(u8 *source)
{
    u32 imask, sr;

    sr = get_sr();
    imask = (sr >> 4) & 15;
    sr = get_sr();
    sr = (sr & 0xFF0F) | 0xF0;
    set_sr(sr);

    if (FUN_060b391e() == 0) {
        sr = get_sr();
        sr = (sr & 0xFF0F) | (imask << 4);
        set_sr(sr);
        return 1;
    }

    *((u8 *)G_060C46C0 + 2) = source[0];
    *((u8 *)G_060C46C0 + 3) = (u8)(((u32)source[1] << 5) | (u16)FUN_060b38d4((s8)source[2]));
    *((u8 *)G_060C46C0 + 4) = (u8)(*(u16 *)(source + 4) >> 8);
    *((u8 *)G_060C46C0 + 5) = (u8)(*(u16 *)(source + 4));
    *((u8 *)G_060C46C0 + 6) = (u8)(((u32)source[6] << 3) | (u32)source[7]);
    *((u8 *)G_060C46C0 + 7) = (u8)(((u32)source[8] << 3) | (u32)source[9]);
    *(u16 *)G_060C46C0 = 0x8A00;

    sr = get_sr();
    sr = (sr & 0xFF0F) | (imask << 4);
    set_sr(sr);
    return 0;
}
