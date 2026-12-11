/* Translation unit tu_06024e3e (0x06024E3E..0x0602559E, 1888 bytes) */
#include "sh2.h"

extern void FUN_0601dc50(u8 *obj, u32 value);
extern void FUN_0602345a(u8 *obj);
extern void FUN_0600affc(u8 *obj, u32 value);
extern void FUN_0600b006(u8 *obj, u32 value);

#define G_0609AC44 (*(u32 *)0x0609AC44)

typedef struct {
    u8 pad[108];
    u16 flags;
} Sub_06024e3e;

typedef struct {
    u8 pad[20];
    Sub_06024e3e sub;
} Obj_06024e3e;

/* @func 0x06024E3E DECOMPILED */
void FUN_06024e3e(Obj_06024e3e *obj)
{
    G_0609AC44 = (u32)obj;

    FUN_0601dc50((u8 *)obj, 0);
    FUN_0602345a((u8 *)&obj->sub);

    obj->sub.flags |= 1;
    obj->sub.flags |= 4;

    FUN_0600affc((u8 *)&obj->sub, 0x0605EC44u);
    FUN_0600b006((u8 *)&obj->sub, 0x060A78E0u);
}

/* @func 0x06024E86 DECOMPILED */
void FUN_06024e86(Obj_06024e3e *obj)
{
    FUN_0600b006((u8 *)&obj->sub, 0x060A78F0u);
}

/* @func 0x06024E94 DECOMPILED */
void FUN_06024e94(Obj_06024e3e *obj)
{
    FUN_0600b006((u8 *)&obj->sub, 0x060A78E0u);
}
