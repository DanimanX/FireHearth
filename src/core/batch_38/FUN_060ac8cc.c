/* ROM 0x060AC8CC */
// @func 0x060AC8CC DECOMPILED
#include "sh2.h"

extern void FUN_060ad748(void);
extern void FUN_060ac84c(u32 dst, u32 src, s32 count);

typedef struct {
    u32 b0 : 1;
    u32 b1 : 1;
    u32 b2 : 1;
    u32 b3 : 1;
    u32 b4 : 1;
    u32 b5 : 1;
} DirtyFlags;

/* Calls FUN_060ad748(), then checks the 6 dirty-flag bits (bits 31..26) in
 * *(DirtyFlags *)0x060C3568, copying each corresponding buffered register block
 * to its destination pointer at 0x060C54E0..0x060C54F4 and clearing the flag. */
void FUN_060ac8cc(void)
{
    DirtyFlags *flags;

    flags = (DirtyFlags *)0x060C3568;
    FUN_060ad748();

    if (flags->b0) {
        FUN_060ac84c(*(u32 *)0x060C54E0, 0x060C3528, 16);
        flags->b0 = 0;
    }
    if (flags->b1) {
        FUN_060ac84c(*(u32 *)0x060C54E4, 0x060C3538, 8);
        flags->b1 = 0;
    }
    if (flags->b2) {
        FUN_060ac84c(*(u32 *)0x060C54E8, 0x060C3540, 6);
        flags->b2 = 0;
    }
    if (flags->b3) {
        FUN_060ac84c(*(u32 *)0x060C54EC, 0x060C3546, 8);
        flags->b3 = 0;
    }
    if (flags->b4) {
        FUN_060ac84c(*(u32 *)0x060C54F0, 0x060C354E, 8);
        flags->b4 = 0;
    }
    if (flags->b5) {
        FUN_060ac84c(*(u32 *)0x060C54F4, 0x060C3556, 16);
        flags->b5 = 0;
    }
}
