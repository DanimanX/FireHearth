/* Translation unit tu_06024e3e (0x06024E3E..0x0602559E, 1888 bytes) */
#include "sh2.h"

extern void FUN_0601dc50(u8 *obj, u32 value);
extern void FUN_0602345a(u8 *obj);
extern void FUN_0600affc(u8 *obj, u32 value);
extern void FUN_0600b006(u8 *obj, u32 value);

#define G_0609AC44 (*(u32 *)0x0609AC44)

/* @func 0x06024E3E DECOMPILED */
void FUN_06024e3e(u8 *obj)
{
    G_0609AC44 = (u32)obj;

    FUN_0601dc50(obj, 0);
    FUN_0602345a(obj + 20);

    *(vu16 *)(obj + 20 + 108) |= 1;
    *(vu16 *)(obj + 20 + 108) |= 4;

    FUN_0600affc(obj + 20, 0x0605EC44u);
    FUN_0600b006(obj + 20, 0x060A78E0u);
}

/* @func 0x06024E86 DECOMPILED */
void FUN_06024e86(u8 *obj)
{
    FUN_0600b006(obj + 0x14, 0x060A78F0u);
}

/* @func 0x06024E94 DECOMPILED */
void FUN_06024e94(u8 *obj)
{
    FUN_0600b006(obj + 0x14, 0x060A78E0u);
}
