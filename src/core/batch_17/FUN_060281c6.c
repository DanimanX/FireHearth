/* ROM 0x060281C6 */
// @func 0x060281C6 DECOMPILED
#include "sh2.h"

extern void FUN_06026ffc(u32, u32);
extern void FUN_06026eca(u32, u32);
extern void FUN_06027210(u32);
extern void FUN_0602798a(u32);
extern void FUN_060274f6(u32, u32);
extern void FUN_06027754(u32, u32);
extern void FUN_0602792a(u32);
extern void FUN_06006938(u32);

/* Tears down the three optional resources of the 0x0609C0E0 block: each is
 * released through FUN_06026eca (base 0x060A1748's current pointer plus the
 * resource pointer advanced by 16) and then forgotten -- at +32/+36,
 * +48/+52 and +64/+68. The 32-bit value at 0x060A1744 is copied to the word
 * at 0x060A174C, closed through FUN_06006938 unless it is -1, and finally
 * set to -1. */
void FUN_060281c6(void)
{
    u32 *base = (u32 *)0x060A1748;
    u32 *blk = (u32 *)0x0609C0E0;

    FUN_06026ffc(4, base[0]);
    FUN_06027210(4);
    FUN_0602798a(4);

    if (blk[9] != 0) {
        FUN_06026eca(base[0], blk[8] + 16);
        FUN_060274f6(4, base[0]);
    }
    if (blk[13] != 0) {
        FUN_06026eca(base[0], blk[12] + 16);
        FUN_06027754(4, base[0]);
    }
    if (blk[17] != 0) {
        FUN_06026eca(base[0], blk[16] + 16);
        FUN_0602792a(base[0]);
    }

    *(vu16 *)0x060A174C = (u16)*(vu32 *)0x060A1744;
    if (*(vu32 *)0x060A1744 != 0xFFFFFFFFu)
        FUN_06006938(base[0]);
    *(vu32 *)0x060A1744 = 0xFFFFFFFFu;
}
