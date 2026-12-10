/* ROM 0x060B9A62 */
// @func 0x060B9A62 DECOMPILED
#include "sh2.h"

extern void FUN_060b9a18(void);
extern void FUN_06055958(u32, u32, u32, u32);
extern void FUN_06055a0c(u32, u32, u32, u32);
extern void FUN_06055ab4(u32, u32, u32, u32);
extern void FUN_06055b7c(u32, u32, u32, u32);

#define G_060B9B34 (*(u16 *)0x060B9B34)
#define G_060B9B36 (*(u16 *)0x060B9B36)
#define G_060B9B3C (*(u32 *)0x060B9B3C)
#define G_060B9B40 (*(u32 *)0x060B9B40)
#define G_060B9B44 (*(u32 *)0x060B9B44)
#define G_060B9B48 (*(u32 *)0x060B9B48)

void FUN_060b9a62(u32 *p_descriptor)
{
    u32 *base;
    s32 command;
    s32 result;
    u32 offset_a;
    u32 offset_b;
    u32 stride;
    u32 product;
    u32 accumulator;
    u32 final_offset;

    base = (u32 *)(*p_descriptor + 52);
    command = *(s32 *)(base + 4);

    result = 0;

    if (command == -1 || command == 0) {
        result = -1;
    } else if (command == 1) {
        result = 0;
    } else if (command >= 2 && command <= 5) {
        FUN_060b9a18();
        result = 0;
    } else {
        result = 0;
    }

    offset_a = (G_060B9B34 + *(u16 *)(base + 0)) << 12;
    offset_b = *(u32 *)(base + G_060B9B36);

    ((void (*)(u32, u32, u32, u32))G_060B9B3C)(offset_a, result, offset_b, offset_b);

    stride = *(u32 *)(base + 124);
    product = offset_b * stride;
    accumulator = (u32)(product >> 32);
    offset_a = offset_a + accumulator;
    ((void (*)(u32, u32, u32, u32))G_060B9B40)(offset_a, offset_b, offset_b, offset_b);

    accumulator = offset_b;
    product = offset_b * accumulator;
    offset_a = offset_a + (u32)(product >> 32);
    ((void (*)(u32, u32, u32, u32))G_060B9B48)(offset_a, offset_b, offset_b, offset_b);

    accumulator = offset_b;
    product = offset_b * accumulator;
    offset_a = offset_a + (u32)(product >> 32);
    ((void (*)(u32, u32, u32, u32))G_060B9B44)(offset_a, offset_b, offset_b, offset_b);

    accumulator = offset_b;
    product = offset_b * accumulator;
    offset_a = offset_a + (u32)(product >> 32);
    ((void (*)(u32, u32, u32, u32))G_060B9B40)(offset_a, (u32)(product >> 32), offset_b, offset_b);

    final_offset = offset_a + offset_b;
    final_offset = final_offset & -4;
}
