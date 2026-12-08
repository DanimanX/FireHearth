/* ROM 0x060B7A5E */
// @func 0x060B7A5E DECOMPILED
#include "sh2.h"

/* Builds an 8-byte stack buffer and hands it, together with the flag 1 and the
 * two incoming arguments, to FUN_060b7a70 (see
 * work/decomp/060b7a70_FUN_060b7a70.c: (value, value, buffer, flag)).  The
 * callee's r0 is passed straight back, so this is a value-returning
 * forwarder. */
extern u32 FUN_060b7a70(u32 a, u32 b, void *buf, u32 flag);

u32 FUN_060b7a5e(u32 a, u32 b)
{
    u32 buf[2];

    return FUN_060b7a70(a, b, buf, 1);
}
