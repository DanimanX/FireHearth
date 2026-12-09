/* ROM 0x060BB3AC */
// @func 0x060BB3AC DECOMPILED
#include "sh2.h"

#define HIGH_WORK_RAM (*(u32 *)0x060C46C8)
#define POOL_060BB440 (*(u32 *)0x060BB440)
#define POOL_060BB444 (*(u32 *)0x060BB444)
#define OFFSET_060BB43A (*(u16 *)0x060BB43A)
#define OFFSET_060BB43C (*(u16 *)0x060BB43C)

extern u32 FUN_060bc0fc(u32 param);

u32 FUN_060bb3ac(u32 *arg_ptr)
{
    u32 work_base;
    u32 *target;
    u32 offset_a;
    u32 offset_b;
    u32 result;
    u32 saved_arg;

    work_base = POOL_060BB440;
    target = (u32 *)(work_base + OFFSET_060BB43A);
    offset_a = OFFSET_060BB43A;

    /* Clear bit 1 of the word at work_base + offset_a */
    *target = *target & 0xFFFFFFFD;

    /* Call FUN_060bc0fc with work_base + offset_b */
    offset_b = OFFSET_060BB43C;
    result = FUN_060bc0fc(work_base + offset_b);

    saved_arg = *arg_ptr;

    if (result >= 0) {
        /* result >= 0: set bit 0 of the word at work_base + offset_a */
        offset_a = OFFSET_060BB43A;
        target = (u32 *)(work_base + offset_a);
        *target = (*target | 1);
    }

    /* Switch on result code */
    if (result == (u32)(-16)) return (u32)(-25);
    if (result == (u32)(-15)) return (u32)(-3);
    if (result == (u32)(-14)) return (u32)(-2);
    if (result == (u32)(-13)) return (u32)(-23);
    if (result == 0)          return 0;
    return (u32)(-1);
}
