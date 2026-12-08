/* ROM 0x0600E61A */
// @func 0x0600E61A DECOMPILED
#include "sh2.h"

extern u32 FUN_0605638c(u32 a, u32 b, u32 n);
extern void FUN_060067f0(const char *name, u32 arg);

/* 0x0605A6DC and 0x0605A6E0 are two words of work RAM (pointer and length /
 * state).  The first 4 bytes they describe are compared; on a mismatch the
 * name "PLCOM.BIN" (stored at 0x0605C77E) is handed to FUN_060067f0
 * together with the current value of 0x0605A6E0.
 *   jsr FUN_0605638c ; mov.l @r14,r4   (r5 = *(r14+4), r6 = 4)
 *   jmp FUN_060067f0 ; mov.l @r15+,r14 (r4 = 0x0605C77E, r5 = *(r14+4)) */
void FUN_0600e61a(void)
{
    if (FUN_0605638c(*(volatile u32 *)0x0605A6DC,
                     *(volatile u32 *)0x0605A6E0, 4) != 0)
        FUN_060067f0((const char *)0x0605C77E, *(volatile u32 *)0x0605A6E0);
}
