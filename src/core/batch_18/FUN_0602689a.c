/* ROM 0x0602689A */
// @func 0x0602689A DECOMPILED
#include "sh2.h"

extern void FUN_060287a0(s32 mode);

/* Mode dispatcher driven by the halfword at 0x060BFBCC.
 *
 *   v == 16 and 0x06069BB6 == 1: switch the three sprite records pointed to by
 *   the table at 0x060A481C to state 2 and copy the "visible" byte at +0x60
 *   from record 0 into records 1 and 2; then return.
 *     FUN_060287a0(4) is called first (r4 = 4 in the `jsr` delay slot).
 *     0x06069BB4 = 2, 0x060A47AA = 1, 0x06069BB6 = 0.
 *     r5 = 0x060A481C; the three `mov.l @(0,r5)` / `@(4,r5)` / `@(8,r5)`
 *     records are dereferenced again for each store, so each byte read is a
 *     fresh load of record 0 (+0x60).
 *   v == 16 and 0x06069BB6 != 1: tail call FUN_060287a0(3) -- `jmp @r1` with
 *   `lds.l @r15+,pr` in the delay slot and r4 = 3 set at 0x060268E6.
 *   v == 33 or 35: tail call FUN_060287a0(3).
 *   v == 70: tail call FUN_060287a0(1).
 *   anything else: return.
 * The value 16/33/35/70 comparisons are all `cmp/eq #imm` against the value
 * loaded once at 0x0602689E (`mov r0,r4` in the `bf/s` delay slot keeps it in
 * r4 for the second chain). No argument is read and r0 is never set, so the
 * signature is (void). */
#define G_060BFBCC (*(volatile u16 *)0x060BFBCC)
#define G_06069BB4 (*(volatile u16 *)0x06069BB4)
#define G_06069BB6 (*(volatile u16 *)0x06069BB6)
#define G_060A47AA (*(volatile u16 *)0x060A47AA)
#define SPR_TABLE 0x060A481Cu

void FUN_0602689a(void)
{
    u16 v;

    v = G_060BFBCC;                         /* mov.w @r3,r0 */
    if (v == 16u) {
        if (G_06069BB6 == 1u) {
            u32 r0;
            u32 r1;
            u32 r2;

            FUN_060287a0(4);                /* jsr delay: mov #4,r4 */
            G_06069BB4 = 2u;                /* mov.w r3,@r2         */
            G_060A47AA = 1u;                /* mov.w r6,@r3 (r6=1)  */
            G_06069BB6 = 0u;                /* mov.w r1,@r0 (r1=0)  */

            r0 = *(u32 *)SPR_TABLE;
            *(u8 *)(r0 + 0x60) = 1;         /* mov #96,r0 / mov.b r6 */
            r1 = *(u32 *)(SPR_TABLE + 4);
            *(u8 *)(r1 + 0x60) = *(u8 *)(r0 + 0x60);
            r2 = *(u32 *)(SPR_TABLE + 8);
            *(u8 *)(r2 + 0x60) = *(u8 *)(r0 + 0x60);
            return;
        }
        FUN_060287a0(3);                    /* jmp @r1, r4 = 3 */
        return;
    }

    if (v == 33u || v == 35u) {             /* cmp/eq #33 / cmp/eq #35 */
        FUN_060287a0(3);
        return;
    }
    if (v == 70u) {                         /* cmp/eq #70 */
        FUN_060287a0(1);                    /* mov #1,r4 */
        return;
    }
}
