/* ROM 0x0603F720 */
// @func 0x0603F720 DECOMPILED
#include "sh2.h"

extern void FUN_06041174(void);
extern void FUN_06005b24(void);

#define G_060A4920 (*(u32 *)0x060A4920)
#define G_060A13D0 (*(u16 *)0x060A13D0)

void FUN_0603f720(void)
{
    u32 retry_count;

    FUN_06041174();

    if (G_060A4920 == 0)
        return;

    if ((~(u32)G_060A13D0 & 0x112) == 0)
        return;

    retry_count = 30;
    do {
        FUN_06005b24();
        if (G_060A4920 == 0)
            break;
        if ((~(u32)G_060A13D0 & 0x112) != 0)
            break;
        retry_count--;
    } while (retry_count != 0);
}
