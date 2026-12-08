/* ROM 0x06019A5A */
// @func 0x06019A5A DECOMPILED
#include "sh2.h"

/* Reads the current script/command record through the pointer cell at
 * 0x060A481C, asks FUN_0602ba1e to resolve it, then extracts a 4-bit field
 * from the high byte of the result. Returns -1 when bit 16 is clear.
 *
 * The original keeps r14 across the call (push/pop in the delay slots), which
 * is ordinary callee-saved handling. */
#define P_RECORD   (*(volatile u32 *)0x060A481C)
#define F_HAS_RESULT 0x00010000u

extern u32 FUN_0602ba1e(u32, u32, u32);

s32 FUN_06019a5a(void)
{
    u32 rec = P_RECORD;
    u32 r = FUN_0602ba1e(*(volatile u32 *)(rec + 0x1C),
                         *(volatile u32 *)(rec + 0x20),
                         (s32)*(volatile s8 *)(rec + 0x60));

    if ((r & F_HAS_RESULT) == 0)
        return -1;
    return (s32)((r >> 16) >> 8) & 0x0F;
}
