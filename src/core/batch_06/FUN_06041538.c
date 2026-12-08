/* ROM 0x06041538 */
// @func 0x06041538 DECOMPILED
#include "sh2.h"

/* Three steps: hand the string/table at 0x060BFBD6 to FUN_06006b20, refresh
 * the panel block via FUN_0604154e, then tail-call FUN_0604158a with the
 * u16 counter at 0x060BFBCC. */
#define G_060BFBCC (*(volatile u16 *)0x060BFBCC)

extern u32 FUN_06006b20(u8 *a0);
extern void FUN_0604154e(void);
extern void FUN_0604158a(u32 a0);

void FUN_06041538(void)
{
    FUN_06006b20((u8 *)0x060BFBD6u);
    FUN_0604154e();
    FUN_0604158a(G_060BFBCC);
}
