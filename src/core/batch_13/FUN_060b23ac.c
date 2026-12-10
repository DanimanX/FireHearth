/* ROM 0x060B23AC */
// @func 0x060B23AC DECOMPILED
#include "sh2.h"

typedef struct {
    u16 w[4];
} CmdBuf_060b23ac;

#define FN_060B7A48 ((void (*)(CmdBuf_060b23ac *))0x060B7A48)
#define FN_060B784E ((void (*)(u32))0x060B784E)
#define FN_060B7A5E ((u32 (*)(u32, CmdBuf_060b23ac *))0x060B7A5E)

/* 8-byte stack command block (FUN_060b7a48 zero/sets it up), first byte
 * overwritten with 0x75, then command 0x200 is issued and 0x200+block is
 * submitted. Returns whatever FUN_060b7a5e returns (its result is the
 * function's r0). */
u32 FUN_060b23ac(void)
{
    CmdBuf_060b23ac buf;

    FN_060B7A48(&buf);
    *(volatile u8 *)&buf = 0x75;
    FN_060B784E(0x200);
    return FN_060B7A5E(0x200, &buf);
}
