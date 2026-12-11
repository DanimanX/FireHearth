/* Translation unit tu_060bc840 (0x060BC840..0x060BCA64, 548 bytes) */
#include "sh2.h"

typedef struct {
    s8 f00[24];
    s8 f18[32];
    u32 f38;
    u8 pad3c[864 - 60];
    u32 f360;
    s16 f364;
    s16 f366;
    u32 f368;
} T_060C47F8;

#define G_060C47F8 (*(T_060C47F8 * volatile *)0x060C47F8)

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
    u32 zero[2];

    if (p != 0) {
        s32 ok = FUN_060b242e(p);
        if (ok != 0)
            FUN_060b23e4((u32)p);
    }

    st = FUN_060b780e();

    if (((u8)*p & 15) == 10 && ((u16)st & 32) == 0) {
        zero[0] = 0;
        FUN_060b285a(zero);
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
    T_060C47F8 *ctx;
    u16 flags;

    ctx = G_060C47F8;
    if (expected != ctx->f38) {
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
s32 FUN_060bc9e0(u32 arg0, s32 arg1, u32 arg2)
{
    u32 local;

    if (G_060C47F8->f18[arg1] != 1 || G_060C47F8->f00[arg1] != 1) {
        return -5;
    }

    if (G_060C47F8->f360 != 0) {
        return -1;
    }

    if (arg0 == 0x00FFFFFFu) {
        G_060C47F8->f360 = 3;
    } else {
        G_060C47F8->f360 = 1;
    }

    G_060C47F8->f364 = (s16)arg0;
    G_060C47F8->f366 = (s16)arg1;
    G_060C47F8->f368 = arg2;

    FUN_060bd498(&local);
    return 0;
}
