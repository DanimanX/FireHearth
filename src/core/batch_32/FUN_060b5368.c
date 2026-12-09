/* ROM 0x060B5368 */
// @func 0x060B5368 DECOMPILED
#include "sh2.h"

#define G_060B53F8 (*(u32 *)0x060B53F8)
#define G_060B53EE (*(u16 *)0x060B53EE)
#define G_060B53F0 (*(u16 *)0x060B53F0)
#define G_060B53F2 (*(u16 *)0x060B53F2)
#define G_060B53F4 (*(u16 *)0x060B53F4)
#define G_060B53F6 (*(u16 *)0x060B53F6)

extern void FUN_060b5350(u32 value);

void FUN_060b5368(u32 input_value)
{
    u32 *work_ram_base;
    u32 *base_ptr;
    u32 *ptr;
    u32 offset;
    u32 counter;
    u32 i;

    work_ram_base = (u32 *)G_060B53F8;

    /* Store input_value at the first word of work RAM */
    base_ptr = *(u32 **)work_ram_base;
    *base_ptr = input_value;

    FUN_060b5350(input_value);

    /* Zero out multiple fields in the work RAM structure */
    base_ptr = *(u32 **)work_ram_base;
    offset = G_060B53EE;
    *(u32 *)((u8 *)base_ptr + offset) = 0;

    offset += 32;
    base_ptr = *(u32 **)work_ram_base;
    ptr = base_ptr;
    *(u32 *)((u8 *)ptr + offset) = 0;

    offset -= 12;
    *(u32 *)((u8 *)ptr + offset) = 0;

    offset += 8;
    base_ptr = *(u32 **)work_ram_base;
    ptr = base_ptr;
    *(u32 *)((u8 *)ptr + offset) = 0;

    offset -= 4;
    *(u32 *)((u8 *)ptr + offset) = 0;

    offset += 12;
    base_ptr = *(u32 **)work_ram_base;
    *(u32 *)((u8 *)base_ptr + offset) = 0;

    base_ptr = *(u32 **)work_ram_base;
    offset += 12;
    *(u32 *)((u8 *)base_ptr + offset) = 0;

    /* Fill array with input_value while counter < input_value */
    base_ptr = *(u32 **)work_ram_base;
    offset = G_060B53F0;
    ptr = (u32 *)((u8 *)base_ptr + offset);
    counter = 0;
    do {
        *ptr = counter;
        offset = G_060B53F2;
        ptr = (u32 *)((u8 *)ptr + offset);
        counter++;
    } while ((s32)counter < (s32)input_value);

    /* Write structure at second location */
    base_ptr = *(u32 **)work_ram_base;
    offset = G_060B53F4;
    ptr = (u32 *)((u8 *)base_ptr + offset);
    i = counter;
    ptr[0] = counter;
    ptr[3] = counter;
    ptr[2] = counter;
    ptr[1] = i;
    ptr[4] = i;

    /* Write structure at third location */
    base_ptr = *(u32 **)work_ram_base;
    offset = G_060B53F6;
    ptr = (u32 *)((u8 *)base_ptr + offset);
    ptr[0] = counter;
    i = counter;
    ptr[3] = counter;
    ptr[2] = counter;
    ptr[1] = counter;
    ptr[4] = i;
}
