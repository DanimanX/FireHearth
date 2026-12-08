/* ROM 0x06045EC2 */
// @func 0x06045EC2 DECOMPILED
#include "sh2.h"

extern void FUN_0600cfd4(u32 obj, u32 arg, u32 a2, u32 a3);
extern void FUN_0600b3e0(u32 p);
extern void FUN_0600c560(u32 obj);

/* Runs the three teardown steps of an object in order:
 *   FUN_0600cfd4(obj, *(u32 *)(obj + 236) << 16, 1, 0)
 *   FUN_0600b3e0(obj + 0x14)
 *   FUN_0600c560(obj)                      (tail call: jmp @r3)
 * The `shll16 r5` sits in the jsr delay slot, i.e. the second argument is
 * the word at obj+236 shifted left by 16. */
void FUN_06045ec2(u8 *obj)
{
    FUN_0600cfd4((u32)obj, *(volatile u32 *)(obj + 236) << 16, 1, 0);
    FUN_0600b3e0((u32)(obj + 0x14));
    FUN_0600c560((u32)obj);
}
