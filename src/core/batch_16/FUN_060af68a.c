/* ROM 0x060AF68A */
// @func 0x060AF68A DECOMPILED
#include "sh2.h"

extern void FUN_060af3b2(u32, u32, u32, u32, u32);

/* Forwards the halfword argument to FUN_060af3b2 and echoes it back.
 *   r4 = the argument (`mov.w r4,@r15`, later `mov.w @(4,r15),r0`)
 *   r5 = r6 = 0 (`mov #0,r6` before the prologue, `mov r6,r5` in the delay)
 *   pool[0x0600AF8AC] = 0x0000FFFF  added to both halfwords below
 *   pool[0x0600AF8B0] = 0x060C3BCA  halfword -> r2, then `add r3,r2`
 *   pool[0x0600AF8B4] = 0x060C3BC6  halfword -> r7, then `add r3,r7`
 *   pool[0x0600AF8B8] = 0x060AF3B2
 *   pool[0x0600AF8BC] = 0x060C3C5C  receives the argument again
 * `mov.l r2,@-r15` pushes r2 before the `jsr`, i.e. r2 is the fifth argument;
 * r7 is set up as the fourth.  The `mov.l @(4,r15)` reload after the push
 * reads the spilled argument.  r0 is never written for a return value. */
#define G_060C3BC6 (*(u16 *)0x060C3BC6)
#define G_060C3BCA (*(u16 *)0x060C3BCA)
#define G_060C3C5C (*(u16 *)0x060C3C5C)

void FUN_060af68a(u16 value)
{
    u32 fifth = (u32)G_060C3BCA + 0xFFFF;
    u32 fourth = (u32)G_060C3BC6 + 0xFFFF;

    FUN_060af3b2((u32)value, 0, 0, fourth, fifth);
    G_060C3C5C = value;
}
