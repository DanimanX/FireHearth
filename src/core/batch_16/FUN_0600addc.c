/* ROM 0x0600ADDC */
// @func 0x0600ADDC DECOMPILED
#include "sh2.h"

/* Four calls through pointers kept in low High Work RAM (the boot code
 * installs BIOS/SDK entry points there):
 *   pool[0x0600AE64] = 0x06000344  hold the pointer used by calls 1 and 4
 *   pool[0x0600AE68] = 0x06000304  call 2 (result stored at 0x0609AA88)
 *   pool[0x0600AE70] = 0x06000300  call 3
 *   pool[0x0600AE6C] = 0x0609AA88  destination of call 2's result
 *   pool[0x0600AE3C] (16-bit) = 0x2000, passed in r5 to call 1
 *   pool[0x0600AE3E] (16-bit) = 0xDFFF, passed in r4 to call 4 with r5 = 0
 * The argument arrives in r4, is spilled to the frame and reloaded as r5 for
 * call 3.  r0 is never set by this routine before the tail call, so nothing
 * is returned; the tail `jmp @r3` has no r4/r5 of its own beyond the two
 * constants.  The number of arguments each callee takes cannot be recovered
 * from this listing, so each call is written with the registers the ROM sets
 * at that point. */
#define G_06000300 (*(u32 *)0x06000300)
#define G_06000304 (*(u32 *)0x06000304)
#define G_06000344 (*(u32 *)0x06000344)
#define G_0609AA88 (*(u32 *)0x0609AA88)

void FUN_0600addc(u32 arg)
{
    ((void (*)(s32, s32))G_06000344)(-1, (s32)sh2_rd16(0x0600AE3C));
    G_0609AA88 = ((u32 (*)(s32))G_06000304)(77);
    ((void (*)(s32, s32))G_06000300)(77, (s32)arg);
    ((void (*)(s32, s32))G_06000344)((s32)sh2_rd16(0x0600AE3E), 0);
}
