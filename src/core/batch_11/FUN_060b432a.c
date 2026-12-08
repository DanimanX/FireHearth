/* ROM 0x060B432A */
// @func 0x060b432a DECOMPILED
#include "sh2.h"

/* Error/assert helper; 0x0504 comes from a literal pool entry. */
extern void FUN_060b7c68(u32);
/* 0x060B817C: `mov.l @r4,r4; mov r4,r0; rts; add #0x34,r0` -- it returns
 * *a0 + 0x34, i.e. a pointer to the record's field block. */
extern u32 FUN_060b817c(u32);

/* Reads field +4 of the record behind a0. A null a0 is reported through
 * FUN_060b7c68(0x0504) and yields -1. */
u32 FUN_060b432a(u32 a0)
{
    if (a0 == 0) {
        FUN_060b7c68(0x0504);
        return 0xFFFFFFFFu;
    }
    return *(volatile u32 *)(FUN_060b817c(a0) + 4);
}
