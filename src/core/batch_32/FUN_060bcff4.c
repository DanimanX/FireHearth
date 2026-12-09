/* ROM 0x060BCFF4 */
// @func 0x060BCFF4 DECOMPILED
#include "sh2.h"

#define G_060BD058 (*(u32 *)0x060BD058)
#define G_060BD054 (*(u16 *)0x060BD054)
#define G_060BD056 (*(u16 *)0x060BD056)
#define G_060BD05C (*(u32 *)0x060BD05C)

extern void FUN_060be100(u32 *param);
extern void FUN_060bd8ba(void);
extern void FUN_060bd810(u32 count);

void FUN_060bcff4(u32 *counter_ptr)
{
    u32 *high_work_ram;
    u32 state_value;
    u32 *state_addr;
    u32 incremented;

    high_work_ram = (u32 *)G_060BD058;
    state_addr = (u32 *)((u8 *)high_work_ram + G_060BD054);
    state_value = *state_addr;

    if (state_value == 1) {
        u32 *offset_base;
        u32 offset;

        offset_base = (u32 *)G_060BD058;
        offset = G_060BD056;
        FUN_060be100((u32 *)((u8 *)offset_base + offset));

        incremented = *counter_ptr + 1;
        *counter_ptr = incremented;

        if (incremented == 0) {
            u32 *ram_base;
            u32 *ram_state_addr;

            ram_base = (u32 *)G_060BD058;
            ram_state_addr = (u32 *)((u8 *)ram_base + G_060BD054);
            *ram_state_addr = 2;
        }

        FUN_060bd8ba();
    }

    high_work_ram = (u32 *)G_060BD058;
    state_addr = (u32 *)((u8 *)high_work_ram + G_060BD054);
    state_value = *state_addr;

    if (state_value == 2) {
        FUN_060bd810(64);

        if (state_value != 0) {
            u32 *ram_base;
            u32 *ram_state_addr;

            ram_base = (u32 *)G_060BD058;
            ram_state_addr = (u32 *)((u8 *)ram_base + G_060BD054);
            *ram_state_addr = 0;
        }
    }
}
