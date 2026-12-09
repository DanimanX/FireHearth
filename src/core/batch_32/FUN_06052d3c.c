/* ROM 0x06052D3C */
// @func 0x06052D3C DECOMPILED
#include "sh2.h"

extern void FUN_06007f60(void *obj);
extern void FUN_06055c34(void *obj, void *arg1, u16 arg2, void *arg3);
extern void FUN_0600c108(void *obj, void *arg1);
extern void FUN_0600c100(void *obj, void *arg1);
extern void FUN_06007ba2(void *obj, u32 arg1);
extern void FUN_0600b07c(void *obj, void *arg1, u16 arg2, void *arg3, u16 arg4, u32 arg5, u32 arg6, u32 arg7);
extern void FUN_0602c84c(void *obj, void *arg1, u32 arg2, u16 arg3, u16 arg4, u32 arg5, u32 arg6);

#define G_06052E36 (*(u16 *)0x06052E36)
#define G_06052E38 (*(u16 *)0x06052E38)
#define G_06052E3A (*(u16 *)0x06052E3A)
#define G_06052E3C (*(u16 *)0x06052E3C)
#define G_06052E3E (*(u16 *)0x06052E3E)
#define G_06052E40 (*(u16 *)0x06052E40)
#define G_06052E42 (*(u16 *)0x06052E42)
#define G_06052E44 (*(u16 *)0x06052E44)
#define G_06052E46 (*(u16 *)0x06052E46)
#define G_06052E48 (*(u16 *)0x06052E48)
#define G_06052E4C (*(u32 *)0x06052E4C)
#define G_06052E50 (*(u32 *)0x06052E50)
#define G_06052E54 (*(u32 *)0x06052E54)
#define G_06052E58 (*(u32 *)0x06052E58)
#define G_06052E5C (*(u32 *)0x06052E5C)
#define G_06052E60 (*(u32 *)0x06052E60)
#define G_06052E64 (*(u32 *)0x06052E64)
#define G_06052E68 (*(u32 *)0x06052E68)
#define G_06052E6C (*(u32 *)0x06052E6C)

void FUN_06052d3c(void *obj)
{
    u32 *high_work_ram;
    u32 *vtable_ptr;
    u32 *temp;
    u32 shifted_val;
    u32 *dest;

    *(u32 *)obj = 0;
    *(u8 *)((u8 *)obj + 112 + 4) = 4;

    FUN_06007f60(obj);

    high_work_ram = (u32 *)G_06052E50;
    *(u32 *)obj = (u32)high_work_ram;

    FUN_06055c34(obj, (void *)((u8 *)obj + 20), G_06052E36, (void *)((u8 *)obj + 20));

    *(u8 *)((u8 *)obj + 24) = 3;
    *(u16 *)((u8 *)obj + 76) = 4;
    *(u32 *)((u8 *)obj + G_06052E38) = (u32)obj;
    *(u32 *)((u8 *)obj + G_06052E38) = (u32)obj;
    *(u8 *)((u8 *)obj + G_06052E38 - 97) = 1;

    temp = (u32 *)((u8 *)obj + G_06052E38 - 108);
    *(u16 *)temp = *(u16 *)temp | 64;

    FUN_0600c108(obj, (void *)((u8 *)obj + G_06052E38 + 48));

    *(u32 *)((u8 *)obj + G_06052E3C) = *(u32 *)((u8 *)obj + G_06052E3C + 4);

    FUN_0600c100(obj, (void *)((u8 *)obj + 20));

    *(u32 *)((u8 *)obj + G_06052E3E) = *(u32 *)((u8 *)obj + G_06052E3C + 4);

    shifted_val = (u32)(*(u8 *)((u8 *)obj + G_06052E3E - 114)) << 2;
    FUN_06007ba2(obj, shifted_val << 2);

    dest = (u32 *)((u8 *)obj + G_06052E40);
    *dest = (u32)G_06052E44;

    FUN_0600b07c(obj, (void *)((u8 *)obj + 20), G_06052E42, obj, G_06052E44, 0, 0, (u32)G_06052E64);

    *(u16 *)((u8 *)obj + G_06052E42) = 0;
    *(u16 *)((u8 *)obj + G_06052E42 + 14) = 1;
    *(u16 *)((u8 *)obj + G_06052E42 + 16) = 0;

    *(u16 *)((u8 *)obj + G_06052E46) = 32;

    FUN_0602c84c(obj, (void *)((u8 *)obj + G_06052E48), 0, 4, 124, 0, 0);

    *(u32 *)((u8 *)obj + G_06052E48) = (u32)G_06052E48;
    *(u8 *)((u8 *)obj + 12) = 6;
}
