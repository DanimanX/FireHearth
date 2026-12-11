/* Translation unit tu_060b7878 (0x060B7878..0x060B791C, 164 bytes) */
#include "sh2.h"

extern int  get_imask(void);
extern void set_imask(int mask);

extern u32 FUN_060b26dc(u32 a);
extern u32 FUN_060b273c(void *out);
extern u32 FUN_060b791c(void);

/* @func 0x060B7878 DECOMPILED */
s32 FUN_060b7878(s32 n, u16 *dst)
{
    u32 v;
    s32 i;
    s32 r;

    r = (s32)FUN_060b26dc(0);
    if (r != 0)
        return r;

    for (i = 0; i < n; i++)
        dst[i] = *(volatile u16 *)0x25898000u;

    r = (s32)FUN_060b273c(&v);
    if (r != 0)
        return r;
    if (v != (u32)n)
        return -7;
    return 0;
}

/* @func 0x060B78DE DECOMPILED */
u32 FUN_060b78de(void)
{
    int imask;
    u32 res;

    imask = get_imask();
    set_imask(15);
    res = FUN_060b791c();
    set_imask(imask);
    return res;
}
