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
    u32 i;
    u32 flag = 0;

    for (i = 0; i < 8; i++) {
        u8 a = G_060C54C4[i];
        u8 b = G_25A000A0[G_25A00404 + i * 2];

        if (a != b) {
            G_060C54C4[i] = G_25A000A0[G_25A00404 + i * 2];
            flag |= G_060C56FC[i];
        }
    }

    if ((u8)flag != 0)
        FUN_060bf39a();
}
