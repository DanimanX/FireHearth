/* Translation unit tu_060bf410 (0x060BF410..0x060BF4AC, 156 bytes) */
#include "sh2.h"

#define G_060C54C4 ((u8 *)0x060C54C4)
#define G_060C56FC ((u8 *)0x060C56FC)
#define G_25A00404 (*(volatile u32 *)0x25A00404)
#define G_25A000A0 ((u8 *)0x25A000A0)

extern void FUN_060bf39a(void);

/* @func 0x060BF410 DECOMPILED */
void FUN_060bf410(u32 a0)
{
    G_060C54C4[a0] = G_25A000A0[G_25A00404 + a0 * 2];
}

/* @func 0x060BF426 DECOMPILED */
void FUN_060bf426(void)
{
    s32 i = 0;
    u8 flag = 0;

    do {
        if (G_060C54C4[i] != G_25A000A0[G_25A00404 + i * 2]) {
            G_060C54C4[i] = G_25A000A0[G_25A00404 + i * 2];
            flag |= G_060C56FC[i];
        }
        i++;
    } while (i < 8);

    if (flag != 0)
        FUN_060bf39a();
}
