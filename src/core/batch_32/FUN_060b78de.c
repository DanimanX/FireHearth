/* ROM 0x060B78DE */
// @func 0x060B78DE DECOMPILED
#include "sh2.h"

extern u32 FUN_060b791c(void);

#define G_060B7916 (*(u16 *)0x060B7916)

/* SH-2 status register access (stc SR,Rn / ldc Rn,SR). */
static u32 read_sr(void)
{
    u32 sr_value;
    __asm__ volatile ("stc sr,%0" : "=r" (sr_value));
    return sr_value;
}

static void write_sr(u32 sr_value)
{
    __asm__ volatile ("ldc %0,sr" :: "r" (sr_value));
}

/* Runs FUN_060b791c with the SR bits selected by G_060B7916 forced to 0xF0,
   then puts the previous SR bits back before returning the callee's result. */
u32 FUN_060b78de(void)
{
    u32 sr_value;
    u32 saved_sr_bits;
    u32 callee_result;

    /* stc sr,r0 ; shlr2 ; shlr2 ; and #15 ; mov.l r0,@r15 */
    sr_value = read_sr();
    saved_sr_bits = (sr_value >> 4) & 0xF;

    /* stc sr,r0 ; and r3,r0 ; or #240,r0 ; ldc r0,sr */
    sr_value = read_sr();
    write_sr((sr_value & G_060B7916) | 0xF0);

    /* bsr 0x60b791c ; mov r0,r4 */
    callee_result = FUN_060b791c();

    /* mov.l @r15,r0 ; and #15 ; shll2 ; shll2 ; stc sr,r2 ; and r3,r2 ;
       or r2,r0 ; ldc r0,sr */
    sr_value = read_sr();
    write_sr((sr_value & G_060B7916) | (saved_sr_bits << 4));

    return callee_result;
}
