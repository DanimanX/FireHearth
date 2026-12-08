/* ROM 0x06030A7A */
// @func 0x06030A7A DECOMPILED
#include "sh2.h"

extern void FUN_06030d8a(u32 a0, u32 a1, s32 value);

/* Halfword table in High Work RAM, indexed row*4 + column. */
#define TAB_0606C970 ((const u16 *)0x0606C970)

/* Looks up a signed halfword at TAB[i * 8 + j * 2] and tail-jumps to
 * FUN_06030d8a with it.  Both indices are truncated to 16 bits first (the
 * original stores/reloads them through the stack with `mov.w`), so they are
 * treated as unsigned here; `mov.w @r6,r6` sign-extends the table entry. */
void FUN_06030a7a(u32 a0, u32 a1, s16 i, s16 j)
{
    FUN_06030d8a(a0, a1, (s32)(s16)TAB_0606C970[(u16)i * 4 + (u16)j]);
}
