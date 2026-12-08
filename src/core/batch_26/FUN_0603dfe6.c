/* ROM 0x0603DFE6 */
// @func 0x0603DFE6 DECOMPILED
#include "sh2.h"

/* One-shot transition out of state 1:
 *
 *   if (*(u8 *)0x060A48F3 != 1) return;
 *   *(u8 *)0x060A48F3 = 2;                   -- store in the `jsr` delay slot
 *   FUN_06041534(0x060A48F3);                -- r4 is still the state pointer
 *   FUN_0604154e();
 *   FUN_06006a50();
 *   FUN_060067f0(0x060A94D0, 0x00263800);    -- r4 = 0x060A94D0 (pool
 *                                               0x0603E060), r5 = r14 in the
 *                                               `jsr` delay slot
 *   FUN_06041670(0, 0x00263800);             -- `jmp @r3` tail call, pr popped
 *                                               in its delay slot
 *
 * The second argument of the last two calls is the literal 0x00263800 loaded
 * into r14 at entry (pool 0x0603E04C); 0x060A94D0 is the pool constant at
 * 0x0603E060. */
extern void FUN_06041534(u8 *p);
extern void FUN_0604154e(void);
extern void FUN_06006a50(void);
extern void FUN_060067f0(u32 a, u32 b);
extern void FUN_06041670(u32 a, u32 b);

#define G_060A48F3 (*(volatile u8 *)0x060A48F3)
#define G_060A94D0 0x060A94D0u
#define G_00263800 0x00263800u

void FUN_0603dfe6(void)
{
    if (G_060A48F3 != 1)
        return;
    G_060A48F3 = 2;
    FUN_06041534((u8 *)0x060A48F3);
    FUN_0604154e();
    FUN_06006a50();
    FUN_060067f0(G_060A94D0, G_00263800);
    FUN_06041670(0, G_00263800);
}
