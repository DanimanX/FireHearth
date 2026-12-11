/* Translation unit tu_06045e84 (0x06045E84..0x06046CEA) */
#include "sh2.h"

#define FUN_0600c4d8 ((s8 (*)(u32, s16, u32))0x0600C4D8)
#define FUN_0600cfd4 ((void (*)(u32, u32, u32, u32))0x0600CFD4)
#define FUN_0600b3e0 ((void (*)(u32))0x0600B3E0)
#define FUN_0600c560 ((void (*)(u32))0x0600C560)

typedef struct {
    u8 pad0[24];
    u8 f18;
    u8 pad1[0xEC - 25];
    u32 fEC;
} Obj_06045E84;

/* @func 0x06045E84 MATCHING */
s32 FUN_06045e84(Obj_06045E84 *obj, u8 slot)
{
    if (FUN_0600c4d8((u32)obj, *(s16 *)(0x06058150 + ((u32)slot << 1)),
                     obj->fEC) == 0) {
        obj->f18 = slot;
        return 0;
    }
    return 1;
}

/* @func 0x06045EC2 DECOMPILED */
void FUN_06045ec2(u32 obj)
{
    FUN_0600cfd4(obj, *(u32 *)(obj + 236) << 16, 1, 0);
    FUN_0600b3e0(obj + 0x14);
    FUN_0600c560(obj);
}
