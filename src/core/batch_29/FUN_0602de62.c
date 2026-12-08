/* ROM 0x0602DE62 */
// @func 0x0602DE62 DECOMPILED
#include "sh2.h"

/* Expands the packed 6-byte descriptor at 0x060A1360..0x060A1365 and clears
 * the pending bit.
 *
 * Evidence:
 *   pool 0x0602DEA8 = 0x060A1360 (HIGH_WORK_RAM) is the status byte; the whole
 *   body runs only when it is negative (`cmp/pz r3` / `bt` to the epilogue).
 *   The byte is masked with 0x7F and stored back before the arguments are
 *   read, and the byte itself is passed in r4 (`mov.b @r14,r4` in the bsr
 *   delay slot), so the call sees the masked value.
 *   pool 0x0602DEDC = 0x060A1365 and pool 0x0602DEB8 = 0x060A1364 are pushed
 *   in that order, so 0x060A1364 ends up in the first stack slot (argument 5)
 *   and 0x060A1365 in the second (argument 6).  pool 0x0602DEB4 = 0x060A1363,
 *   pool 0x0602DEB0 = 0x060A1362 and pool 0x0602DEAC = 0x060A1361 fill
 *   r7, r6 and r5, all loaded with `mov.b` (sign-extended).
 *   bsr target 0x0602DEC0 = FUN_0602dec0, which reads r4..r7 plus both stack
 *   words.  The two pushed words are popped with `add #8,r15`.
 *   The status byte is cleared with `mov #0,r3` / `mov.b r3,@r14`. */
extern void FUN_0602dec0(s32 a, s32 b, s32 c, s32 d, s32 e, s32 f);

#define G_060A1360 (*(vu8 *)0x060A1360)
#define G_060A1361 (*(vu8 *)0x060A1361)
#define G_060A1362 (*(vu8 *)0x060A1362)
#define G_060A1363 (*(vu8 *)0x060A1363)
#define G_060A1364 (*(vu8 *)0x060A1364)
#define G_060A1365 (*(vu8 *)0x060A1365)

void FUN_0602de62(void)
{
    if ((s8)G_060A1360 >= 0)
        return;

    G_060A1360 = (u8)(G_060A1360 & 0x7F);

    FUN_0602dec0((s8)G_060A1360, (s8)G_060A1361, (s8)G_060A1362,
                 (s8)G_060A1363, (s8)G_060A1364, (s8)G_060A1365);

    G_060A1360 = 0;
}
