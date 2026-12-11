/* Translation unit tu_0602cdae (0x0602CDAE..0x0602CE4C, 158 bytes; splits.txt
 * extends to 0x0602CE70 including the 36-byte function at 0x0602CE4C whose
 * literal pool sits inside tu_0602ce70 at 0x0602CF60).
 *
 * SMPC/mailbox handshake, exception vector installation, and interrupt setup.
 *
 * Under Hitachi SHC 5.0r32 (-optimize=1 -speed):
 *   - FUN_0602cdae (40B): DECOMPILED (PARTIAL 90% of 19 insns; identical ops,
 *                         two independent-pair scheduling swaps vs SBL SHC)
 *   - FUN_0602cde0 (14B): DECOMPILED (retail inlines <machine.h> get_vbr() as
 *                         `stc vbr,r4`, whereas this build uses extern
 *                         get_vbr() from src/boot/sh2_ctrl.s)
 *   - FUN_0602cdee (56B): DECOMPILED (PARTIAL 96% of 28 insns; single pair
 *                         scheduling swap of `mov #2,r1` vs `mov.b r4,@r3`)
 *
 * Also contains the unlisted TU-local exception handler at 0x0602CDD6.
 */
#include "sh2.h"

extern u32 get_vbr(void); /* SH-2: stc vbr,r0 (defined in src/boot/sh2_ctrl.s) */

#define G_06000310 (*(void (**)(u32, u32))0x06000310)
#define G_0606B974 (*(volatile u8 **)0x0606B974)
#define G_0606B978 (*(volatile u8 **)0x0606B978)
#define G_0609E1C0 (*(u8 *)0x0609E1C0)
#define G_2609E1C0 (*(u8 *)0x2609E1C0)
#define G_FFFFFE10 (*(u8 *)0xFFFFFE10)

/* ROM 0x0602CDAE */
// @func 0x0602CDAE DECOMPILED
void FUN_0602cdae(void)
{
    while ((*G_0606B974 & 1) != 0)
        ;

    *G_0606B974 = 1;
    *G_0606B978 = 3;

    while ((*G_0606B974 & 1) != 0)
        ;
}

/* Unlisted TU-local exception handler at 0x0602CDD6 */
void FUN_0602cdd6(void)
{
    G_2609E1C0 = 0;
    for (;;)
        ;
}

extern void slave_sh2_entry_060a998c(void);

/* ROM 0x0602CDE0 */
// @func 0x0602CDE0 DECOMPILED
void FUN_0602cde0(void)
{
    u32 *vbr = (u32 *)get_vbr();

    vbr[4] = (u32)FUN_0602cdd6;
    vbr[6] = (u32)FUN_0602cdd6;
    vbr[9] = (u32)FUN_0602cdd6;
    vbr[10] = (u32)FUN_0602cdd6;
}

/* ROM 0x0602CDEE */
// @func 0x0602CDEE DECOMPILED
void FUN_0602cdee(void)
{
    G_06000310(0x0094u, (u32)slave_sh2_entry_060a998c);
    *G_0606B974 = 1;
    *G_0606B978 = 2;
    while ((*G_0606B974 & 1) != 0)
        ;
    G_FFFFFE10 &= 0x7F;
    G_0609E1C0 = 1;
}
