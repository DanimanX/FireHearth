/* ROM 0x0602CE70 */
// @func 0x0602CE70 DECOMPILED
#include "sh2.h"

extern void FUN_0602cdae(void);
extern void FUN_06055fbc(void *dst, s32 val, u32 size);
extern void FUN_0602cdee(void);
extern u8 FUN_060b3320(u8 *param, u8 *cmd);
extern int get_imask(void);
extern void set_imask(int mask);

#define G_06000300 (*(void (* volatile *)(s32, u32))0x06000300)
#define G_06000344 (*(void (* volatile *)(s32, s32))0x06000344)
#define G_060C4698 (*(volatile u32 *)0x060C4698)
#define G_060C469C (*(volatile u32 *)0x060C469C)
#define G_060A4920 (*(volatile u32 *)0x060A4920)
#define SCSP_REG_42E (*(volatile u16 *)0x25B0042E)

/* SCSP IRQ handler (retail 0x0602CE4C). */
static void scsp_irq_handler_0602ce4c(void)
{
    u8 *p;
    SCSP_REG_42E = 32U;
    p = (u8 *)G_060C4698;
    if (p[1] == 1 && (p[2] & 0x40u) != 0) {
        *(volatile u16 *)0x21000000UL = 0xFFFFu;
    }
}

/* Initializes the SCSP streaming/sound subsystem: masks the SCU interrupt,
 * clears SCSP RAM (0x25A7C000, 16 KB) and the 8-slot control table at
 * 0x2609D158, registers vector 70 -> 0x0602CE4C, signals SCSP under an IMASK=15
 * critical section, submits the setup command via FUN_060b3320, and resets
 * 0x060A4920. */
void FUN_0602ce70(void)
{
    u8 cmd[12];
    u8 param[8];
    u32 entry;
    s32 rem;
    s32 tries;
    u32 saved_mask;

    FUN_0602cdae();
    G_06000344(-1, 64);
    FUN_06055fbc((void *)0x25A7C000UL, 0, 0x4000UL);

    entry = 0x2609D158UL;
    for (rem = 8; rem != 0; rem--, entry += 12UL) {
        *(volatile u32 *)(entry + 4) = 0UL;
        *(volatile u32 *)entry = 0UL;
    }

    FUN_0602cdee();
    G_06000344(-1, 64);
    G_06000300(70, (u32)scsp_irq_handler_0602ce4c);
    G_06000344(-65, 0);

    SCSP_REG_42E = 32U;

    saved_mask = (u32)get_imask() & 15UL;
    G_060C469C = saved_mask;
    set_imask(15);

    *(volatile u8 *)G_060C4698 = 0x80U;

    saved_mask = G_060C469C;
    set_imask((int)(saved_mask & 15UL));

    param[0] = 0;
    *(u16 *)(param + 2) = 0x7C00U;
    *(u16 *)(param + 4) = 0x2000U;

    cmd[0] = 6;
    cmd[1] = 7;
    cmd[2] = 0;
    *(u16 *)(cmd + 4) = 0x7800U;
    cmd[6] = 2;
    cmd[7] = 0;
    cmd[8] = 2;
    cmd[9] = 0;

    for (tries = 0; tries < 100; tries++) {
        if (FUN_060b3320(param, cmd) == 0) {
            break;
        }
    }

    G_060A4920 = 0UL;
}
