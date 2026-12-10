/* ROM 0x060BC9E0 */
// @func 0x060BC9E0 DECOMPILED
#include "sh2.h"

extern void FUN_060bd498(u32 *stack_frame);

#define G_060C47F8 (*(u32 *)0x060C47F8)
#define G_060BCA56 (*(u16 *)0x060BCA56)
#define G_060BCA58 (*(u16 *)0x060BCA58)

/* Validates a packet header and stores parsed fields into the high work RAM context. */
void FUN_060bc9e0(u32 *high_work_ram, u32 field_24, u32 arg_c, u16 arg_e, u16 arg_10, u32 arg_12)
{
    u32 *context;
    u32 *status_ptr;
    u32 *field_e_ptr;
    u32 *field_10_ptr;

    context = (u32 *)G_060C47F8;

    if (*(u8 *)((u8 *)context + 24) != 1) {
        if (*(u8 *)((u8 *)context + 24) == 1) {
            goto process;
        }
        return;
    }

process:
    status_ptr = (u32 *)((u32)G_060BCA56 + (u32)context);
    if (*status_ptr != 0) {
        return;
    }

    if (arg_c == 0x00FFFFFFu) {
        field_e_ptr = (u32 *)((u32)G_060BCA56 + (u32)context);
        *field_e_ptr = 3;
    } else {
        field_10_ptr = (u32 *)((u32)G_060BCA56 + (u32)context);
        *field_10_ptr = 1;
    }

    field_e_ptr = (u32 *)((u32)G_060BCA58 + (u32)context);
    *field_e_ptr = (u32)(s16)arg_e;

    field_10_ptr = (u32 *)((u32)G_060BCA58 + (u32)context + 2);
    *field_10_ptr = (u32)(s16)arg_10;

    field_e_ptr = (u32 *)((u32)G_060BCA58 + (u32)context + 4);
    *field_e_ptr = arg_12;

    FUN_060bd498((u32 *)0);
}
