/* ROM 0x06004000 */
// @func 0x06004000 NON_MATCHING
#include "sh2.h"

void FUN_0600406c(void);

/* Boot entry.  Resolved pool literals and registers:
 *   pool[0x06004048] = 0x06004000  \  mov.l -> r0, then `mov r0,r15`,
 *                                    i.e. sp = image base
 *   pool[0x06004064] = 0x060A7174  -> r4, then `mov.l @r4,r4` = clear start
 *   pool[0x06004068] = 0x060A7178  -> r3, `mov.l @r3,r3` = clear end
 *   pool[0x06004058] = 0x060A7168  -> r5, `mov.l @r5,r4` = copy source
 *   pool[0x0600405C] = 0x060A716C  -> r4, `mov.l @r4,r4` = copy destination
 *   pool[0x06004060] = 0x060A7170  -> r3, `mov.l @r3,r3` = copy end
 *   pool[0x06004050] = 0xFFFFFF08  `mov.l` -> r0, `mov.w r1,@r0` with r1 = 1
 *   pool[0x0600404C] = 0x0600406C  `mov.l` -> r3, `jsr @r3`
 *   `cmp/hs r3,r4` / `bf` are unsigned `while (p < end)` loops.
 *   The `bra 0x600403E` after the call spins forever.
 *
 * NON_MATCHING: the harness can be transcribed, but `mov r0,r15` assigns the
 * stack pointer and has no C expression; the sp setup is documented above
 * instead of being emitted. */
#define G_060A7168 (*(u32 *)0x060A7168)
#define G_060A716C (*(u32 *)0x060A716C)
#define G_060A7170 (*(u32 *)0x060A7170)
#define G_060A7174 (*(u32 *)0x060A7174)
#define G_060A7178 (*(u32 *)0x060A7178)

void _start(void)
{
    u8 *p;
    u8 *q;
    u8 *end;

    /* sp = 0x06004000 (mov.l .pool,r0 / mov r0,r15) */

    p = (u8 *)G_060A7174;
    end = (u8 *)G_060A7178;
    while (p < end) {
        *p = 0;
        p++;
    }

    q = (u8 *)G_060A7168;
    p = (u8 *)G_060A716C;
    end = (u8 *)G_060A7170;
    while (p < end) {
        *p = *q;
        p++;
        q++;
    }

    sh2_wr16(0xFFFFFF08, 1);
    FUN_0600406c();

    for (;;)
        ;
}
