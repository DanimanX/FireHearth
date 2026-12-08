/* ROM 0x0603F2D4 */
// @func 0x0603F2D4 DECOMPILED
#include "sh2.h"

extern void FUN_060acb08(u32, u32, u32, u32, u32);
extern void FUN_06055f78(u32, u32, u32);

/* o = *(u32 *)0x06074888 points at a record: the word at o+2 scales the
 * payload that starts at o+16, so the payload end is o+16+2*count. That end
 * is sent as the 5th argument of FUN_060acb08 (8, 0, 0x100, o+16, end --
 * 0x100 is the `mov.w` pool at 0x0603F3C8) and as the source of the first
 * FUN_06055f78 copy from 0x25C00200 with the length at o+12. The second copy
 * is the constant block at 0x0607489C, 0xA0 bytes (`mov.w` pool at
 * 0x0603F3CA), to 0x25C00000; it is the `jmp @r2` tail. */
void FUN_0603f2d4(void)
{
    u32 o = *(vu32 *)0x06074888;
    u32 base = o + 16;
    u32 end = base + 2 * (u32)*(volatile u16 *)(o + 2);

    FUN_060acb08(8, 0, 0x100, base, end);
    FUN_06055f78(0x25C00200, end, *(vu32 *)(o + 12));
    FUN_06055f78(0x25C00000, 0x0607489C, 0xA0);
}
