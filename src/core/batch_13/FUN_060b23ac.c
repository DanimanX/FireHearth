/* ROM 0x060B23AC */
// @func 0x060B23AC DECOMPILED
#include "sh2.h"

extern void FUN_060b7a48(u8 *buf);
extern void cdc_clr_hirq(u32 cmd);
extern u32  FUN_060b7a5e(u32 cmd, u8 *buf);

/* 8-byte stack command block (FUN_060b7a48 zero/sets it up), first byte
 * overwritten with 0x75, then command 0x200 is issued and 0x200+block is
 * submitted. Returns whatever FUN_060b7a5e returns (its result is the
 * function's r0). */
u32 FUN_060b23ac(void)
{
    u8 buf[8];

    FUN_060b7a48(buf);
    buf[0] = 0x75;
    cdc_clr_hirq(0x200);
    return FUN_060b7a5e(0x200, buf);
}
