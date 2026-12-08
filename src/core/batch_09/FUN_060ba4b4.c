/* ROM 0x060BA4B4 */
// @func 0x060BA4B4 DECOMPILED
#include "sh2.h"

/* Word read from High Work RAM and added to the 0x0460 base of one field. */
#define G_060C46C8 (*(volatile u32 *)0x060C46C8)

/* Initialises a 5-word record: back-pointer to `q`, base+delta at +4, -1 at
 * +8, q's field at +0x20 copied into +0x10, and 0 at +0x0C.  The original
 * writes +0x10 before +0x0C, which is the order used here. */
void FUN_060ba4b4(u32 *p, u32 q)
{
    p[0] = q;
    p[1] = 0x0460u + G_060C46C8;
    p[2] = 0xFFFFFFFFu;
    p[4] = *(u32 *)(q + 0x20);
    p[3] = 0;
}
