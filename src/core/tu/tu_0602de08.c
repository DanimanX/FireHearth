/* Translation unit tu_0602de08 (0x0602DE08..0x0602DEC0, 184 bytes)
 *
 * Movie/table dispatch helpers sharing the literal pool at 0x0602DE9C..0x0602DEC0.
 *
 * Under Hitachi SHC 5.0r32 (-optimize=1 -speed):
 *   - FUN_0602de08 (4B): MATCHING (byte-identical).
 *   - FUN_0602de0c (52B): DECOMPILED (83%; SHC 5.0 -speed inlines FUN_0602de08
 *     into `mov #41,rN` instead of `bsr`, and emits `jmp @r3` vs retail's
 *     linker-relaxed `bra`).
 *   - FUN_0602de62 (58B): DECOMPILED (83%; first 12 insns byte-identical,
 *     SHC 5.0 CSEs adjacent constant addresses 0x060A1360..0x060A1365 via
 *     `add #-3`/`add #-2` instead of retail's separate extern linker symbols).
 */
#include "sh2.h"

extern void FUN_06004f08(void);
extern void FUN_060aeb48(void);
extern void FUN_0602e14c(u32 entry);
extern void FUN_0602dec0(s32 a, s32 b, s32 c, s32 d, s32 e, s32 f);

#define G_0606C2A0 ((const u32 *)0x0606C2A0)

#define G_060A1360 (*(s8 *)0x060A1360)
#define G_060A1361 (*(s8 *)0x060A1361)
#define G_060A1362 (*(s8 *)0x060A1362)
#define G_060A1363 (*(s8 *)0x060A1363)
#define G_060A1364 (*(s8 *)0x060A1364)
#define G_060A1365 (*(s8 *)0x060A1365)

/* ROM 0x0602DE08 */
// @func 0x0602DE08 MATCHING
s32 FUN_0602de08(void)
{
    return 42;
}

/* ROM 0x0602DE0C */
// @func 0x0602DE0C DECOMPILED
void FUN_0602de0c(s32 index)
{
    if (index < 0)
        return;
    if (index > FUN_0602de08() - 1)
        return;

    FUN_06004f08();
    FUN_060aeb48();
    FUN_0602e14c(G_0606C2A0[index]);
}

/* Unlisted TU-local function at 0x0602DE40 */
void FUN_0602de40(s8 a, s8 b, s8 c, s8 d, s8 e, s8 f)
{
    G_060A1360 = a | -128;
    G_060A1361 = b;
    G_060A1362 = c;
    G_060A1363 = d;
    G_060A1364 = e;
    G_060A1365 = f;
}

/* ROM 0x0602DE62 */
// @func 0x0602DE62 DECOMPILED
void FUN_0602de62(void)
{
    if (G_060A1360 >= 0)
        return;

    G_060A1360 &= 0x7F;

    FUN_0602dec0(G_060A1360, G_060A1361, G_060A1362,
                 G_060A1363, G_060A1364, G_060A1365);

    G_060A1360 = 0;
}
