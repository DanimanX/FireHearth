/* ROM 0x06038114 */
// @func 0x06038114 DECOMPILED
#include "sh2.h"

#define G_060A4B34 (*(volatile u32 *)0x060A4B34) /* mode index */

extern void FUN_060afb14(u32);
extern void FUN_060afbd8(void);

/* Mode change: reset with 0, invoke the handler from the RAM vector table at
 * 0x0607478C indexed by *0x060A4B34, then tail-call FUN_060afbd8 with pr
 * already restored in the `jmp` delay slot. The table lives in High Work RAM,
 * so its contents are only valid at run time - the index scale is 4. */
void FUN_06038114(void)
{
    FUN_060afb14(0);
    ((void (*)(void))*(volatile u32 *)(0x0607478C + (G_060A4B34 << 2)))();
    FUN_060afbd8();
}
