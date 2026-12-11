/* ROM 0x060B8BAE */
// @func 0x060B8BAE DECOMPILED
#include "sh2.h"

/* Per-entry flag table (0x060C567C) tested against one mask word
 * (0x060C556C); when the flag is set the routine returns the address of
 * record `a` of the table at 0x060C4758, otherwise NULL.
 *   and r1,r3 ; tst r3,r3 ; bt -> mov #0,r0
 * Pool: 0x060B8BD8 -> 0x060C567C, 0x060B8BDC -> 0x060C556C,
 *       0x060B8BE0 -> 0x060C4758. */
#define G_TBL_FLAGS ((volatile u32 *)0x060C567C)
#define G_FLAG_MASK (*(volatile u32 *)0x060C556C)
#define G_TBL_RECS  ((volatile u32 *)0x060C4758)

u32 FUN_060b8bae(u32 a)
{
    u32 flags = G_TBL_FLAGS[a] & G_FLAG_MASK;

    if (flags == 0)
        return 0;
    return (u32)&G_TBL_RECS[a];
}
