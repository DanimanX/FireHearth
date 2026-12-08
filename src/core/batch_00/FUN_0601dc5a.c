/* ROM 0x0601DC5A */
// @func 0x0601DC5A DECOMPILED
#include "sh2.h"

/* Indexed byte read: the 16-bit constant at the literal pool slot 0x0601DC64
 * is 0x00E8 (232) and is used as a byte offset from the base in r4.
 *   ROM: 90 03 (mov.w .pool(0x0601DC64),r0) / 00 0b (rts) /
 *        00 4c (mov.b @(r0,r4),r0)
 * The loaded byte is sign-extended into r0, so the result is s8 widened to
 * the 32-bit return register. The load runs in the `rts` delay slot, which is
 * why the access is not qualified `volatile`: GCC only schedules an access
 * there for ordinary memory.
 * The original compiler kept 232 in r0 and used the indexed form; GCC folds
 * the offset into 224 + `mov.b @(8,r0)`, so the codegen differs by one `add`.
 * The identity of the table based at r4 is not recovered - 232 is a byte
 * offset, not an address. */
s32 FUN_0601dc5a(u8 *base)
{
    return (s32)((s8 *)base)[232];
}
