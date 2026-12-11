/* Translation unit tu_060ad124 (0x060AD124..0x060AD1C0, 156 bytes) */
#include "sh2.h"

#define G_060C3570 ((volatile u32 *)0x060C3570)
#define G_060C3590 (*(volatile u32 *)0x060C3590)
#define G_060C35BC (*(volatile u8 *)0x060C35BC)
#define G_060C263A (*(u16 *)0x060C263A)

extern void FUN_060addf0(void);
extern void FUN_060ae360(void);
extern void FUN_060ae43c(void);
extern void FUN_060ae4cc(void);
extern void FUN_060ae5a8(void);
extern void FUN_060ae664(void);

/* @func 0x060AD124 DECOMPILED */
void FUN_060ad124(void)
{
    u8 i;

    FUN_060addf0();
    FUN_060ae360();
    FUN_060ae43c();
    FUN_060ae4cc();
    FUN_060ae5a8();
    FUN_060ae664();

    for (i = 0; i < 8; i++)
        G_060C3570[i] = 0;

    G_060C3590 = 0;
    G_060C35BC = 0;
}

/* @func 0x060AD176 DECOMPILED */
s32 FUN_060ad176(void)
{
    return (s32)(G_060C263A & 0x3000) >> 12;
}
