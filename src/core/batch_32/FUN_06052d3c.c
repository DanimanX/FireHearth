/* ROM 0x06052D3C */
// @func 0x06052D3C DECOMPILED
#include "sh2.h"

extern u8 *FUN_06007f60(void *obj);
extern u32 *FUN_0600c108(void *arg0);
extern u32 *FUN_0600c100(void *arg0);
extern u32 FUN_06007ba2(s32 index);
extern void FUN_0600b07c(void *p, u16 a, u16 b, u32 c, u32 d);
extern u32 FUN_0602c84c(u32 a0, u32 a1, u32 a2);

typedef struct {
    u32 w[54];
} Record216;

void FUN_06052d3c(u8 *obj)
{
    u8 *child;

    *(u32 *)(obj + 112) = 0;
    *(u8 *)(obj + 138) = 4;

    child = FUN_06007f60(obj);

    *(u32 *)child = 0x06052F0Au;
    *(Record216 *)(child + 20) = *(const Record216 *)(obj + 20);

    *(u8 *)(child + 24) = 3;
    *(u16 *)(child + 76) = 4;
    *(u32 *)(child + 236) = (u32)obj;
    *(u32 *)(obj + 236) = (u32)child;
    *(u8 *)(child + 139) = 1;
    *(u16 *)(child + 128) |= 64;
    *(u32 *)(child + 176) = 3276;

    *(u32 *)(child + 244) = FUN_0600c108(child + 20)[1];
    *(u32 *)(child + 248) = FUN_0600c100(child + 20)[1];
    *(u32 *)(child + 252) = FUN_06007ba2((s32)(*(s8 *)(child + 134)) << 4);

    *(u16 *)(child + 242) = 0;
    *(u16 *)(child + 256) = 1;
    *(u16 *)(child + 258) = 0;
    FUN_0600b07c(obj + 20, 512, 0, 0x06083262u, 0x06083262u);

    *(u16 *)(obj + 240) = 32;
    *(u32 *)(obj + 268) = FUN_0602c84c(4, 124, 0);
    *(u8 *)(obj + 12) = 6;
}
