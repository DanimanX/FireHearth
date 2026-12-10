/* ROM 0x0602D42C */
// @func 0x0602D42C DECOMPILED
#include "sh2.h"

#define G_060A4920 (*(u32 *)0x060A4920)
#define G_060A4924 (*(u8  *)0x060A4924)
#define G_0609D158 (*(u32 *)0x0609D158)
#define G_0602D4B0 (*(u16 *)0x0602D4B0)

extern void FUN_060b4954(void);
extern u32 FUN_060b34be(u8 *params);

void FUN_0602d42c(void)
{
    u8 *work_ram;
    u32 const_0x20000000;
    u32 buffer_base;
    u8 *buffer_ptr;
    u8 *second_buffer;
    u8 params[10];
    u8 loop_index;
    u8 result;

    work_ram = (u8 *)G_060A4920;
    if (work_ram != 0) {
        FUN_060b4954();
        return;
    }

    work_ram = 0;
    G_060A4920 = 0;

    const_0x20000000 = 0x20000000;
    buffer_base = G_0609D158;
    buffer_ptr = (u8 *)(buffer_base + const_0x20000000 + 8);
    second_buffer = (u8 *)(buffer_base + const_0x20000000);

    *buffer_ptr = 0;
    *(buffer_ptr + 9) = 0;
    *(second_buffer + 10) = 1;

    params[0] = 6;
    params[1] = 7;
    params[2] = 0;
    *(u16 *)(params + 4) = G_0602D4B0;
    params[6] = 2;
    params[7] = 0;
    params[8] = 2;
    params[9] = 0;

    result = 1;
    for (loop_index = 0; loop_index < 100; loop_index++) {
        if (FUN_060b34be(params) != 0) {
            result = 1;
            break;
        }
    }

    G_060A4924 = result;
}
