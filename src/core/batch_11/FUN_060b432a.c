/* ROM 0x060B432A */
// @func 0x060b432a DECOMPILED
#include "sh2.h"

extern void FUN_060b7c68(void);
extern void FUN_060b817c(void);

/* Error/assert helper; 0x0504 comes from a literal pool entry. */
#define FN_060B7C68 ((void (*)(u32))(void *)FUN_060b7c68)
/* 0x060B817C: `mov.l @r4,r4; mov r4,r0; rts; add #0x34,r0` -- it returns
 * *a0 + 0x34, i.e. a pointer to the record's field block. */
#define FN_060B817C ((u32 *(*)(u32))(void *)FUN_060b817c)

/* Reads field +4 of the record behind a0. A null a0 is reported through
 * FUN_060b7c68(0x0504) and yields -1. */
u32 FUN_060b432a(u32 a0)
{
    u32 *p;

    if (a0 == 0) {
        FN_060B7C68(0x0504);
        return 0xFFFFFFFFu;
    }
    p = FN_060B817C(a0);
    return p[1];
}
