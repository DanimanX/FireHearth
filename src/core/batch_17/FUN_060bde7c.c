/* ROM 0x060BDE7C */
// @func 0x060BDE7C DECOMPILED
#include "sh2.h"

extern void FUN_060b7a48(u8 *);
extern void FUN_060b7a5e(u32);

/* Builds a three-byte command record on the stack and submits it:
 * 0x060B7A48 clears the 8-byte tail at sp+8, then the record is filled with
 * 96, the low byte of arg1 and the low byte of arg2 (`extu.b` on both), and
 * FUN_060b7a5e is invoked with the command byte 64. arg1 and arg2 themselves
 * are spilled at sp+4 and sp+0 first. */
void FUN_060bde7c(u32 a, u32 b)
{
    u8 tmp[16];

    *(vu32 *)(tmp + 4) = a;
    *(vu32 *)tmp = b;

    FUN_060b7a48(tmp + 8);

    tmp[8] = 96;
    tmp[9] = (u8)a;
    tmp[10] = (u8)b;

    FUN_060b7a5e(64);
}
