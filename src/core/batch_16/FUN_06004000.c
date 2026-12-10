/* ROM 0x06004000 */
// @func 0x06004000 DECOMPILED
#include "sh2.h"

void FUN_0600406c(void);

/* Boot entry (hand-written SDK startup assembly, strt1_g.src).
 * Resolved pool literals and operations:
 *   pool[0x06004048] = 0x06004000  -> mov r0,r15 (sp = image base)
 *   pool[0x06004064] = 0x060A7174  -> mov.l @r4,r4 (BSS clear start = 0x06083ED4)
 *   pool[0x06004068] = 0x060A7178  -> mov.l @r3,r3 (BSS clear end   = 0x060A7168)
 *   pool[0x0600405C] = 0x060A716C  -> direct address, NOT dereferenced (copy dst)
 *   pool[0x06004058] = 0x060A7168  -> direct address, NOT dereferenced (copy src)
 *   pool[0x06004060] = 0x060A7170  -> direct address, NOT dereferenced (copy end)
 *   pool[0x06004050] = 0xFFFFFF08  -> mov.w r1,@r0 with r1 = 1
 *   pool[0x0600404C] = 0x0600406C  -> jsr @r3 (FUN_0600406c)
 *   Followed by an infinite spin loop (`bra 0x600403E`).
 *
 * Note on loop 2: unlike loop 1, the retail binary omits the indirect loads
 * for 0x060A7168/6C/70 and copies 4 bytes directly from 0x060A7168..6B to
 * 0x060A716C..6F.
 *
 * NON_MATCHING: `mov r0,r15` assigns the stack pointer and has no portable C
 * expression accepted by both sh-elf-gcc and Hitachi SHC; the sp setup is
 * documented above. */
#define G_060A7174 (*(volatile u32 *)0x060A7174)
#define G_060A7178 (*(volatile u32 *)0x060A7178)

void _start(void)
{
    volatile u8 *p;
    volatile u8 *q;
    volatile u8 *end;

    /* sp = 0x06004000 (mov.l .pool,r0 / mov r0,r15) */

    p = (volatile u8 *)G_060A7174;
    while (p < (volatile u8 *)G_060A7178) {
        *p = 0;
        p++;
    }

    q = (volatile u8 *)0x060A7168;
    p = (volatile u8 *)0x060A716C;
    end = (volatile u8 *)0x060A7170;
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
