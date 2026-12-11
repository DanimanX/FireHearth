/* Translation unit tu_060b2b30 (0x060B2B30..0x060B2DDC) */
#include "sh2.h"

extern u8 FUN_060b391e(void);
extern u32 get_sr(void);      /* SH-2: stc sr,r0 */
extern void set_sr(u32 v);    /* SH-2: ldc r4,sr */

#define G_060C46C0 (*(u32 *)0x060C46C0)
#define G_060C46C0_VOL (*(volatile u32 *)0x060C46C0)

/* @func 0x060B2B30 DECOMPILED */
u32 FUN_060b2b30(u8 code)
{
    u32 mask;
    u32 sr;

    sr = get_sr(); /* stc sr,r0 */
    mask = (sr >> 4) & 15;

    sr = (sr & 0x0000FF0Fu) | 0xF0u;
    set_sr(sr); /* ldc r4,sr */

    if (FUN_060b391e() == 0) {
        sr = get_sr(); /* stc sr,r0 */
        sr = (sr & 0x0000FF0Fu) | (mask << 4);
        set_sr(sr); /* ldc r4,sr */
        return 1;
    }

    *((u8 *)G_060C46C0 + 2) = code;
    *(u16 *)G_060C46C0 = 0x8200;

    sr = get_sr(); /* stc sr,r0 */
    sr = (sr & 0x0000FF0Fu) | (mask << 4);
    set_sr(sr); /* ldc r4,sr */

    return 0;
}

/* @func 0x060B2B9E DECOMPILED */
s32 FUN_060b2b9e(u32 cmd)
{
    u32 saved = (get_sr() >> 4) & 15;
    u32 byte = cmd & 0xFF;
    u32 r;
    u32 *pp;

    set_sr((get_sr() & 0xFF0F) | 0x00F0);
    r = FUN_060b391e();
    if ((u8)r == 0) {
        set_sr((get_sr() & 0xFF0F) | ((saved & 15) << 4));
        return 1;
    }
    pp = (u32 *)G_060C46C0;
    ((u8 *)*pp)[2] = (u8)byte;
    pp = (u32 *)G_060C46C0;
    *(u16 *)pp = 0x8300;
    set_sr((get_sr() & 0xFF0F) | ((saved & 15) << 4));
    return 0;
}

/* @func 0x060B2C18 DECOMPILED */
u32 FUN_060b2c18(u32 a, u32 b)
{
    u8 ba = (u8)a;
    u8 bb = (u8)b;
    u32 imask;
    u32 sr;

    sr = get_sr();
    imask = (sr >> 4) & 0xF;
    sr = (sr & 0xFF0Fu) | 0xF0u;
    set_sr(sr);
    if (FUN_060b391e() == 0) {
        sr = get_sr();
        sr = (sr & 0xFF0Fu) | (imask << 4);
        set_sr(sr);
        return 1;
    }
    {
        u8 *p = (u8 *)G_060C46C0_VOL;

        p[2] = ba;
        p[3] = bb;
        *(volatile u16 *)p = 0x8700;
    }
    sr = get_sr();
    sr = (sr & 0xFF0Fu) | (imask << 4);
    set_sr(sr);
    return 0;
}
