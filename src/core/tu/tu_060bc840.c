/* Translation unit tu_060bc840 (0x060BC840..0x060BCA64, 548 bytes) */
#include "sh2.h"

#define G_060C47F8 (*(volatile u32 *)0x060C47F8)
#define G_060BCA56 (*(u16 *)0x060BCA56)
#define G_060BCA58 (*(u16 *)0x060BCA58)

extern s32 FUN_060b242e(u8 *);
extern void FUN_060b23e4(u32);
extern u32 FUN_060b780e(void);
extern void FUN_060b285a(u32 *);
extern void FUN_060bd8f4(void);
extern void FUN_060bd498(u32 *stack_frame);

/* @func 0x060BC840 DECOMPILED */
/* Null-guarded teardown: when the argument survives FUN_060b242e it is
 * released with FUN_060b23e4. FUN_060b780e then yields a status word (r13)
 * that is both the return value and the source of the bit-32 test.
 *
 * The extra work happens only when the object's type nibble (byte 0 & 15) is
 * 10 and bit 5 of the status is clear: a zero word is pushed and handed to
 * FUN_060b285a, and FUN_060bd8f4 runs twice (two `jsr` at 0x060BC884 and
 * 0x060BC88A, both with nop delay slots). */
u32 FUN_060bc840(u8 *p)
{
    u32 st;

    if (p != 0) {
        if (FUN_060b242e(p) != 0)
            FUN_060b23e4((u32)p);
    }

    st = FUN_060b780e();

    if (((u8)*p & 15) == 10 && ((u16)st & 32) == 0) {
        u32 zero;

        zero = 0;
        FUN_060b285a(&zero);
        FUN_060bd8f4();
        FUN_060bd8f4();
    }

    return st;
}

/* @func 0x060BC89C DECOMPILED */
/* Validates a handle against the active context at 0x060C47F8, queries the
 * status block via FUN_060bc840, and invokes FUN_060b285a on success. */
s32 FUN_060bc89c(u32 arg0, u32 expected)
{
    u8 status[12];
    u32 ctx;
    u16 flags;

    ctx = G_060C47F8;
    if (expected != *(volatile u32 *)(ctx + 56)) {
        return -9;
    }

    flags = (u16)FUN_060bc840(status);
    if ((flags & 0x20U) != 0) {
        return -13;
    }

    if ((status[0] & 0x0FU) == 7U) {
        return -14;
    }

    FUN_060b285a((u32 *)arg0);
    return 0;
}

/* @func 0x060BC9E0 DECOMPILED */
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
