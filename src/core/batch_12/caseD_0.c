/* ROM 0x060BAF2C */
// @func 0x060BAF2C DECOMPILED
#include "sh2.h"

extern void FUN_060b5cf4(u32 *out, u32 idx);

/* Switch-case body (the symbol name comes from the jump table that reaches
 * it).  It asks FUN_060b5cf4 for byte 0 of the table at 0x060C46E8 and
 * reports whether that byte is 1.
 *   sts.l pr ; mov #0,r5 ; add #-4,r15 ; jsr FUN_060b5cf4 ; mov r15,r4
 *   mov.l @r15,r0 ; cmp/eq #1,r0 ; bf -> mov #0,r0 */
u32 caseD_0(void)
{
    u32 local;

    FUN_060b5cf4(&local, 0);
    return local == 1;
}
