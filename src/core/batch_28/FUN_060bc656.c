/* ROM 0x060BC656 */
// @func 0x060BC656 DECOMPILED
#include "sh2.h"

/* Guarded hand-off on a device channel.
 *
 * The word at 0x060C47F8 is a pointer; its +56 field must equal the second
 * argument, otherwise -9 is returned.  FUN_060bc840(buffer) then fills the
 * 12-byte buffer that the 16-byte frame leaves at r15+4 and returns a status
 * whose low half is examined: bit 5 set means -13, and the low nibble of
 * buffer[0] being 7 means -14.  Only when bit 5 is clear and the nibble is
 * not 7 does the routine call FUN_060b7814(0xFFEF) - the constant is the pool
 * word at 0x060BC714 - then FUN_060b279c(first argument), and return 0. */
extern u32  FUN_060bc840(u8 *buffer);
extern void FUN_060b7814(u32 code);
extern void FUN_060b279c(u32 handle);

#define G_060C47F8 (*(volatile u32 *)0x060C47F8)

s32 FUN_060bc656(u32 handle, u32 expect)
{
    u8  buffer[12];
    u16 status;

    if (*(const volatile u32 *)(G_060C47F8 + 56) != expect)
        return -9;

    status = (u16)FUN_060bc840(buffer);

    if ((status & 32) != 0)
        return -13;
    if ((buffer[0] & 15) == 7)
        return -14;

    FUN_060b7814(0xFFEFu);
    FUN_060b279c(handle);
    return 0;
}
