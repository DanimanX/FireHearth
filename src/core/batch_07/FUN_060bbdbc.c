/* ROM 0x060BBDBC */
// @func 0x060BBDBC DECOMPILED
#include "sh2.h"

/* Registers request o[1] with FUN_060bc7be (r4 = o[1], r5 = 0, r6 = 0xFFFF,
 * the same triple FUN_060bc3e0 passes) and then tail-calls the argument-free
 * event wait FUN_060bce2a. FUN_060bce2a takes no arguments: its first
 * instruction overwrites r4 with the literal 0x00030000, which is why no
 * argument is visible in the registers at the `jmp`. The object pointer is
 * spilled at entry but never reloaded. */
extern s32 FUN_060bc7be(u32 a0, u32 a1, u32 a2);
extern void FUN_060bce2a(void);

void FUN_060bbdbc(u32 *o)
{
    FUN_060bc7be(o[1], 0, 0x0000FFFF);
    FUN_060bce2a();
}
