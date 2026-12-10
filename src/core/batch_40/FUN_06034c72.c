/* ROM 0x06034C72 */
// @func 0x06034C72 DECOMPILED
#include "sh2.h"

extern void FUN_0602c84c(s32 arg0, s32 arg1, s32 arg2);

#define G_06074430 (*(volatile u16 *)0x06074430)
#define G_0607AF8C (*(volatile u8 *)0x0607AF8C)
#define G_060A6CE8 ((volatile u32 *)0x060A6CE8)
#define G_060A49D0 (*(volatile s16 *)0x060A49D0)

/* Updates the state flag at 0x060A49D0 based on mode (1 clears 1->0, 2 sets
 * 0->1), triggers FUN_0602c84c(0, 15, 0) if the state changed, and records
 * entry/exit trace markers in the ring buffer at 0x060A6CE8. */
void FUN_06034c72(s16 mode)
{
    u8 idx;
    s16 prev;

    G_06074430 = 0x0737U;
    idx = G_0607AF8C;
    G_0607AF8C = (u8)(idx + 1U);
    G_060A6CE8[idx] = 0x00020737UL;

    prev = G_060A49D0;
    switch (mode) {
    case 1:
        if (prev == 1) {
            G_060A49D0 = 0;
        }
        break;
    case 2:
        if (prev == 0) {
            G_060A49D0 = 1;
        }
        break;
    case 0:
    case 3:
    case 4:
    default:
        break;
    }

    if (prev != G_060A49D0) {
        FUN_0602c84c(0, 15, 0);
    }

    G_06074430 = 0x074CU;
    idx = G_0607AF8C;
    G_0607AF8C = (u8)(idx + 1U);
    G_060A6CE8[idx] = 0x0002074CUL;
}
