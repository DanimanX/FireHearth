/* ROM 0x0600ADB8 */
// @func 0x0600ADB8 DECOMPILED
#include "sh2.h"

/* Signed word getter with a 10-byte stride: `r0 = (arg<<2 + arg) << 1` is
 * arg*10, `extu.w` keeps it in 16 bits, and the word is read at
 * 0x06090904 + offset with `mov.w @(r0,r1),r0`, which sign-extends into the
 * return register. So this indexes an array of 10-byte records and returns
 * their first word. The table's meaning is unknown. */
#define G_06090904 0x06090904u

s32 FUN_0600adb8(u32 index)
{
    return *(volatile s16 *)(G_06090904 + ((index * 10u) & 0xFFFFu));
}
