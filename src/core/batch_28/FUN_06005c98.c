/* ROM 0x06005C98 */
// @func 0x06005C98 DECOMPILED
#include "sh2.h"

/* Publishes two 8-byte-stride table slots derived from the halfword counters
 * at 0x060A1432 and 0x060A1428 (High Work RAM).  FUN_060afa2c maps a counter
 * to a slot index; the listing scales the zero-extended result by 8 (shll2 +
 * shll) before the store.  The counter difference 0x060A1432-0x060A1428 is
 * published at 0x060A142A, and four stage hooks run between the two index
 * updates, so their order is preserved. */
extern u16  FUN_060afa2c(u16 value);
extern void FUN_06006a50(u16 value);
extern void FUN_0600e3f6(void);
extern void FUN_060304d0(void);
extern void FUN_0603fc0e(void);
extern void FUN_0600951a(void);

#define G_060A1432 (*(volatile u16 *)0x060A1432)
#define G_060A1428 (*(volatile u16 *)0x060A1428)
#define G_060A142A (*(volatile u16 *)0x060A142A)
#define G_06083F44 (*(volatile u32 *)0x06083F44)
#define G_06083F48 (*(volatile u32 *)0x06083F48)

void FUN_06005c98(void)
{
    G_06083F44 = (u32)(u16)FUN_060afa2c(G_060A1432) * 8;
    FUN_06006a50(G_060A1432);
    FUN_0600e3f6();
    FUN_060304d0();
    FUN_0603fc0e();
    FUN_0600951a();
    G_060A142A = (u16)(G_060A1432 - G_060A1428);
    G_06083F48 = (u32)(u16)FUN_060afa2c(G_060A1428) * 8;
}
