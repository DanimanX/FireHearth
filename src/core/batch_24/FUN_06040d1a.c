/* ROM 0x06040D1A */
// @func 0x06040D1A DECOMPILED
#include "sh2.h"

extern void FUN_06005b24(void);

#define G_060A6960 (*(u8 *)0x060A6960)

/* Blanks the 0x060A6960 flag for four rounds of four waits, then restores it
 * for four more:
 *
 *   saved = *0x060A6960;                  (pool 0x06040D64)
 *   for (i = 4; i != 0; i--) {            (r10, `mov #4,r14` copied to r10)
 *       *0x060A6960 = 0xFF;               (r9 = -1)
 *       for (j = 4; j != 0; j--) FUN_06005b24();
 *       *0x060A6960 = saved;
 *       for (j = 4; j != 0; j--) FUN_06005b24();
 *   }
 * Both inner loops call the pool literal 0x06040D68 = 0x06005B24 four times
 * (r13 counts down, `jsr @r12` with a `nop` in its delay slot).  The outer
 * test sits at the bottom (`bra 0x06040D78` enters it), so the counts are
 * "test then body", not "do-while".  The function ends at 0x06040D8C; the
 * recorded size 0x56 stops at the inline pool at 0x06040D4C. */
void FUN_06040d1a(void)
{
    u8 saved = G_060A6960;
    s32 i;
    s32 j;

    for (i = 4; i != 0; i--) {
        G_060A6960 = 0xFF;

        for (j = 4; j != 0; j--)
            FUN_06005b24();

        G_060A6960 = saved;

        for (j = 4; j != 0; j--)
            FUN_06005b24();
    }
}
