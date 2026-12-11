/* Translation unit tu_060b2b30 (0x060B2B30..0x060B2DDC) */
#include "sh2.h"

extern u8   FUN_060b391e(void);
extern u32  get_sr(void);      /* SH-2: stc sr,r0 */
extern void set_sr(u32 v);     /* SH-2: ldc r4,sr */

#define G_060C46C0 (*(u32 *)0x060C46C0)

/* @func 0x060B2B30 DECOMPILED */
s32 FUN_060b2b30(u8 code)
{
    u32 mask;
    u32 sr;

    sr = get_sr();
    mask = (sr >> 4) & 15;
    sr = (sr & 0xFFFFFF0Fu) | 0xF0u;
    set_sr(sr);
    if (FUN_060b391e() == 0) {
        sr = get_sr();
        sr = (sr & 0xFFFFFF0Fu) | (mask << 4);
        set_sr(sr);
        return 1;
    }
    *((u8 *)G_060C46C0 + 2) = code;
    *(u16 *)G_060C46C0 = 0x8200;
    sr = get_sr();
    sr = (sr & 0xFFFFFF0Fu) | (mask << 4);
    set_sr(sr);
    return 0;
}

/* @func 0x060B2B9E DECOMPILED */
s32 FUN_060b2b9e(u8 cmd)
{
    u32 mask;
    u32 sr;

    sr = get_sr();
    mask = (sr >> 4) & 15;
    sr = (sr & 0xFFFFFF0Fu) | 0xF0u;
    set_sr(sr);
    if (FUN_060b391e() == 0) {
        sr = get_sr();
        sr = (sr & 0xFFFFFF0Fu) | (mask << 4);
        set_sr(sr);
        return 1;
    }
    *((u8 *)G_060C46C0 + 2) = cmd;
    *(u16 *)G_060C46C0 = 0x8300;
    sr = get_sr();
    sr = (sr & 0xFFFFFF0Fu) | (mask << 4);
    set_sr(sr);
    return 0;
}

/* @func 0x060B2C18 DECOMPILED */
s32 FUN_060b2c18(u8 a, u8 b)
{
    u32 mask;
    u32 sr;

    sr = get_sr();
    mask = (sr >> 4) & 15;
    sr = (sr & 0xFFFFFF0Fu) | 0xF0u;
    set_sr(sr);
    if (FUN_060b391e() == 0) {
        sr = get_sr();
        sr = (sr & 0xFFFFFF0Fu) | (mask << 4);
        set_sr(sr);
        return 1;
    }
    *((u8 *)G_060C46C0 + 2) = a;
    *((u8 *)G_060C46C0 + 3) = b;
    *(u16 *)G_060C46C0 = 0x8700;
    sr = get_sr();
    sr = (sr & 0xFFFFFF0Fu) | (mask << 4);
    set_sr(sr);
    return 0;
}
