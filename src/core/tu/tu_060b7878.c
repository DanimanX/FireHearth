/* Translation unit tu_060b7878 (0x060B7878..0x060B791C, 164 bytes) */
#include "sh2.h"

extern int  get_imask(void);
extern void set_imask(int mask);

extern u32 FUN_060b26dc(u32 a);
extern u32 FUN_060b273c(void *out);
extern u32 FUN_060b791c(u32 port_mask, void *cmd, void *resp);

/* @func 0x060B7878 DECOMPILED */
s32 FUN_060b7878(s32 n, u16 *dst)
{
    u32 v;
    s32 i;
    s32 r;

    r = (s32)FUN_060b26dc(0);
    if (r == 0) {
        for (i = 0; i < n; i++)
            dst[i] = *(volatile u16 *)0x25898000u;

        r = (s32)FUN_060b273c(&v);
        if (r == 0 && v != (u32)n)
            r = -7;
    }
    return r;
}

/* @func 0x060B78DE DECOMPILED */
u32 FUN_060b78de(u32 port_mask, void *cmd, void *resp)
{
    int imask;
    u32 res;

    imask = get_imask();
    set_imask(15);
    res = FUN_060b791c(port_mask, cmd, resp);
    set_imask(imask);
    return res;
}
