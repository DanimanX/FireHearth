/* ROM 0x0600EBB8 */
// @func 0x0600ebb8 DECOMPILED
#include "sh2.h"

/* Clears a run of High Work RAM flags, then zero-fills three 36-byte slots.
 *
 * Byte stores, in listing order: 0x0609AAFC..0x0609AB0C (17 bytes), then
 * 0x0609AB98 (a byte far outside the run - read straight from the pool
 * literal 0x0609AB98), then the halfwords 0x0609AB0E and 0x0609AB10.  The
 * value cleared is r4 = 0, which is reused as the fill byte for the three
 * FUN_06055fbc(base, 0, 36) calls on 0x0609AB14, +36 and +72 (`add #36,r4`
 * twice in the `jsr` delay slots). */
#define G_0609AAFC (*(volatile u8 *)0x0609AAFC)
#define G_0609AAFD (*(volatile u8 *)0x0609AAFD)
#define G_0609AAFE (*(volatile u8 *)0x0609AAFE)
#define G_0609AAFF (*(volatile u8 *)0x0609AAFF)
#define G_0609AB00 (*(volatile u8 *)0x0609AB00)
#define G_0609AB01 (*(volatile u8 *)0x0609AB01)
#define G_0609AB02 (*(volatile u8 *)0x0609AB02)
#define G_0609AB03 (*(volatile u8 *)0x0609AB03)
#define G_0609AB04 (*(volatile u8 *)0x0609AB04)
#define G_0609AB05 (*(volatile u8 *)0x0609AB05)
#define G_0609AB06 (*(volatile u8 *)0x0609AB06)
#define G_0609AB07 (*(volatile u8 *)0x0609AB07)
#define G_0609AB08 (*(volatile u8 *)0x0609AB08)
#define G_0609AB09 (*(volatile u8 *)0x0609AB09)
#define G_0609AB0A (*(volatile u8 *)0x0609AB0A)
#define G_0609AB0B (*(volatile u8 *)0x0609AB0B)
#define G_0609AB0C (*(volatile u8 *)0x0609AB0C)
#define G_0609AB98 (*(volatile u8 *)0x0609AB98)
#define G_0609AB0E (*(volatile u16 *)0x0609AB0E)
#define G_0609AB10 (*(volatile u16 *)0x0609AB10)

extern u8 *FUN_06055fbc(u8 *p, u8 c, u32 n);

void FUN_0600ebb8(void)
{
    G_0609AAFC = 0;
    G_0609AAFD = 0;
    G_0609AAFE = 0;
    G_0609AAFF = 0;
    G_0609AB00 = 0;
    G_0609AB01 = 0;
    G_0609AB02 = 0;
    G_0609AB03 = 0;
    G_0609AB04 = 0;
    G_0609AB05 = 0;
    G_0609AB06 = 0;
    G_0609AB07 = 0;
    G_0609AB08 = 0;
    G_0609AB09 = 0;
    G_0609AB0A = 0;
    G_0609AB0B = 0;
    G_0609AB0C = 0;
    G_0609AB98 = 0;
    G_0609AB0E = 0;
    G_0609AB10 = 0;

    FUN_06055fbc((u8 *)0x0609AB14, 0, 36);
    FUN_06055fbc((u8 *)0x0609AB14 + 36, 0, 36);
    FUN_06055fbc((u8 *)0x0609AB14 + 72, 0, 36);
}
