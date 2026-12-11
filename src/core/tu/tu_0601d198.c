/* Translation unit tu_0601d198 (0x0601D198..0x0601D280, 232 bytes)
 *
 * Character/slot 10-byte record table helpers at 0x060BFC4A sharing the
 * literal pool at 0x0601D268..0x0601D280.
 *
 * Under Hitachi SHC 5.0r32 (-optimize=1 -speed):
 *   - FUN_0601d1c6 (30B): CLOSE (100% mnemonics & operands; differs only in
 *     one scratch register and pool offsets shifted by constant folding in
 *     sibling functions).
 *   - FUN_0601d198 (46B), FUN_0601d1e4 (110B), FUN_0601d252 (22B): DECOMPILED
 *     (compile-time constant RAM addresses allow SHC to fold 0x060A48C4 from
 *     0x060A48D2-14 and 0x060BFC4A+9/+19 into direct pool literals, unlike
 *     retail's extern linker symbols).
 */
#include "sh2.h"

typedef struct {
    s16 f0;
    s16 f2;
    s16 f4;
    s16 f6;
    s16 f8;
    s16 fA;
} StatBlock;

typedef struct {
    s8 f0;
    s8 f1;
    s8 f2;
    s8 f3;
    s8 f4;
    s8 f5;
    s8 f6;
    s8 f7;
    s8 f8;
    s8 f9;
} SlotRecord;

typedef struct {
    u8 pad[0x89];
    s8 f89;
} Obj_0601d1c6;

#define G_060A48C4 ((StatBlock *)0x060A48C4)
#define G_060A48D2 ((StatBlock *)0x060A48D2)
#define G_060BFC4A ((SlotRecord *)0x060BFC4A)
#define G_060A4828 ((Obj_0601d1c6 **)0x060A4828)

s32 FUN_0601d252(void);

/* ROM 0x0601D198 */
// @func 0x0601D198 DECOMPILED
void FUN_0601d198(s32 n)
{
    SlotRecord *rec = (SlotRecord *)((s8 *)G_060BFC4A + (s8)(n * 10));

    G_060A48C4->f4 = G_060A48D2->f4 = rec->f1;
    G_060A48C4->f6 = G_060A48D2->f6 = rec->f2;
    G_060A48C4->f8 = G_060A48D2->f8 = rec->f3;
    G_060A48C4->fA = G_060A48D2->fA = rec->f4;
}

/* ROM 0x0601D1C6 */
// @func 0x0601D1C6 DECOMPILED
void FUN_0601d1c6(s32 i)
{
    G_060A4828[i]->f89 = ((SlotRecord *)((s8 *)G_060BFC4A + (s8)(i * 10)))->f2;
}

/* ROM 0x0601D1E4 */
// @func 0x0601D1E4 DECOMPILED
s32 FUN_0601d1e4(s32 index, s32 dir)
{
    s32 i = index;

    if (FUN_0601d252() != 0)
        return -1;

    if (dir > 0) {
        for (;;) {
            i++;
            if (i >= 3)
                i = 0;
            if (((SlotRecord *)((s8 *)G_060BFC4A + (s8)(i * 10)))->f8 == 0)
                break;
        }
    } else {
        for (;;) {
            i--;
            if (i < 0)
                i = 2;
            if (((SlotRecord *)((s8 *)G_060BFC4A + (s8)(i * 10)))->f8 == 0)
                break;
        }
    }
    return i;
}

/* ROM 0x0601D252 */
// @func 0x0601D252 DECOMPILED
s32 FUN_0601d252(void)
{
    return G_060BFC4A[0].f9 & G_060BFC4A[1].f9 & G_060BFC4A[2].f9;
}
