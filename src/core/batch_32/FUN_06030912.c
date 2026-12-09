/* ROM 0x06030912 */
// @func 0x06030912 DECOMPILED
#include "sh2.h"

extern void FUN_06030d8a(u32 offset, u32 size, u32 id);

/* Registers six entries: each call passes an offset, a size and an id. */
void FUN_06030912(void)
{
    FUN_06030d8a(0, 28, 28);
    FUN_06030d8a(8, 52, 29);
    FUN_06030d8a(24, 60, 30);
    FUN_06030d8a(48, 12, 31);
    FUN_06030d8a(48, 36, 32);
    FUN_06030d8a(72, 12, 33);
}
