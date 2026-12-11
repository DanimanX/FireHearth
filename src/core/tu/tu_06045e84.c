/* Translation unit tu_06045e84 (0x06045E84..0x06046CEA) */
#include "sh2.h"

extern s8 FUN_0600c4d8(u32 obj, s16 mode, u32 val);
extern void FUN_0600cfd4(u32 obj, u32 arg, u32 a2, u32 a3);
extern void FUN_0600b3e0(u32 p);
extern void FUN_0600c560(u32 obj);

/* @func 0x06045E84 DECOMPILED */
s32 FUN_06045e84(u8 *obj, u8 slot)
{
    if (FUN_0600c4d8((u32)obj, *(s16 *)(0x06058150 + ((u32)slot << 1)),
                     *(u32 *)(obj + 0xEC)) == 0) {
        obj[24] = slot;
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
