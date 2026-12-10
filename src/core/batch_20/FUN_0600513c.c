/* ROM 0x0600513C */
// @func 0x0600513C DECOMPILED
#include "sh2.h"

extern void *get_vbr(void); /* SH-2: stc vbr,r0 (defined in src/boot/sh2_ctrl.s) */

#define G_0607AF8C (*(u8 *)0x0607AF8C)
#define G_060A6CE8 ((u32 *)0x060A6CE8)

/* Appends two words to the growing table at 0x060A6CE8 and installs four
 * VBR-relative vector slots (general illegal instruction +0x10, slot illegal
 * instruction +0x18, CPU address error +0x24, DMA address error +0x28). */
void FUN_0600513c(void)
{
    u32 *vbr = (u32 *)get_vbr();

    G_060A6CE8[G_0607AF8C++] = 0x00010305UL;

    vbr[4] = 0x0600500EUL;
    vbr[6] = 0x060050B8UL;
    vbr[9] = 0x060050E4UL;
    vbr[10] = 0x06005110UL;

    G_060A6CE8[G_0607AF8C++] = 0x0001030BUL;
}
