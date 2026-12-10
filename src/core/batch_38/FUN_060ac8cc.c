/* ROM 0x060AC8CC */
// @func 0x060AC8CC DECOMPILED
#include "sh2.h"

extern void FUN_060ad748(void);
extern void FUN_060ac84c(u32 dst, u32 src, s32 count);

/* Calls FUN_060ad748(), then checks the 6 dirty-flag bits (0x80..0x04) in
 * *(u8 *)0x060C3568, copying each corresponding buffered register block to
 * its destination pointer at 0x060C54E0..0x060C54F4 and clearing the flag. */
void FUN_060ac8cc(void)
{
    volatile u8 *flags;

    flags = (volatile u8 *)0x060C3568;
    FUN_060ad748();

    if (*flags & 0x80) {
        FUN_060ac84c(*(u32 *)0x060C54E0, 0x060C3528, 16);
        *flags &= (u8)(~0x80);
    }
    if (*flags & 0x40) {
        FUN_060ac84c(*(u32 *)0x060C54E4, 0x060C3538, 8);
        *flags &= (u8)(~0x40);
    }
    if (*flags & 0x20) {
        FUN_060ac84c(*(u32 *)0x060C54E8, 0x060C3540, 6);
        *flags &= (u8)(~0x20);
    }
    if (*flags & 0x10) {
        FUN_060ac84c(*(u32 *)0x060C54EC, 0x060C3546, 8);
        *flags &= (u8)(~0x10);
    }
    if (*flags & 0x08) {
        FUN_060ac84c(*(u32 *)0x060C54F0, 0x060C354E, 8);
        *flags &= (u8)(~0x08);
    }
    if (*flags & 0x04) {
        FUN_060ac84c(*(u32 *)0x060C54F4, 0x060C3556, 16);
        *flags &= (u8)(~0x04);
    }
}
