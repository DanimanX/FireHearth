/* ROM 0x06040238 */
// @func 0x06040238 DECOMPILED
#include "sh2.h"

/* Byte flag in work RAM; meaning unknown. */
#define G_0607A87D (*(volatile u8 *)0x0607A87D)

extern void FUN_0604020a(u32);

/* Runs the per-object step FUN_0604020a(obj), zeroes the word at +0x14,
 * integrates the delta at +0x1e into +0x16 and clears the global flag. */
void FUN_06040238(u8 *obj)
{
    FUN_0604020a((u32)obj);
    *(volatile u16 *)(obj + 0x14) = 0;
    *(volatile s16 *)(obj + 0x16) =
        (s16)(*(volatile s16 *)(obj + 0x16) + *(volatile s16 *)(obj + 0x1e));
    G_0607A87D = 0;
}
