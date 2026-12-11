/* Translation unit tu_06040f7c (0x06040F7C..0x0604104C, 208 bytes)
 *
 * Subsystem init/shutdown (reserves 24 slots from G_060A1432, clears 3
 * 160-byte entries at 0x060A6968, and on teardown frees the 24 slots and
 * invokes FUN_06005b24 / FUN_06007ac8), sharing a 38-byte literal pool at
 * 0x06041026..0x0604104C.
 *
 * Under Hitachi SHC 5.0r32 (-optimize=1 -speed):
 *   - Exact 208-byte TU layout and 100% byte-identical 38-byte literal pool.
 *   - FUN_06040f7c (56B): exact size, 93% instruction/operand match (SHC 5.0r32
 *     places loop decrement in bf.s delay slot vs retail's non-delayed bf).
 *   - FUN_06040fb4 (114B): exact size, 90% instruction/operand match (same
 *     loop delay-slot difference + r3 vs r0 scratch register).
 */
#include "sh2.h"

extern void FUN_060af91c(void);
extern void FUN_06005b24(void);
extern void FUN_06007ac8(void);

typedef struct {
    s32 f00;
    u8  pad0[4];
    s16 f08;
    u8  pad1[12];
    s16 f16;
    u8  pad2[132];
    u8  f9c;
    u8  pad3[3];
} Entry_06040f7c;

#define G_060A1432 (*(u16 *)0x060A1432)
#define G_060A6968 ((Entry_06040f7c *)0x060A6968)
#define G_060A6B48 (*(u32 *)0x060A6B48)
#define G_060A6B4C (*(s32 *)0x060A6B4C)
#define G_060A6B50 ((void *)0x060A6B50)

#define CALL_060AF91C ((void (*)(u32))(void *)FUN_060af91c)
#define CALL_06005B24 ((void (*)(void))(void *)FUN_06005b24)
#define CALL_06007AC8 ((void (*)(s32, s32, void *))(void *)FUN_06007ac8)

/* ROM 0x06040F7C */
// @func 0x06040F7C DECOMPILED
void FUN_06040f7c(void)
{
    s32 i;
    Entry_06040f7c *p;

    G_060A6B48 = G_060A1432;
    G_060A1432 += 24;

    p = G_060A6968;
    i = 3;
    while (i--) {
        p->f00 = 0;
        p->f08 = -1;
        p->f16 = 0;
        p->f9c = 0;
        p++;
    }

    G_060A6B4C = 0;
}

/* ROM 0x06040FB4 */
// @func 0x06040FB4 DECOMPILED
void FUN_06040fb4(void)
{
    s32 i;
    u32 slot;
    Entry_06040f7c *p;

    if (G_060A6B4C == 0)
        return;

    G_060A6B4C = 0;

    slot = G_060A6B48;
    i = 24;
    while (i--) {
        CALL_060AF91C(slot++);
    }

    p = G_060A6968;
    i = 3;
    while (i--) {
        p->f00 = 0;
        p->f08 = -1;
        p->f16 = 0;
        p->f9c = 0;
        p++;
    }

    CALL_06005B24();
    CALL_06007AC8(832, 96, G_060A6B50);
}
