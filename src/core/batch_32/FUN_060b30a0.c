/* ROM 0x060B30A0 */
// @func 0x060B30A0 DECOMPILED
#include "sh2.h"

extern u32 get_sr(void);
extern void set_sr(u32 v);
extern u32 FUN_060b391e(void);

#define G_060B312A (*(u16 *)0x060B312A)
#define G_060B312C (*(u16 *)0x060B312C)
#define G_060B3130 (*(u32 *)0x060B3130)

/* Saves three byte parameters and a word into HIGH_WORK_RAM,
   then restores the interrupt mask from the saved priority.
   Returns 1 if FUN_060b391e returned nonzero, 0 otherwise. */
u32 FUN_060b30a0(u32 param_a, u32 param_b, u32 param_c)
{
    u8 saved_byte_a;
    u8 saved_byte_b;
    u8 saved_byte_c;
    u32 saved_priority;
    u32 result;
    u32 *work_ram;
    u8 *dest;

    saved_byte_a = (u8)param_a;
    saved_byte_b = (u8)param_b;
    saved_byte_c = (u8)param_c;

    /* Extract current interrupt priority from SR bits 4-7 */
    saved_priority = (get_sr() >> 4) & 0xF;

    /* Set SR to priority 15 (mask all interrupts) */
    set_sr((get_sr() & G_060B312A) | 0xF0);

    result = FUN_060b391e();

    if ((u8)result != 0) {
        /* Nonzero return: restore saved priority, return 1 */
        set_sr(((saved_priority & 0xF) << 4) | (get_sr() & G_060B312A));
        return 1;
    }

    /* Zero return: write parameters into HIGH_WORK_RAM */
    work_ram = (u32 *)G_060B3130;

    dest = (u8 *)work_ram + 2;
    *dest = saved_byte_a;

    dest = (u8 *)work_ram + 3;
    *dest = saved_byte_b;

    dest = (u8 *)work_ram + 4;
    *dest = saved_byte_c;

    dest = (u8 *)work_ram;
    *(u16 *)dest = G_060B312C;

    /* Restore saved priority */
    set_sr(((saved_priority & 0xF) << 4) | (get_sr() & G_060B312A));

    return 0;
}
