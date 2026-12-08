/* ROM 0x0601E034 */
// @func 0x0601e034 DECOMPILED
#include "sh2.h"

/* Same 17-byte descriptor FUN_0601dfe2 fills in. */
typedef struct {
    u8 f0;
    u8 f1;
    u8 f2;
    u8 f3;
    u32 f4;
    u32 f8;
    u32 f12;
    u32 f16;
} T_060A4840;

#define G_060A4840 (*(volatile T_060A4840 *)0x060A4840)

/* Gate flag in work RAM; meaning unknown. */
#define G_0609AD6A (*(volatile u8 *)0x0609AD6A)

/* Clears the descriptor unless the gate flag is set. */
void FUN_0601e034(void)
{
    if (G_0609AD6A != 0) {
        return;
    }
    G_060A4840.f0 = 0;
    G_060A4840.f1 = 0;
    G_060A4840.f2 = 0;
    G_060A4840.f3 = 0;
    G_060A4840.f4 = 0;
    G_060A4840.f8 = 0;
    G_060A4840.f12 = 0;
    G_060A4840.f16 = 0;
}
