/* Translation unit tu_06006da8 (0x06006DA8..0x06006EE0) */
#include "sh2.h"

extern void FUN_060b4ae8(void);
extern void FUN_060b52c0(void);
extern void FUN_06042e00(void);
extern void FUN_06042e04(void);

/* @func 0x06006DA8 DECOMPILED */
s32 FUN_06006da8(u8 *p, s32 *a, s32 *b, s32 *c)
{
    s32 v0;
    s32 v1;
    s32 v2;

    ((void (*)(u32, s32 *, s32 *, s32 *))(void *)FUN_060b4ae8)(*(u32 *)(p + 12), &v0, &v1, &v2);

    if (a != 0)
        *a = v0;
    if (b != 0)
        *b = v1;
    if (c != 0)
        *c = v2;

    return (v1 - 1) * v0 + v2;
}

/* @func 0x06006E04 DECOMPILED */
void FUN_06006e04(u32 msg, u32 detail)
{
    u32 info[3];
    s32 err;
    u32 name_ptr;

    ((void (*)(u32 *))(void *)FUN_060b52c0)(info);

    if (detail != 0) {
        ((void (*)(u32, ...))(void *)FUN_06042e00)(0x060A7288, msg, detail);
    } else {
        ((void (*)(u32, ...))(void *)FUN_06042e00)(0x060A7290, msg);
    }

    ((void (*)(u32, ...))(void *)FUN_06042e00)(0x060A7294, info[2]);

    err = -(s32)info[2];
    if (err > 0 && err < 25) {
        ((void (*)(u32, ...))(void *)FUN_06042e00)(((u32 *)0x06057AFC)[err]);
    }

    name_ptr = 0x0608F090;
    if (name_ptr == 0) {
        name_ptr = 0x060A72BC;
    }
    ((void (*)(u32, ...))(void *)FUN_06042e00)(0x060A72A4, name_ptr);
    ((void (*)(void))(void *)FUN_06042e04)();
}
