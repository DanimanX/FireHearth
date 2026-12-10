/* ROM 0x060B2A7C */
// @func 0x060B2A7C DECOMPILED
#include "sh2.h"

#define HIGH_WORK_RAM (*(u32 *)0x060C46C0)
#define SR_MASK       (*(u16 *)0x060B2B26)
#define SR_VALUE      (*(u16 *)0x060B2B28)

extern u32 read_sr(void);
extern void write_sr(u32 v);
extern u32 FUN_060b2ddc(void);
extern u32 FUN_060b2e3a(void);
extern u32 FUN_060b391e(void);

/* Polls two work-RAM pointers until ready, stores a byte and a word
   into each, then restores the interrupt mask from the saved SR bits. */
u32 FUN_060b2a7c(u8 param_byte)
{
    u32 saved_sr_bits;
    u32 result;
    u8  saved_byte;
    u32 *work_ram;

    saved_byte = param_byte;
    saved_sr_bits = (read_sr() >> 4) & 0xF;

    write_sr((read_sr() & SR_MASK) | 0xF0);

    do {
        result = FUN_060b2ddc();
    } while ((u8)result == 1);

    work_ram = (u32 *)HIGH_WORK_RAM;
    while (*(u16 *)work_ram == 0) {
        result = FUN_060b2e3a();
    } while ((u8)result == 1);

    work_ram = (u32 *)HIGH_WORK_RAM;
    while (*(u16 *)work_ram == 0) {
        result = FUN_060b391e();
    } while ((u8)result != 0);

    work_ram = (u32 *)HIGH_WORK_RAM;
    ((u8 *)work_ram)[2] = saved_byte;
    work_ram = (u32 *)HIGH_WORK_RAM;
    *(u16 *)work_ram = SR_VALUE;

    work_ram = (u32 *)HIGH_WORK_RAM;
    while (*(u16 *)work_ram == 0) {
        result = FUN_060b391e();
    } while ((u8)result != 0);

    work_ram = (u32 *)HIGH_WORK_RAM;
    ((u8 *)work_ram)[2] = saved_byte;
    work_ram = (u32 *)HIGH_WORK_RAM;
    *(u16 *)work_ram = SR_VALUE;

    work_ram = (u32 *)HIGH_WORK_RAM;
    if (*(u16 *)work_ram != 0) {
        result = 0;
    } else {
        write_sr((read_sr() & SR_MASK) | ((saved_sr_bits & 0xF) << 4));
        result = 0;
    }

    return result;
}
