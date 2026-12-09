/* ROM 0x060B39A8 */
// @func 0x060B39A8 DECOMPILED
#include "sh2.h"

extern u32 FUN_060b7c68(u32);
extern u32 FUN_060b3b34(u32, u32, u32, u32, u32, u32, u32 *, u32 *);
extern u32 FUN_060b4ae8(u32);
extern u32 FUN_060b51fa(u32, u32);
extern u32 FUN_060b5140(u32, u32);

#define G_060B3AD8 (*(u16 *)0x060B3AD8)
#define G_060B3ADA (*(u16 *)0x060B3ADA)
#define G_060B3ADC (*(u16 *)0x060B3ADC)
#define G_060B3ADE (*(u16 *)0x060B3ADE)
#define G_060B3AE0 (*(u16 *)0x060B3AE0)
#define G_060B3AE2 (*(u16 *)0x060B3AE2)
#define G_060B3AE4 (*(u16 *)0x060B3AE4)
#define G_060B3AE6 (*(u16 *)0x060B3AE6)
#define G_060B3AE8 (*(u16 *)0x060B3AE8)
#define G_060B3AEA (*(u16 *)0x060B3AEA)
#define G_060B3AEC (*(u16 *)0x060B3AEC)
#define G_060B3AEE (*(u16 *)0x060B3AEE)

#define HIGH_WORK_RAM_0 ((u32)0x060B3BC0)
#define HIGH_WORK_RAM_1 ((u32)0x060B3BFA)
#define HIGH_WORK_RAM_2 ((u32)0x060B3D6A)
#define HIGH_WORK_RAM_3 ((u32)0x060B3B86)
#define HIGH_WORK_RAM_4 ((u32)0x060B3E0C)

u32 FUN_060b39a8(u32 arg4, u32 arg5)
{
    u32 *desc;
    u32 result;
    u32 *stack_base;
    u32 field_val;
    u32 temp;

    desc = (u32 *)arg4;
    if (arg5 == 0) {
        FUN_060b7c68(arg5);
        return 0;
    }
    if (desc == 0) {
        FUN_060b7c68(arg5);
        return 0;
    }
    if (desc[0] == 0) goto fail;
    temp = desc[1];
    if (temp > 0) goto fail;
    if (desc[2] == 0) goto fail;
    temp = desc[3];
    if (temp > 0) goto fail;
    if (desc[4] == 0) goto fail;
    temp = desc[5];
    if (temp <= 0) goto fail;

    /* Allocate 12 bytes of stack for three fields */
    stack_base = (u32 *)((u8 *)desc + 104);
    stack_base[2] = desc[5];
    stack_base[1] = desc[4];
    stack_base[0] = desc[3];

    result = FUN_060b3b34(arg5, desc[0], desc[1], desc[2],
                          desc[3], desc[4], stack_base, stack_base + 1);
    if (result == 0) {
        return 0;
    }

    /* Populate fields in the allocated structure */
    {
        u32 *base = (u32 *)result;
        base[G_060B3AD8 / 4] = 1;
        base[G_060B3ADA / 4] = HIGH_WORK_RAM_0;
        base[G_060B3ADC / 4] = HIGH_WORK_RAM_1;
        base[G_060B3ADE / 4] = HIGH_WORK_RAM_2;
        base[G_060B3AE0 / 4] = HIGH_WORK_RAM_3;
        base[G_060B3AE2 / 4] = HIGH_WORK_RAM_4;
    }

    FUN_060b4ae8(arg5);

    {
        u32 *base = (u32 *)result;
        base[G_060B3AE4 / 4] = stack_base[0];
        base[G_060B3AE6 / 4] = 0;
        base[G_060B3AE8 / 4] = 0;
        base[G_060B3AEA / 4] = arg5;
        base[G_060B3AEC / 4] = 20;
    }

    {
        u32 *base = (u32 *)result;
        FUN_060b51fa(base[G_060B3AEC / 4], base[G_060B3AEA / 4]);
    }

    {
        u32 *base = (u32 *)result;
        base[G_060B3AEE / 4] = 2;
    }

    {
        u32 *base = (u32 *)result;
        FUN_060b5140(base[G_060B3AEC / 4], base[G_060B3AEA / 4]);
    }

    return result;

fail:
    FUN_060b7c68(arg5);
    return 0;
}
