/* ROM 0x0600513C */
// @func 0x0600513C DECOMPILED
#include "sh2.h"

extern void *get_vbr(void); /* SH-2: stc vbr,r0 (defined in src/boot/sh2_ctrl.s) */

#define G_0607AF8C (*(u8 *)0x0607AF8C)
#define G_060A6CE8 ((u32 *)0x060A6CE8)

static void exc_illegal_insn_0600500e(void) { for (;;) ; }
static void exc_slot_illegal_060050b8(void) { for (;;) ; }
static void exc_cpu_addr_err_060050e4(void) { for (;;) ; }
static void exc_dma_addr_err_06005110(void) { for (;;) ; }

/* Appends two words to the growing table at 0x060A6CE8 and installs four
 * VBR-relative vector slots (general illegal instruction +0x10, slot illegal
 * instruction +0x18, CPU address error +0x24, DMA address error +0x28). */
void FUN_0600513c(void)
{
    u32 *vbr = (u32 *)get_vbr();

    G_060A6CE8[G_0607AF8C++] = 0x00010305UL;

    vbr[4] = (u32)exc_illegal_insn_0600500e;
    vbr[6] = (u32)exc_slot_illegal_060050b8;
    vbr[9] = (u32)exc_cpu_addr_err_060050e4;
    vbr[10] = (u32)exc_dma_addr_err_06005110;

    G_060A6CE8[G_0607AF8C++] = 0x0001030BUL;
}
